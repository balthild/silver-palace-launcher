/* spmfx.dylib: routes macOS 15 MetalFX temporal scaler output through a persistent private texture.
 *
 * D3DMetal 4.0b4 places Silver Palace's DLSS output texture as an aliased, untracked allocation on an MTLHeap,
 * and UE5's RDG transient allocator switches between heap placements as scene passes change. On macOS 15,
 * _MFXTemporalScalingEffectV3 intermittently fails to write newly switched aliased heap targets, leaving zeroed
 * output that triggers one-frame full-screen flashes in UE5 post-processing.
 *
 * When SILVER_METALFX_PROXY=1 is set (and the process is not wineserver), this library hooks
 * encodeToCommandBuffer: on classes defined in MetalFX.framework. If outputTexture is a 2D texture backed by
 * an MTLHeap, marked aliasable, or untracked, it substitutes a per-scaler persistent MTLStorageModePrivate +
 * MTLHazardTrackingModeDefault proxy texture, restores the original outputTexture immediately after encoding,
 * and copies the result back with a fence-synchronized MTLBlitCommandEncoder pass.
 *
 * Nothing is linked except libobjc so MetalFX and Metal are never loaded as link-time dependencies:
 *
 *   clang -O2 -Wall -fno-objc-arc -dynamiclib -arch x86_64 -arch arm64 -mmacosx-version-min=14.0 -lobjc \
 *         -o spmfx.dylib app/spmfx.m */
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include <objc/message.h>
#include <objc/objc.h>
#include <objc/runtime.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void *objc_autoreleasePoolPush(void);
extern void objc_autoreleasePoolPop(void *);

typedef struct {
    unsigned long x, y, z;
} sp_origin_t;

typedef struct {
    unsigned long width, height, depth;
} sp_size_t;

enum {
    SP_MTL_TEXTURE_TYPE_2D = 2UL,
    SP_MTL_STORAGE_MODE_PRIVATE = 2UL,
    SP_MTL_HAZARD_TRACKING_DEFAULT = 0UL,
    SP_MTL_HAZARD_TRACKING_UNTRACKED = 1UL,
    SP_MTL_USAGE_SHADER_READ = 1UL,
    SP_MTL_USAGE_SHADER_WRITE = 2UL,
    SP_MTL_USAGE_RENDER_TARGET = 4UL
};

typedef void (*encode_fn)(id, SEL, id);

static inline id msg_id(id obj, SEL sel)
{
    return ((id (*)(id, SEL))objc_msgSend)(obj, sel);
}

static inline id msg_id_id(id obj, SEL sel, id arg)
{
    return ((id (*)(id, SEL, id))objc_msgSend)(obj, sel, arg);
}

static inline unsigned long msg_ul(id obj, SEL sel)
{
    return ((unsigned long (*)(id, SEL))objc_msgSend)(obj, sel);
}

static inline BOOL msg_bool(id obj, SEL sel)
{
    return ((BOOL (*)(id, SEL))objc_msgSend)(obj, sel);
}

static inline BOOL msg_bool_sel(id obj, SEL sel, SEL arg)
{
    return ((BOOL (*)(id, SEL, SEL))objc_msgSend)(obj, sel, arg);
}

static inline void msg_void(id obj, SEL sel)
{
    ((void (*)(id, SEL))objc_msgSend)(obj, sel);
}

static inline void msg_void_id(id obj, SEL sel, id arg)
{
    ((void (*)(id, SEL, id))objc_msgSend)(obj, sel, arg);
}

static inline void msg_void_ul(id obj, SEL sel, unsigned long arg)
{
    ((void (*)(id, SEL, unsigned long))objc_msgSend)(obj, sel, arg);
}

static inline void msg_copy_tex(id blit, SEL sel, id src, unsigned long src_slice, unsigned long src_level,
                                sp_origin_t src_origin, sp_size_t src_size, id dst, unsigned long dst_slice,
                                unsigned long dst_level, sp_origin_t dst_origin)
{
    ((void (*)(id, SEL, id, unsigned long, unsigned long, sp_origin_t, sp_size_t, id, unsigned long, unsigned long,
               sp_origin_t))objc_msgSend)(blit, sel, src, src_slice, src_level, src_origin, src_size, dst, dst_slice,
                                          dst_level, dst_origin);
}

static SEL sel_encode;
static SEL sel_outputTexture;
static SEL sel_setOutputTexture;
static SEL sel_outputTextureUsage;
static SEL sel_fence;
static SEL sel_responds;
static SEL sel_width;
static SEL sel_height;
static SEL sel_pixelFormat;
static SEL sel_usage;
static SEL sel_textureType;
static SEL sel_heap;
static SEL sel_isAliasable;
static SEL sel_hazardTrackingMode;
static SEL sel_device;
static SEL sel_alloc;
static SEL sel_init;
static SEL sel_retain;
static SEL sel_release;
static SEL sel_setTextureType;
static SEL sel_setPixelFormat;
static SEL sel_setWidth;
static SEL sel_setHeight;
static SEL sel_setMipmapLevelCount;
static SEL sel_setStorageMode;
static SEL sel_setHazardTrackingMode;
static SEL sel_setUsage;
static SEL sel_newTextureWithDescriptor;
static SEL sel_blitCommandEncoder;
static SEL sel_waitForFence;
static SEL sel_updateFence;
static SEL sel_endEncoding;
static SEL sel_copyFromTexture;

static pthread_mutex_t hook_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t proxy_lock = PTHREAD_MUTEX_INITIALIZER;
static char proxy_key;
static int told;

static id create_proxy_texture(id dev, unsigned long w, unsigned long h, unsigned long fmt, unsigned long usage)
{
    Class desc_cls = objc_getClass("MTLTextureDescriptor");
    id desc, tex;

    if (!desc_cls) return nil;
    desc = msg_id(msg_id((id)desc_cls, sel_alloc), sel_init);
    if (!desc) return nil;

    msg_void_ul(desc, sel_setTextureType, SP_MTL_TEXTURE_TYPE_2D);
    msg_void_ul(desc, sel_setPixelFormat, fmt);
    msg_void_ul(desc, sel_setWidth, w);
    msg_void_ul(desc, sel_setHeight, h);
    msg_void_ul(desc, sel_setMipmapLevelCount, 1UL);
    msg_void_ul(desc, sel_setStorageMode, SP_MTL_STORAGE_MODE_PRIVATE);
    msg_void_ul(desc, sel_setHazardTrackingMode, SP_MTL_HAZARD_TRACKING_DEFAULT);
    msg_void_ul(desc, sel_setUsage, usage);

    tex = msg_id_id(dev, sel_newTextureWithDescriptor, desc);
    msg_void(desc, sel_release);
    return tex;
}

static id get_or_create_proxy(id scaler, id dev, unsigned long w, unsigned long h, unsigned long fmt,
                              unsigned long usage)
{
    id proxy;

    pthread_mutex_lock(&proxy_lock);
    proxy = objc_getAssociatedObject(scaler, &proxy_key);
    if (proxy && msg_id(proxy, sel_device) == dev && msg_ul(proxy, sel_width) == w && msg_ul(proxy, sel_height) == h &&
        msg_ul(proxy, sel_pixelFormat) == fmt && msg_ul(proxy, sel_usage) == usage)
    {
        msg_id(proxy, sel_retain);
        pthread_mutex_unlock(&proxy_lock);
        return proxy;
    }

    proxy = create_proxy_texture(dev, w, h, fmt, usage);
    if (proxy)
        objc_setAssociatedObject(scaler, &proxy_key, proxy, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    pthread_mutex_unlock(&proxy_lock);
    return proxy;
}

static void encode_with_proxy(id self, id cmd_buf, encode_fn orig)
{
    id orig_out, dev, proxy, fence, blit;
    unsigned long w, h, fmt, usage;
    int needs_proxy;
    void *pool;

    if (!cmd_buf || !msg_bool_sel(self, sel_responds, sel_outputTexture) ||
        !msg_bool_sel(self, sel_responds, sel_setOutputTexture))
    {
        orig(self, sel_encode, cmd_buf);
        return;
    }

    orig_out = msg_id(self, sel_outputTexture);
    if (!orig_out || msg_ul(orig_out, sel_textureType) != SP_MTL_TEXTURE_TYPE_2D)
    {
        orig(self, sel_encode, cmd_buf);
        return;
    }

    /* Standalone Private + Default-tracked textures also pass straight through on re-entrant super calls. */
    needs_proxy = (msg_id(orig_out, sel_heap) != nil) || msg_bool(orig_out, sel_isAliasable) ||
                  (msg_ul(orig_out, sel_hazardTrackingMode) == SP_MTL_HAZARD_TRACKING_UNTRACKED);
    if (!needs_proxy)
    {
        orig(self, sel_encode, cmd_buf);
        return;
    }

    dev = msg_id(orig_out, sel_device);
    if (!dev) dev = msg_id(cmd_buf, sel_device);
    w = msg_ul(orig_out, sel_width);
    h = msg_ul(orig_out, sel_height);
    fmt = msg_ul(orig_out, sel_pixelFormat);
    if (!dev || !w || !h)
    {
        orig(self, sel_encode, cmd_buf);
        return;
    }

    if (msg_bool_sel(self, sel_responds, sel_outputTextureUsage))
        usage = msg_ul(self, sel_outputTextureUsage) | SP_MTL_USAGE_SHADER_READ | SP_MTL_USAGE_SHADER_WRITE;
    else
        usage = SP_MTL_USAGE_SHADER_READ | SP_MTL_USAGE_SHADER_WRITE | SP_MTL_USAGE_RENDER_TARGET;

    proxy = get_or_create_proxy(self, dev, w, h, fmt, usage);
    if (!proxy)
    {
        orig(self, sel_encode, cmd_buf);
        return;
    }

    msg_id(orig_out, sel_retain);
    fence = msg_bool_sel(self, sel_responds, sel_fence) ? msg_id(self, sel_fence) : nil;
    if (fence) msg_id(fence, sel_retain);

    msg_void_id(self, sel_setOutputTexture, proxy);
    orig(self, sel_encode, cmd_buf);
    msg_void_id(self, sel_setOutputTexture, orig_out);

    pool = objc_autoreleasePoolPush();
    blit = msg_id(cmd_buf, sel_blitCommandEncoder);
    if (blit)
    {
        sp_origin_t zero = {0, 0, 0};
        sp_size_t sz = {w, h, 1};
        if (fence) msg_void_id(blit, sel_waitForFence, fence);
        msg_copy_tex(blit, sel_copyFromTexture, proxy, 0, 0, zero, sz, orig_out, 0, 0, zero);
        if (fence) msg_void_id(blit, sel_updateFence, fence);
        msg_void(blit, sel_endEncoding);
    }
    objc_autoreleasePoolPop(pool);

    if (!__atomic_exchange_n(&told, 1, __ATOMIC_RELAXED))
        fprintf(stderr, "spmfx: pid %d MetalFX persistent output proxy active (%lux%lu fmt=%lu)\n", (int)getpid(), w,
                h, fmt);

    if (fence) msg_void(fence, sel_release);
    msg_void(orig_out, sel_release);
    msg_void(proxy, sel_release);
}

static void hook_class(Class cls)
{
    unsigned int n = 0, i;
    Method *list = class_copyMethodList(cls, &n);

    for (i = 0; i < n; i++)
    {
        encode_fn orig;
        if (method_getName(list[i]) != sel_encode) continue;
        orig = (encode_fn)method_getImplementation(list[i]);
        method_setImplementation(list[i], imp_implementationWithBlock(^(id self, id cmd_buf) {
            encode_with_proxy(self, cmd_buf, orig);
        }));
    }
    free(list);
}

static void image_added(const struct mach_header *mh, intptr_t slide)
{
    Dl_info info;
    const char **names;
    unsigned int n = 0, i;
    (void)slide;

    if (!dladdr(mh, &info) || !info.dli_fname) return;
    if (!strstr(info.dli_fname, "/MetalFX.framework/")) return;
    pthread_mutex_lock(&hook_lock);
    if ((names = objc_copyClassNamesForImage(info.dli_fname, &n)))
    {
        for (i = 0; i < n; i++)
        {
            Class cls = objc_getClass(names[i]);
            if (cls) hook_class(cls);
        }
        free(names);
    }
    pthread_mutex_unlock(&hook_lock);
}

__attribute__((constructor)) static void spmfx_init(void)
{
    const char *v = getenv("SILVER_METALFX_PROXY");
    const char *prog = getprogname();

    if (!v || strcmp(v, "1") != 0) return;
    if (prog && strcmp(prog, "wineserver") == 0) return;

    sel_encode = sel_registerName("encodeToCommandBuffer:");
    sel_outputTexture = sel_registerName("outputTexture");
    sel_setOutputTexture = sel_registerName("setOutputTexture:");
    sel_outputTextureUsage = sel_registerName("outputTextureUsage");
    sel_fence = sel_registerName("fence");
    sel_responds = sel_registerName("respondsToSelector:");
    sel_width = sel_registerName("width");
    sel_height = sel_registerName("height");
    sel_pixelFormat = sel_registerName("pixelFormat");
    sel_usage = sel_registerName("usage");
    sel_textureType = sel_registerName("textureType");
    sel_heap = sel_registerName("heap");
    sel_isAliasable = sel_registerName("isAliasable");
    sel_hazardTrackingMode = sel_registerName("hazardTrackingMode");
    sel_device = sel_registerName("device");
    sel_alloc = sel_registerName("alloc");
    sel_init = sel_registerName("init");
    sel_retain = sel_registerName("retain");
    sel_release = sel_registerName("release");
    sel_setTextureType = sel_registerName("setTextureType:");
    sel_setPixelFormat = sel_registerName("setPixelFormat:");
    sel_setWidth = sel_registerName("setWidth:");
    sel_setHeight = sel_registerName("setHeight:");
    sel_setMipmapLevelCount = sel_registerName("setMipmapLevelCount:");
    sel_setStorageMode = sel_registerName("setStorageMode:");
    sel_setHazardTrackingMode = sel_registerName("setHazardTrackingMode:");
    sel_setUsage = sel_registerName("setUsage:");
    sel_newTextureWithDescriptor = sel_registerName("newTextureWithDescriptor:");
    sel_blitCommandEncoder = sel_registerName("blitCommandEncoder");
    sel_waitForFence = sel_registerName("waitForFence:");
    sel_updateFence = sel_registerName("updateFence:");
    sel_endEncoding = sel_registerName("endEncoding");
    sel_copyFromTexture = sel_registerName(
        "copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:");

    /* Pre-open MetalFX so the Objective-C runtime has realized its classes before image_added inspects it. */
    dlopen("/System/Library/Frameworks/MetalFX.framework/MetalFX", RTLD_LAZY);
    _dyld_register_func_for_add_image(image_added);
}

/* spvram.dylib: caps the graphics memory D3DMetal tells the game it can use, on Macs with little memory.
 *
 * D3DMetal reports the Mac's recommended GPU working set (-[MTLDevice recommendedMaxWorkingSetSize]) to the game as
 * its video memory and budget. On a 16 GB Mac that is about 10.7 GB, so a game that fills its budget leaves too little
 * for macOS, Wine and everything else. silverctl loads this library into the Wine processes (DYLD_INSERT_LIBRARIES)
 * with SILVER_VRAM_CAP_MB set; it then makes recommendedMaxWorkingSetSize answer at most that many MB, so D3DMetal
 * hands the game the lower number. Without SILVER_VRAM_CAP_MB (or with 0) it changes nothing.
 *
 * No Metal call is made here and nothing is linked but libobjc: when a Metal, IOGPU or AGX driver image loads, every
 * class in it that defines recommendedMaxWorkingSetSize itself gets a wrapper that calls its own original method and
 * returns the smaller of that and the cap. One line goes to stderr the first time the cap is used in a process.
 *
 *   clang -O2 -Wall -fno-objc-arc -dynamiclib -arch x86_64 -arch arm64 -mmacosx-version-min=14.0 -lobjc \
 *         -o spvram.dylib app/spvram.m */
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include <objc/runtime.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static uint64_t cap_bytes;
static SEL sel_working_set;
static pthread_mutex_t hook_lock = PTHREAD_MUTEX_INITIALIZER;
static int told;

typedef uint64_t (*working_set_fn)(id, SEL);

static uint64_t capped(uint64_t real, const char *cls)
{
    if (real <= cap_bytes) return real;
    if (!__atomic_exchange_n(&told, 1, __ATOMIC_RELAXED))
        fprintf(stderr, "spvram: pid %d %s recommendedMaxWorkingSetSize %llu MB -> %llu MB\n", (int)getpid(), cls,
                (unsigned long long)(real >> 20), (unsigned long long)(cap_bytes >> 20));
    return cap_bytes;
}

static void hook_class(Class cls)
{
    unsigned int n = 0, i;
    Method *list = class_copyMethodList(cls, &n);   /* only the class's own methods, not inherited ones */

    for (i = 0; i < n; i++)
    {
        working_set_fn orig;
        const char *name;
        if (method_getName(list[i]) != sel_working_set) continue;
        orig = (working_set_fn)method_getImplementation(list[i]);
        name = class_getName(cls);
        /* one wrapper per class, holding that class's own original: a subclass that calls super still reaches the
         * right method, and taking the smaller value twice changes nothing */
        method_setImplementation(list[i], imp_implementationWithBlock(^uint64_t(id self) {
            return capped(orig(self, sel_working_set), name);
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
    if (!strstr(info.dli_fname, "/Metal.framework/") && !strstr(info.dli_fname, "IOGPU") && !strstr(info.dli_fname, "AGX"))
        return;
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

__attribute__((constructor)) static void spvram_init(void)
{
    const char *v = getenv("SILVER_VRAM_CAP_MB");
    unsigned long long mb;
    char *end;

    if (!v || !*v) return;
    mb = strtoull(v, &end, 10);
    if (*end || mb < 1024 || mb > (1ull << 24)) return;   /* below 1 GB or a typo: leave the Mac's own value */
    cap_bytes = mb << 20;
    sel_working_set = sel_registerName("recommendedMaxWorkingSetSize");
    /* IOGPUMetalDevice (IOGPU.framework) answers recommendedMaxWorkingSetSize. When Metal pulls IOGPU in later, the
     * add-image callback comes before the Objective-C runtime has read its classes (it lists 0), so load it now:
     * then the callback below sees it with its classes. Tested on the Mac with AGXG17SDevice. */
    dlopen("/System/Library/PrivateFrameworks/IOGPU.framework/Versions/A/IOGPU", RTLD_LAZY);
    _dyld_register_func_for_add_image(image_added);   /* also runs once for every image already loaded */
}

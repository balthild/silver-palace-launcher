# Fork Engineering Notes: macOS 15 ARM64 / FEX & CN Client Support

This document records the architectural findings, root causes, runtime patches, launcher changes, and operational caveats behind running Silver Palace on macOS 15+ (Apple Silicon) in this fork of `SELCORE/silver-palace-launcher`.

## 1. Overview & Divergence Map

Upstream `silver-palace-launcher` targets `x86_64` Silver Wine under Rosetta 2 on macOS 26.3+ (with macOS 27 recommended) and targets the Global official launcher (`SilverPalaceLauncherGlobal.exe`). This fork adds first-class support for macOS 15+ via a self-built ARM64EC Wine 12 + FEX-2612 runtime (derived from `stoicswe/FineWine`), Apple D3DMetal 4.0b4 (ARM64X), and the CN official launcher (`SilverPalaceLauncherCN.exe`).

| File | Responsibility in Fork |
| :--- | :--- |
| [runtime/build-finewine.sh](runtime/build-finewine.sh) | Fetches `stoicswe/FineWine` at pinned commit `64ef5390098f67215f7661c806bbc49d22e0e9ab`, applies patches, builds the ARM64 + FEX runtime with `MACOSX_DEPLOYMENT_TARGET=15.0` and `KOSMICKRISP=0`, and packages `silver-finewine-arm64-fex-sp1.tar.xz`. |
| [runtime/finewine-patches/apply.py](runtime/finewine-patches/apply.py) | Idempotent patcher that lowers FineWine deployment targets to `15.0`, whitelists `_dispatch_once_f`, fixes ARM64EC 16 KB host-page decryption races in `ntdll`, and wires D3DMetal/DXMT view lifecycle hooks in `winemac.drv`. |
| [silverctl.sh](silverctl.sh) | Adds `runtime_arch` / `runtime_wine_arch`, macOS 15 checks (`rosetta\|ok\|FEX`), `FEX_HIDEHYPERVISORBIT=1`, `D3DMETAL_FRAMEWORK_PATH`, ARM64X D3DMetal auto-import and `system32` sync, `EmulateModeset=Y`, `LogPixels` sync, and CN launcher patterns. |
| [app/Launcher.swift](app/Launcher.swift) | Relaxes macOS version notices when `runtime_arch == arm64`, supports ARM64X D3DMetal import from CrossOver Preview or `.app`/`.dmg`/folder pickers, and reads `SilverPalaceLauncherCN` art templates alongside Global. |
| [app/Features.swift](app/Features.swift) | Updates `LauncherIO.bytesRead()` `pgrep` regex to match `SilverPalaceLauncher(Global\|CN)\.exe`. |
| [app/spwin.c](app/spwin.c) | Adds `SilverPalaceLauncherCN.exe`, declares Per-Monitor v2 DPI awareness (`get_native_client_rect`), and skips `Popup` / `#32768` context menus when hiding or scanning launcher windows. |
| [build-app.sh](build-app.sh) | Falls back to `build/finewine/build/llvm-mingw/bin/x86_64-w64-mingw32-gcc` when `mingw-w64` is not on `PATH`. |

## 2. Why Upstream and CrossOver Preview Do Not Run on macOS 15

### 2.1 Upstream x86_64 Silver Wine (Rosetta 2)

On macOS <= 26.2 (observed on macOS 15.7.7 and macOS 14), upstream `x86_64` Silver Wine hangs indefinitely during startup without ever creating a game window, pegging CPU at ~100% or leaking memory.

### 2.2 CrossOver Preview ARM64 (`27 preview`)

CrossOver Preview bundles ARM64EC Wine, `libarm64ecfex.so`, `xtajit64.dll`, and universal `D3DMetal.framework`, yet its `aarch64-unix/wine` binary fails immediately in `dyld` on macOS 15 before entering `main()`:

```text
dyld: dyld cache '(null)' not loaded: syscall to map cache into shared region failed
dyld: Library not loaded: /usr/lib/libSystem.B.dylib
```

Inspection of the Mach-O header and entitlements explains why:

- CrossOver Preview's ARM64 `wine` binary sets an 8 GB `__PAGEZERO` (`0x200000000`), links `CrossArchitecture.framework` (SDK 26.5), and carries the `com.apple.developer.cross-architecture-support` entitlement.
- On macOS 15 ARM64, the dyld shared cache maps near `0x180000000`.
- macOS 26.5+ kernels recognize `com.apple.developer.cross-architecture-support` and relocate the shared cache above the 8 GB low-address reservation.
- macOS 15 kernels ignore the entitlement, so `dyld` fails to map the shared cache and aborts loading `libSystem.B.dylib`.

### 2.3 Solution: Self-Built FineWine (ARM64EC + FEX-2612)

Compiling `stoicswe/FineWine` directly for macOS 15.0 produces a native ARM64EC Wine 12 + FEX-2612 runtime without the 8 GB `__PAGEZERO` or `CrossArchitecture.framework` requirement. `KosmicKrisp` must be disabled (`KOSMICKRISP=0`) because it is not built for macOS 15 targets.

## 3. FineWine & Wine Runtime Patches

All build and Wine source patches live in [runtime/finewine-patches/apply.py](runtime/finewine-patches/apply.py).

### 3.1 Deployment Target & API Gate (`patch_finewine_repo`)

- Lowers `MACOSX_DEPLOYMENT_TARGET`, `MACOS_MIN`, and compatibility check thresholds from `26.0` to `15.0` across 9 FineWine build scripts (`build-dxmt.sh`, `build-finewine-deps.sh`, `build-finewine-runtime.sh`, `build-finewine.sh`, `build-mtld3d.sh`, `build-steam-bridge.sh`, `check-runtime-compat.sh`, and helper build scripts).
- Appends `_dispatch_once_f` to `scripts/lib/macos-gated-apis.txt`. The symbol has existed since macOS 10.6, though Xcode SDK headers mark it weak for `dispatch_once` inline fastpaths, which would otherwise trip FineWine's compatibility check.

### 3.2 Non-Image Executable Remap Notification (`signal_arm64ec.c`)

In `notify_map_view_of_section()`, `pNotifyMemoryAlloc` is called before and after mapping committed non-image section views (`NtMapViewOfSection` when `!(alloc & MEM_RESERVE)`). This keeps FEX informed of executable code remaps backed by `SEC_NO_CHANGE` views.

### 3.3 ARM64EC 16 KB Host-Page Decryption Race (`ntdll_misc.h`, `signal_arm64ec.c`, `exception.c`)

Under DX12 (`D3DMetal`), the packed/encrypted game client crashed on worker threads with `0x000000020ccccccc` inside `dispatch_exception`. Diagnosis via pre-VEH memory scans revealed the interaction between 4 KB Windows pages and 16 KB Apple Silicon host pages:

1. The game installs a demand-decrypting VEH that unprotects `PAGE_NOACCESS` 4 KB code pages on first read/execute fault and marks them executable via `NtProtectVirtualMemory`.
2. On 16 KB host-page systems, unprotecting any single 4 KB sub-page hardware-exposes all three sibling 4 KB sub-pages within the same `0x4000`-byte host page (for example `[0x20, 0x1, 0x1, 0x1]`).
3. Hardware execution across a 4 KB boundary into an still-encrypted `PAGE_NOACCESS` sibling sub-page skips the VEH and runs encrypted zeros/garbage (`0x000000020ccccccc`).
4. Worse, when multiple threads (`Background Worker #N`) fault concurrently on different sub-pages of the same 16 KB host page, calling `pNotifyMemoryProtect` inside `NtProtectVirtualMemory` mid-decryption tells FEX to JIT-compile incomplete/partially protected pages before sibling prefaulting completes.

The fix serializes decryption and FEX notification per 16 KB host page:

- `signal_arm64ec.c` maintains an SRW-locked table `active_host_pages[64]` (`arm64ec_acquire_host_page`, `arm64ec_release_host_page`, `arm64ec_is_host_page_active`) and exports `arm64ec_notify_exec_page`.
- `NtProtectVirtualMemory` checks if the target range falls within an active 16 KB host page. When true, it defers `pNotifyMemoryProtect`.
- `exception.c` (`dispatch_exception`) on `__arm64ec__`:
  - When faulting on committed `MEM_IMAGE` or `MEM_MAPPED` `PAGE_NOACCESS` pages, acquires the 16 KB host-page lock. Contending threads yield via `NtYieldExecution()` up to 5000 iterations until the owner finishes decrypting, then resume with `NtContinue`.
  - After the VEH returns `EXCEPTION_CONTINUE_EXECUTION`, `prefault_host_page_siblings()` synthesizes faults across all remaining `PAGE_NOACCESS` 4 KB siblings in that 16 KB host page (falling back to flipping `EXCEPTION_EXECUTE_FAULT` / `EXCEPTION_READ_FAULT`), then `notify_host_page_exec_siblings()` notifies FEX for every executable sub-page before releasing the host-page lock.
  - Handles cross-page `EXCEPTION_EXECUTE_FAULT` when `Rip` is within the last 16 bytes of a 4 KB page (`(fault_addr & 0xfff) >= 0xff0`) and the next 4 KB page is still `PAGE_NOACCESS`.
  - Includes a per-thread FEX resync fallback (up to 2 attempts per address) when faulting on a page already marked executable.

### 3.4 Window Lifecycle & D3DMetal Callbacks (`dlls/winemac.drv/window.c`)

- Exposes `finewine_d3dmetal_init_display_devices` (no-op stub) and `OnMainThread` in `macdrv_functions`, matching what `libd3dshared.dylib` expects from Wine's Mac driver.
- Reuses existing non-Metal `client_surface` entries per `HWND` in `finewine_dxmt_get_win_data` instead of creating orphaned surfaces on every call, releasing them only when the window is destroyed (`finewine_dxmt_destroy_window` in `macdrv_DestroyWindow`) or evicted on `finewine_dxmt_release_metal_view`.
- Calls `finewine_dxmt_update_views` from `macdrv_WindowPosChanged`, updating client view layout cleanly so fullscreen-to-windowed transitions do not crop content or misalign mouse hitboxes.

### 3.5 Mouse Camera Sensitivity in Retina Mode (`dlls/winemac.drv/`)

Unlike some Unity games that scale cursor/camera handling with `LogPixels`, UE5 camera rotation reads `WM_INPUT` raw deltas or hidden-cursor relative moves. Increasing `LogPixels` to `192` therefore had no effect on slow camera turning in Retina mode on either external mice or trackpads.

Two issues inside `winemac.drv` caused the slowdown:

- `cocoa_gcmouse.m` forwarded raw `GCMouseInput` deltas directly to `wineserver` without multiplying by `retina_on ? 2.0 : 1.0`, unlike `cocoa_app.m`'s non-`GCMouse` relative move path.
- FineWine defaults `FINEWINE_RAW_MOUSE` to `0`, so frequent `SetCursorPos` recenter warps inside `cocoa_app.m` triggered WindowServer warps and discarded queued mouse move events with timestamps `<= lastSetCursorPositionTime`.

The fix patches four files (`macdrv_cocoa.h`, `macdrv_main.c`, `cocoa_gcmouse.m`, `cocoa_app.m`):

- Adds `mouse_scale` (default `1.0`, configurable via `FINEWINE_MOUSE_SCALE` in `[0.1, 10.0]`).
- Multiplies relative mouse-look deltas in both `cocoa_gcmouse.m` and `cocoa_app.m` by `(retina_on ? 2.0 : 1.0) * mouse_scale`, leaving absolute UI pointer positions and clicks unchanged.

## 4. Graphics Engine: DXMT vs. Apple D3DMetal 4.0b4 (ARM64X)

### 4.1 Rendering Differences

Testing DXMT (DX11) revealed three reproducible rendering bugs in Silver Palace:

1. Foliage and grass rapidly flicker between normal shading and solid black blocks.
2. Characters in dark environments (such as Mind Palace scenes) render nearly pitch black.
3. Nighttime interior scenes appear overexposed and washed out, with moonlight beams rendering as overly bright laser-like shafts.

Switching to Apple D3DMetal 4.0b4 with DX12 (`-dx12` / `PreferredRHI`) eliminated all three rendering issues.

### 4.2 Sourcing and Loading D3DMetal on ARM64

- Apple's standalone GPTK 3.0 redist package only ships `x86_64-windows` and `x86_64-unix` binaries and cannot be loaded by an ARM64EC Wine runtime.
- Apple's official `Evaluation environment for Windows games 4.0 beta 4` DMG (and upstream's `gptk-4.0b4-redist.tar.xz` 29 MB release archive) already bundles Apple-signed (`codesign -v -R="anchor apple"`) universal `D3DMetal.framework` (4.0b4, `minos 14.0`), universal `libd3dshared.dylib` (`minos 14.0`), and full `wine/aarch64-windows/` + `wine/aarch64-unix/` bridge files (`d3d10`, `d3d11`, `d3d12`, `d3d12core`, `dxgi`, `nvapi64`, `nvngx-on-metalfx`). CrossOver Preview is therefore **not required**. Comparing the two byte-for-byte shows identical `D3DMetal` and `libd3dshared.dylib` binaries (`CrossOver Preview`'s `apple_gptk` merely adds an Authenticode `Security Directory` to the PE DLLs and pre-renames `nvngx-on-metalfx.dll` to `nvngx.dll`).
- `silverctl.sh` wires D3DMetal on ARM64 by:
  - Exporting `FEX_HIDEHYPERVISORBIT=1` and `D3DMETAL_FRAMEWORK_PATH="$WINE_DIR/lib/external/D3DMetal.framework/D3DMetal"` in `wine_env()`.
  - Placing `$WINE_DIR/lib/external` ahead of `$WINE_DIR/lib` in `DYLD_FALLBACK_LIBRARY_PATH` so D3DMetal frameworks resolve before bundled libs.
  - Parameterizing `gfx_files()`, `gfx_keep_wine()`, `engine_d3dmetal_ready()`, and `engine_apply()` via `runtime_wine_arch()` (`aarch64` vs `x86_64`), handling both present and absent `aarch64-unix/*.so` symlinks cleanly.
  - Skipping `libcrossarchitecture.*` in `cmd_gptk_import()` because those binaries target macOS 26.5+ CrossArchitecture rather than FineWine.
  - Deleting `$PREFIX/.update-timestamp` before `wineboot -u` and explicitly copying active `GFX_DLLS` (`d3d11`, `d3d12`, `d3d12core`, `dxgi`, `nvapi64`, `nvngx`) into `drive_c/windows/system32/` when switching engines.
  - Allowing D3DMetal `4` (`gptk-4.0b4-redist.tar.xz`) on `arm64` macOS 15+ inside `d3dmetal_pick()` (overriding `o=15`) while still rejecting `x86_64`-only version `3`.

### 4.3 ProMotion Exit Blackout Fix (`EmulateModeset`)

Under D3DMetal DX12, exiting the game caused UE5 `SetFullscreenState(FALSE)` to invoke `ChangeDisplaySettingsExW`. On ProMotion MacBooks, `winemac.drv` called `CGCaptureAllDisplays()` and switched display modes from 120 Hz (`1728x1117 @ 120Hz`) to 60 Hz, triggering a ~10 second full-system blackout in `WindowServer`.

Setting `HKCU\Software\Wine\X11 Driver\EmulateModeset = Y` in `apply_settings()` emulates display mode changes virtually inside Wine and completely prevents the system blackout on exit.

### 4.4 Enabling DLSS-SR / DLAA (MetalFX) on macOS 15

Enabling `metalfx=1` on macOS 15.7.7 with stock D3DMetal 4.0b4 and FineWine hits three separate gates and three runtime issues. All six are handled automatically in `silverctl.sh`:

1. **D3DMetal OS check (`ngx::taauRuntimeCheck`)**: On `arm64`, `D3DMetal 4.0b4` hardcodes `mov w0, #0x1a00` (macOS 26.0+) at virtual address `0x242974` (fat binary file offset `0x96e974`). However, macOS 15's `MetalFX.framework` exposes all 22 core Metal 3 `MTLFXTemporalScaler` selectors, and D3DMetal already guards macOS 26-only selectors (`setOutputResolutionMotionVectorsEnabled:`, `setJitteredMotionVectorsEnabled:`, subrect offsets) behind runtime capability flags. On macOS `< 26` + `arm64`, `d3dmetal_patch_macos15()` backs up `D3DMetal.framework.orig`, patches that single instruction to `mov w0, #0x0f00` (macOS 15.0+), and ad-hoc re-signs the framework. It runs in `cmd_gptk_import()` and `engine_apply()`, and `d3dmetal_stale()` compares `D3DMetal.framework/Versions/A/D3DMetal` so patched binaries sync to `wine/lib/external/`. DLSS-G and DLSS-RR stay unavailable on macOS 15 because `MTLFXFrameInterpolatorDescriptor` and `MTLFXTemporalDenoisedScalerDescriptor` do not exist.
2. **FineWine `wintrust.dll` signature gate**: Silver Palace's NGX 3.10.6 loader calls `CryptQueryObject` + `WinVerifyTrust` before loading `C:\windows\system32\nvngx.dll`. Although D3DMetal's `nvngx.dll` carries a valid Apple Inc. / DigiCert Authenticode signature, its `"Wine builtin DLL"` header triggers FineWine patch `0099`, which hides the signature unless opted in. When `metalfx_active` on `arm64`, `wine_env()` exports `FINEWINE_TRUST_FINEWINE_NVNGX=1`.
3. **NGX 3.10.6 registry key (`NGXPath`)**: NGX 3.10.6+ looks for `NGXPath` instead of `FullPath`, whereas D3DMetal only writes `FullPath`. When `metalfx_active` on `arm64`, `apply_settings()` writes `NGXPath = C:\windows\system32` under `HKLM\Software\NVIDIA Corporation\Global\NGXCore`, `HKLM\System\CurrentControlSet\Services\nvlddmkm\NGXCore`, and `HKLM\System\CurrentControlSet\Services\nvlddmkm\Parameters\NGXCore`.
4. **MPSGraph ANE prewarm signal-handler clobbering (`MPSGRAPH_FORCE_DEVICE_PLACEMENT=1`)**: On macOS 15, `MetalFX` prewarms `MPSGraph` in the background (`MPSGraphMPSGraphExecutableWrapper::prewarm` -> `GPU::ANECompilerHelper::get` -> `WriteA17PlistPass` -> `writePlist` -> `llvm::ToolOutputFile`). That path calls LLVM's `RemoveFileOnSignal()` / `RegisterHandlers()`, which permanently overwrites 14 process-wide POSIX signal handlers (including `SIGBUS`, `SIGSEGV`, `SIGILL`, `SIGTRAP`, `SIGFPE`, and `SIGABRT`) with `MetalPerformanceShadersGraph`'s `_ZL13SignalHandleri` (`SA_ONSTACK | SA_RESETHAND`). This breaks FineWine's W^X `r-x <-> rw-` flip-flop in Wine's `segv_handler`, causing intermittent `EXC_BAD_ACCESS (SIGBUS)` crashes (e.g., `FEXCore::CPU::Arm64JITCore::ExitFunctionLink` writing to an `r-x/rwx` JIT code buffer page), and `writePlist` -> `__weakly_canonical` can also throw an uncaught `std::filesystem::filesystem_error` (`SIGABRT`). When `metalfx_active` on `arm64` macOS `< 26`, `wine_env()` exports `MPSGRAPH_FORCE_DEVICE_PLACEMENT="${MPSGRAPH_FORCE_DEVICE_PLACEMENT:-1}"` so `_MFXTemporalScalingEffectV3` stays on GPU without running `ANECompilerHelper` or `writePlist`, producing bit-for-bit identical output.
5. **Aliased MTLHeap output texture flash (`spmfx.dylib` / `SILVER_METALFX_PROXY=1`)**: D3DMetal 4.0b4 allocates UE5 RDG's DLSS `outputTexture` (`2880x1800 RGBA16Float`) as aliased, untracked placed textures on an `MTLHeap` (`heap != nil`, `isAliasable == YES`, `MTLStorageModeShared`, `MTLHazardTrackingModeUntracked`) whose pointer changes frequently as render passes shift. On macOS 15, `_MFXTemporalScalingEffectV3` intermittently fails to write newly switched aliased heap targets (leaving all-zero output), triggering 1-frame full-screen lightning flashes in UE5 post-processing. `app/spmfx.m` (`spmfx.dylib`, `-lobjc` only, loaded via `DYLD_INSERT_LIBRARIES` when `metalfx_active` on `arm64` macOS `< 26` unless `SILVER_METALFX_PROXY=0`) routes `MTLFXTemporalScaler.outputTexture` to a per-scaler persistent standalone `MTLStorageModePrivate` + `MTLHazardTrackingModeDefault` texture and copies the result back into the original target via `MTLBlitCommandEncoder` synchronized with the scaler's `fence`.
6. **NVIDIA GPU tier LOD drop (`D3DM_DEVICE_DESCRIPTION="NVIDIA GeForce RTX 3060"`)**: With `D3DM_ENABLE_METALFX=1`, D3DMetal switches DXGI `VendorId` from `0x1002` (AMD) to `0x10de` (NVIDIA) and `DeviceId` to `0x2684`, while keeping `Description` as `"AMD Compatibility Mode"`. Silver Palace matches GPU tiers by `Description` string, so `"AMD Compatibility Mode"` (as well as `RTX 2060` and `RTX 2070`) falls into a low-end NVIDIA tier with severely reduced mesh LOD distances (e.g., round fountains collapse to octagons at 3 m and squares at 5 m, even when AA is set to TSR). `NVIDIA GeForce RTX 3060` is the lowest NVIDIA tier that restores normal mesh LOD without unlocking Ray Tracing or RTX 4090 ultra presets. When `metalfx_active` and `raytracing != 1`, `wine_env()` defaults `D3DM_DEVICE_DESCRIPTION` to `"NVIDIA GeForce RTX 3060"` (overridable via environment variable).

Do not force `D3DM_DEVICE_DESCRIPTION="NVIDIA GeForce RTX 4090"` by default. It unlocks the game's Ray Tracing toggle, but also causes auto-detection to raise scalability presets to RTX 4090 high/ultra tiers and cuts M4 Pro FPS below 30.

## 5. Launcher, DPI, CN Client, and macOS 15 Quirks

### 5.1 macOS 15 Gating & CN Launcher Support

- `silverctl.sh` reports `runtime_arch=arm64` in `cmd_status()`, reports `check=rosetta|ok|FEX` in `cmd_diagnose()`, and relaxes `macos_below_recommended()` / `macos_old()` to minimum major version `15` for ARM64 runtimes.
- `app/Launcher.swift` mirrors this with `runtimeARM64`, `macOSTooOld`, and `macOSNoticeNeeded` so macOS 15+ users are not prompted to upgrade to macOS 27.
- CN official launcher support covers `SilverPalaceLauncherCN.exe`, `SilverPalaceMonitorCN.exe`, `Launcher.exe`, and `AppData/Roaming/SilverPalaceLauncherCN` across `silverctl.sh` (`LAUNCHER_PAT`), `app/spwin.c` (`targets[]`), `app/Features.swift` (`LauncherIO.bytesRead()`), and `app/Launcher.swift` (`OfficialArt.templateDir()`).

### 5.2 Retina DPI Synchronization & `spwin.exe` Fixes

- **Wine DPI**: Under FineWine ARM64, `apply_settings()` explicitly sets `HKCU\Control Panel\Desktop\LogPixels` to `192` when `RetinaMode=y` and `96` when `RetinaMode=n`.
- **`spwin.exe` DPI mismatch**: When `LogPixels=192`, `SilverPalaceLauncherCN.exe` (Qt6, Per-Monitor DPI Aware v2) renders at `2592x1472`. Previously `spwin.exe` was DPI-unaware, so `wineserver`'s `get_window_rectangles` scaled `GetClientRect` down to `1296x736`. `press()` then posted raw unscaled `WM_LBUTTONDOWN` coordinates `(1122, 588)`, missing the Start Game button at `(0.866, 0.80)`.
  - Fixed in `app/spwin.c` via `init_dpi()` (dynamically calling `SetProcessDpiAwarenessContext((HANDLE)-4)` with fallback to `SetProcessDPIAware()`) and `get_native_client_rect()` (temporarily matching the thread DPI context to `GetWindowDpiAwarenessContext(hwnd)` around `GetClientRect`).
- **Tray context menu hiding**: Qt6 tray context menus (`class=Qt693QWindowPopupSaveBits`) report `owned=0`, causing `spwin.exe /start`'s 100 ms loop to count them as unhidden launcher windows and immediately hide them. Added `is_popup_menu()` in `app/spwin.c` to skip classes containing `Popup` or equal to `#32768` in `HIDE`/`SHOW`/`PICK` modes.
- **ARM64 mouse-look env**: `wine_env()` in `silverctl.sh` enables `FINEWINE_RAW_MOUSE="${FINEWINE_RAW_MOUSE:-1}"` on `arm64` runtimes and passes through `FINEWINE_MOUSE_SCALE` when set.

### 5.3 `tpshell` (`WINE_SILVER_TPSHELL`)

Upstream's `tpshell` toggle sets `WINE_SILVER_TPSHELL=1|0` for a `dlls/kernel32/module.c` `GetProcAddress` stub patch (`silver_tpshell_retarget`) present only in upstream's `x86_64` Silver Wine. FineWine does not include that patch, so `tpshell` is a no-op under FineWine and can be turned off cleanly in Settings.

### 5.4 `record=full` Forces a Visible Metal HUD on macOS 15

Starting in upstream `v0.3.35` / `v0.4.0`, `silverctl.sh` enabled `MTL_HUD_ENABLED=1` alongside `MTL_HUD_OPACITY=0` and `MTL_HUD_DISABLE_MENU_BAR=1` even when `metal_hud=0` so `perf_sample` could compute average FPS for the main card (upstream `v0.4.3` removed the `record` setting and made this `else` branch unconditional).

Inspection of macOS 15.7.7's `dyld_shared_cache_arm64e` shows that macOS 15's Metal HUD (`Overlay.mm`) does not recognize `MTL_HUD_DISABLE_MENU_BAR` and keeps the overlay visible (`MTL_HUD_OPACITY` defaults to `0.703` and `0` does not hide the window as it does on macOS 26/27). Accordingly, `wine_env()` in this fork gates the invisible HUD `else` branch behind `[ "$(macos_major)" -ge 26 ]` so `metal_hud=0` stays hidden on macOS 15.

### 5.5 Game Location, Updates, and File Dialogs

- Keeping the game folder on macOS storage (pointed to via `./silverctl.sh set-exe game ...` / `Z:\...`) avoids APFS copies under `drive_c` so official launcher updates happen in place.
- Avoid `FINEWINE_NATIVE_FILE_DIALOGS` when locating an existing game inside the official launcher, or use in-prefix selection cleanly when native macOS file pickers map unexpected paths.

## 6. Building, Packaging, and Sharing

### 6.1 Building the Runtime (`runtime/build-finewine.sh`)

```bash
./runtime/build-finewine.sh all
```

Requirements and pitfalls:

- **PATH order**: Xcode (`DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer`) and Homebrew LLVM (`/opt/homebrew/opt/llvm/bin`, `/opt/homebrew/bin`) must precede Nix or GNU wrappers so builds do not accidentally link Nix libraries or invoke GNU `cp`.
- **Tarball staging**: `/var/folders` (`$TMPDIR`) is on a separate volume from workspace directories under `/Users`, so `cp -cR` fails mid-copy with `clonefile failed: Cross-device link` after creating the destination directory, causing fallback `cp -R` to nest folders (`wine/finewine-runtime/`). `runtime/build-finewine.sh` uses `/bin/cp -PR` explicitly.
- **Metadata**: Packaging writes `wine/.silver-wine` with `name`, `arch=arm64`, `ace=builtin`, `fex=1`, and `macos_min=15.0`. Running DXMT DLLs (`aarch64-windows/*.dll`, `i386-windows/*.dll`) are copied into `lib/wine/<arch>/` and `nvngx.dll` permissions are normalized (`0644`).

### 6.2 Building the App (`build-app.sh`)

```bash
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
export PATH="/usr/bin:/bin:/usr/sbin:/sbin:/opt/homebrew/bin:/opt/homebrew/sbin"
python3 -B app/Localization/check-strings.py
VERSION=0.4.7 ./build-app.sh
```

Notes:

- **Clang PATH trap**: Keep `/usr/bin` ahead of `/opt/homebrew/opt/llvm/bin` when running `./build-app.sh`. Apple `/usr/bin/clang` is required to build `spvram.dylib` and `spmfx.dylib` as universal `-arch x86_64 -arch arm64` binaries.
- **App version (`VERSION`)**: Without `VERSION=...`, `build-app.sh` defaults `CFBundleShortVersionString` to `0.2.0`, causing the launcher to report `v0.2.0` and show an upstream update banner even when running recent merged code.
- **Localization invariant**: Upstream's `app/Localization/check-strings.py` enforces 1-to-1 parity between UI literals and all 12 `.lproj` files.

### 6.3 Cross-Machine Sharing Checklist

1. **Audit `otool -L` on the packaged runtime**: Check all `.dylib`, `.so`, `wine`, and `wineserver` binaries for stray `/nix/store` or `/opt/homebrew` references before archiving. For example, if Homebrew/Nix environment leakage causes `wine/lib/libglib-2.0.0.dylib` to reference `/nix/store/.../libiconv.2.dylib`, rewrite it with `install_name_tool -change` to `/usr/lib/libiconv.2.dylib`.
2. **Files to transfer**:
   - `Silver Palace Launcher.app` (run `xattr -cr "/Applications/Silver Palace Launcher.app"` on the target Mac after AirDrop/network transfer so ad-hoc signing passes Gatekeeper).
   - `silver-finewine-arm64-fex-sp1.tar.xz` (~190 MB).
   - Optional: Apple's `Evaluation_environment_for_Windows_games_4.0_beta_4.dmg` (if offline, otherwise `"$CTL" get-d3dmetal --accept 4` or the in-app D3DMetal download button fetches the official 29 MB redist directly).
   - Optional: CN launcher directory or game directory.
3. **Target Mac initialization**:
   ```bash
   CTL="/Applications/Silver Palace Launcher.app/Contents/Resources/silverctl.sh"
   "$CTL" install-runtime --from /path/to/silver-finewine-arm64-fex-sp1.tar.xz
   "$CTL" get-d3dmetal --accept 4
   "$CTL" setup
   "$CTL" set dx 12
   "$CTL" set metalfx 1   # optional: enables DLSS-SR/DLAA via MetalFX on macOS 15+ (set 0 if dialogue GPU hang occurs)
   "$CTL" set retina 1
   ```
4. **Never copy your Wine prefix or account caches**: Generate a fresh prefix on the target Mac (`setup`). If copying game files directly, strip account/session state first (`Saved/HeSDK/Data/HeSDK*` and `Saved/webcache_6613`).

## 7. Upstream Sync & Maintenance

- **Remotes**: `upstream` points to `SELCORE/silver-palace-launcher` and `origin` points to the fork repository.
- **Expected conflict hotspots**: Upstream changes to `wine_env()`, `engine_apply()`, and `cmd_status()` in [silverctl.sh](silverctl.sh) as well as [app/Launcher.swift](app/Launcher.swift) `Runner` helpers and `importGPTK()`.
- **Post-merge invariants to check**:
  - `runtime_arm64()` strictly matches upstream's non-custom `runtime_flavor=arm64` mach9 experimental runtime (`[ "$(runtime_kv arch)" = arm64 ] && [ "$(setting runtime_flavor)" = arm64 ] && ! runtime_custom`), while `runtime_arch()` reports actual binary architecture (`arm64` vs `x86_64`). `prefix_wow()` checks `runtime_arch == arm64` so custom FineWine ARM64 builds keep D3DMetal 4.0b4, avoid `USER=crossover` overriding the existing user profile, and still get `xtajit.dll` WOW64 mapping.
  - `LAUNCHER_PAT` and `LAUNCHER_EXE_PAT` both cover `SilverPalaceLauncherGlobal` and `SilverPalaceLauncherCN`.
  - `fsr_metalfx_dir()` stays gated to `macos_major >= 26` because `MTLFXFrameInterpolator` does not exist on macOS 15.
  - `wine_env()` still uses subshell `export` + `exec` (so SIP does not strip `DYLD_INSERT_LIBRARIES`), gates invisible HUD logging to `macos_major >= 26`, preserves `FINEWINE_TRUST_FINEWINE_NVNGX=1` when `metalfx_active` on `arm64`, `D3DM_DEVICE_DESCRIPTION="${D3DM_DEVICE_DESCRIPTION:-NVIDIA GeForce RTX 3060}"` when `metalfx_active` and `raytracing != 1`, `MPSGRAPH_FORCE_DEVICE_PLACEMENT="${MPSGRAPH_FORCE_DEVICE_PLACEMENT:-1}"` and `SILVER_METALFX_PROXY=1` (colon-joined with `spvram.dylib` in `DYLD_INSERT_LIBRARIES`) when `metalfx_active` on `arm64` macOS `< 26`, `FEX_HIDEHYPERVISORBIT=1`, `FINEWINE_RAW_MOUSE="${FINEWINE_RAW_MOUSE:-1}"`, `FINEWINE_MOUSE_SCALE` passthrough, and `D3DMETAL_FRAMEWORK_PATH`, and keeps `$WINE_DIR/lib/external` first in `DYLD_FALLBACK_LIBRARY_PATH` when `runtime_arch == arm64`.
  - `apply_settings()` writes the 3 `NGXPath` registry keys when `metalfx_active` on `arm64`.
  - `d3dmetal_patch_macos15()` is invoked in `cmd_gptk_import()` and `engine_apply()`, and `d3dmetal_stale()` compares `D3DMetal.framework/Versions/A/D3DMetal`.
  - `cmd_gptk_import()` skips `libcrossarchitecture.*`, and `d3dmetal_pick()` allows version `4` on `arm64` macOS 15+ while rejecting `x86_64`-only version `3`.
  - `check-strings.py`, universal `file ...spvram.dylib ...spmfx.dylib`, `./build-app.sh`, and `./silverctl.sh diagnose` (`rosetta|ok|FEX`, `graphics|ok|D3DMetal 4.0b4`) all pass after rebuilding.

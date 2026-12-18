# Silver Palace Launcher for Mac: FAQ

**English** · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · [Français](FAQ.fr.md) · [Deutsch](FAQ.de.md) · [Español](FAQ.es.md) · [Русский](FAQ.ru.md) · [Português (Brasil)](FAQ.pt-BR.md) · [Bahasa Indonesia](FAQ.id.md)

Common problems and how to fix them. If nothing here helps, send a report from the launcher or ask on [Discord](https://discord.gg/y9mxJv2ctT).

## Installing and downloading

### 1. macOS won't open the app the first time

Open it from Applications. The app is not notarized, so macOS blocks the first launch: open **System Settings > Privacy & Security** and click **Open Anyway** once.

### 2. The download hangs at “Checking the official installer”, or says it couldn't reach the official installer's address

From some networks the official server doesn't answer. Since 0.3.34 the launcher waits at most 45 seconds per try and then downloads the installer straight from the official download network (CDN), so update the launcher first. If it still fails, download the PC installer from the official website yourself and choose it with **Settings > Game > Installed Game > Install from Installer…**.

### 3. It says “Download stalled” while the official launcher shows “Installing” (for example stopped at 44.1 GB)

The download is done and the official launcher is checking and unpacking the files. The download folder stops growing during that step, so older versions wrongly called it stalled. Since 0.3.33 it shows “Unpacking game files”. Don't press Resume; wait until it finishes. Unpacking needs disk space too, so keep enough free space.

### 4. Installing on an external disk, the installer says `Storage available: -1B`

This happened when the launcher's data was moved to an external disk and the install folder was a `Z:\Volumes\…` path. It is fixed in Silver Wine sp12 (launcher 0.3.30): check in **Settings > Wine** that the runtime is sp12 or newer. Keep the default install folder `C:\Program Files\SilverPalaceLauncherGlobal`; it is stored on the disk that holds the launcher's data, so it ends up on the external disk anyway.

### 5. The game is installed, but the launcher asks me to download it again (about 123 GB)

The launcher lost track of where the game is. Since 0.3.29 it searches again every 30 seconds while it is open. To search right away, press **Settings > Game > Installed Game > Search Again**. If it still doesn't find the game, send a report before downloading again. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Starting the game

### 6. Pressing Play does nothing, and Show Launcher says “no Qt platform plugin could be initialized”

Switching the graphics engine to D3DMetal removed d3d9.dll, which the official launcher's window needs. Fixed in 0.3.29: after updating, the file is put back by itself when you press Play. If it still happens, press **Settings > Advanced > Troubleshooting > Repair Launcher**.

### 7. The game window never shows up and memory keeps growing

It happens on macOS 26.2 and older (15 too). After updating macOS to 27 the game opened.

### 8. The game screen is black or looks frozen

Click the game window to bring it to the front. When other windows cover it, the game stops drawing.

### 9. Opening User Center shows a “fatal error” and the game closes

In-game web pages (User Center, the login window) are drawn by a built-in browser that can't use the GPU under Wine. Since 0.3.32 the launcher makes the game draw these pages without the GPU (`r.CEFGPUAcceleration=0` in Engine.ini) before each start. Update the launcher. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Logging in

### 10. Logging in ends in "Authentication failed"

The game's login opens in your default browser. With Safari as the default it failed; setting another browser such as Chrome as the default made it work.

### 11. The in-game login window is black

It happens with DX11. Set Settings > Game > DirectX to Auto or DX12.

### 12. Login fails with error -21001, or the login page keeps loading

The game couldn't reach its settings or login servers. Windows players see this too, so it is a network problem, not the launcher or Wine. Check that `login.elementagames.com` opens in your browser, and try another network (a phone hotspot) or a VPN to Singapore or Japan. A player whose Wi-Fi failed logged in fine on a phone hotspot.

## Picture and graphics

### 13. The game looks washed out, too bright and grey

This can happen when the game's HDR output is on. From 0.3.31 the launcher turns HDR off every time it starts the game. Quit the game and start it again from the launcher. If it still looks washed out, set Settings > Graphics > Engine to D3DMetal.

### 14. Black spots or holes on trees, hair, pillars and other objects

This is a known problem with the DXMT engine. In **Settings > Graphics**, set Graphics Engine > Engine to **D3DMetal** (the default) and start the game again. Details: [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. On a 4K monitor the game renders at 8K

Turn off "Retina resolution" in Settings > Graphics. Since 0.3.21 it turns itself off when macOS display scaling is 1x.

### 16. With MetalFX (DLSS) on, the game freezes and quits in a dialogue scene

This was reported as a GPU timeout with heavy settings such as 4K Very High. Turn off MetalFX in Settings > Graphics, set the in-game anti-aliasing to TSR or FSR, and lower volumetric fog and lighting quality to Medium.

## Controllers and chat

### 17. The controller isn't detected, or the button prompts keep switching between pad and keyboard

Check in Settings > Wine that the runtime is sp11 or newer, then reconnect the controller. If it still happens, please send a report.

### 18. I use a DualSense but see Xbox buttons (Y A X)

Choose PlayStation in Settings > Advanced > Controller > Button icons. It applies while the game is closed.

### 19. In chat, Korean letters only show after pressing Space

Still being fixed. Press Space once before Enter and the last letter goes in too.

## Performance

### 20. Less than 16 GB of memory, and the game stutters or quits

The game recommends 16 GB or more. Close other apps while playing, and try Low-spec in Settings > Wine.

## Still not fixed?

- Send a report from **Settings > Advanced > Report a Problem…**. Any language is fine.
- Ask in the [Discord community](https://discord.gg/y9mxJv2ctT).
- Known problems and other reports: [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues).

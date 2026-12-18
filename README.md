# Silver Palace Launcher for Mac (unofficial, experimental)

**English** · [한국어](docs/README.ko.md) · [日本語](docs/README.ja.md) · [简体中文](docs/README.zh-Hans.md) · [繁體中文](docs/README.zh-Hant.md) · [ไทย](docs/README.th.md) · [Français](docs/README.fr.md) · [Deutsch](docs/README.de.md) · [Español](docs/README.es.md) · [Русский](docs/README.ru.md) · [Português (Brasil)](docs/README.pt-BR.md) · [Bahasa Indonesia](docs/README.id.md)

Questions and problems: join the [Discord community](https://discord.gg/y9mxJv2ctT).

A launcher that runs the PC version of Silver Palace on Apple Silicon Macs with Wine and D3DMetal (Apple GPTK).
Not affiliated with Elementa Games, Epic Games, Apple or CodeWeavers. Any risk to your game account is your own.

## Requirements

| | |
|---|---|
| Chip | Apple Silicon (M1 or later). Intel Macs are not supported |
| macOS | 27 recommended. 26.6 or later is known to open the game. On macOS 26.2 the game never shows its window while its memory keeps growing ([#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)); the same Mac opens the game after updating to macOS 27. 26.3 to 26.5 are untested. The launcher itself starts on 14 Sonoma or later and, below 27, suggests updating once before Play |
| Rosetta 2 | Required (`softwareupdate --install-rosetta --agree-to-license`) |
| Disk | 115 GB free for the game (the official PC requirement; about 124 GB as macOS counts it), plus about 1 GB for Wine. The launcher checks this before it downloads the game |

### Expected Mac specs (estimates)

These are estimates, not tested limits. They follow the reports in the [Mac compatibility](#mac-compatibility-reports-so-far) table below, which has field and combat numbers only as players send them. The game is a Windows PC game that runs through Wine and Rosetta 2, so a Mac needs more than the official Windows specs (GTX 1060 and 12 GB RAM minimum, RTX 3060 and 16 GB recommended) suggest.

| | Minimum (estimate) | Recommended (estimate) | Tested |
|---|---|---|---|
| Chip | M1 Pro, M2 Pro, M3 or M4 | M3 Max, M4 Pro, M5 Pro or later | M5 Pro (16-core GPU) |
| Memory | 16 GB (8 GB Macs are not expected to run it well) | 24 GB or more | |
| macOS | 26.6 | 27 or later | 27 |
| Free space | 115 GB for the game + about 1 GB for Wine | Same, plus room for patches | |
| Silver Wine | Low-spec (about 56 MB download, about 1 GB less on disk; not faster) | Standard | Both |
| Settings | Low quality, upscaler on, 30 FPS limit | High quality, DLSS (MetalFX), 60 FPS | Title screen at 3600x2338, high quality: 60 FPS at 60 Hz (GPU about 12 ms a frame); 107-120 FPS at 120 Hz with DLSS (MetalFX). The game used about 2.2-2.8 GB of memory and 1.5-2.5 CPU cores at 60 FPS |

### Mac compatibility (reports so far)

What players and the maintainer saw on their own Macs. One report per row; a Mac that is not listed may still work.

| Mac | Chip | Memory | macOS | Graphics | Result | Notes | Source |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ Plays | Play on 12/14, measured with Metal HUD (scenes not noted, frames capped at 60): 50-58 FPS on average; in the longer sessions the worst second was 10-36 FPS. Metal HUD's process memory peaked at about 16 GB | maintainer |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ Plays | The same Mac as the 26.2 row, after updating macOS. In-game web pages (User Center) closed the game on DX11 until v0.3.32 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ Plays | 4K display at 1x: 3840x2160 with MetalFX since v0.3.21 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ Plays, with a problem | The game window opens on both. Sign-in only worked after changing the default browser from Safari to Chrome | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ Plays, with a problem | 4K Very High with DLSS Quality: GPU hang in a dialogue scene after about 15 minutes. Fine with MetalFX off and volumetric fog and lighting at Medium | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ Plays, with a problem | The in-game login page stayed black on DX11. Fine with DirectX set to Auto or DX12 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ Plays | The reporter played and said it ran smoothly | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ No game window | Memory grows about 125 MB a second and the window never opens, with both engines | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ No game window | Memory grows about 100 MB a second to 27 GB and the window never opens | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

Not reported yet: macOS 26.3 to 26.5, Macs with 8 GB, M1 and M2 chips, and FPS and memory in the field and in combat. **Add your Mac:** turn on **Settings > Graphics > Metal HUD**, play for a while with the game in front, then choose **Report a Problem > It works: share my Mac's results**. The report includes your Mac, macOS and settings, and the last game's memory, CPU and FPS for each minute (the first 5 minutes after the window opens, usually the title and login, are counted apart from the rest). Without Metal HUD the report has memory and CPU only.

## Install

1. Download `SilverPalaceLauncher.dmg` from [Releases](https://github.com/SELCORE/silver-palace-launcher/releases).
2. Open it and drag **Silver Palace Launcher** into **Applications**.
3. Open it from Applications. The app is not notarized, so macOS blocks the first launch:
   open **System Settings > Privacy & Security** and click **Open Anyway** once.

## Using the app

The window follows the layout of the same author's Azur Promilia launcher. The top shows the official launcher's own
background art (or, if you turn it on in Settings > Launcher, the hero video from the official website, playing silently);
the bar at the bottom holds a readiness card, the title, one big button and **Settings**. Art and video come from the
official sources and are stored only on your Mac (they are not in this repository or in releases).

On first launch the launcher asks for its language. It offers the 12 languages the game ships (Korean, English, Japanese,
Simplified and Traditional Chinese, Thai, French, German, Spanish, Russian, Portuguese and Indonesian) and preselects your
Mac's language, or English. You can change it later in Settings > Launcher.

The big button walks you through the steps:
1. **Set Up**: downloads the Silver Wine runtime (about 295 MB) and creates the Windows environment.
2. **Download**: downloads the PC installer from the [official website](https://silverpalace.elementagames.com), runs it
   in Wine to install the official launcher, and goes straight on to step 3. The installer is kept in the launcher's own
   data folder, not in Downloads, so macOS never asks for access to your folders. Follow the installer's window and accept
   its terms yourself.
3. **Download Game**: the official launcher downloads the game (about 42 GB) in the background with its window hidden.
   Progress shows on the left card.
4. **Play**: the hidden official launcher starts the game. The game only runs when the official launcher starts it: it
   checks a one-time launch value (`-Key`, shared memory and a pipe) from the launcher and quits within seconds without it.
   The launcher presses the official launcher's own Start button, so that value never passes through this app.
   If the official launcher or the game does not come up, it presses Start again after 5, 10 and 20 seconds (Settings >
   Launcher > Retry when Play fails; a banner shows the countdown with **Try Now** and **Stop**).

**Settings** (⌘,) slides in from the right: Game / Wine (the Silver Wine in use, winecfg, terminal) / Graphics (D3DMetal or DXMT,
MetalFX, GPTK import, Retina, Metal HUD, macOS Game Mode) / Launcher (language, after the game, menu bar and shortcuts, playtime,
background, updates) / Advanced (input, troubleshooting, check-up, anti-cheat, data folder, cleanup, uninstall).
**Check Everything** in Advanced checks the data folder disk, Wine, the Windows environment, Rosetta 2, the graphics engine,
the game files, the official launcher, the download, free space, leftover Wine processes and the internet connection in
one go, and offers a fix button where there is one. It changes nothing by itself.

### Features carried over from the Azur launcher

- **Menu bar icon**: status and today's playtime, Play, game screenshot, force quit and Report a Problem. With the icon on,
  closing the window keeps the launcher running in the menu bar.
- **Shortcuts** that work while the game is in front: ⌘⇧9 saves a screenshot of the game window to Pictures > Silver Palace
  (macOS asks once for Screen Recording permission), ⌃⌥⌘G force-quits the game, the official launcher and Wine.
- **After the game**: the window goes to the Dock while you play; when the game ends the launcher comes back, quits, or
  does nothing, as you choose.
- **Playtime**: today, the last 7 days, the total and the number of sessions, recorded on your Mac only.
- **Freeze watch**: when the game window is in front and the game has not responded for more than 30 seconds, the launcher
  warns you. Optionally it quits the frozen game after one more minute.
- **Memory guard**: until the game window appears, the launcher adds up the memory of every Wine process it started (the
  game, the official launcher, Wine's own services), counted the way Activity Monitor counts it. If that passes 70% of
  your Mac's memory (40% when macOS reports critical memory pressure) and the game still has no window, it pauses the
  game, saves a memory report for Report a Problem, and quits the game before macOS starts pausing apps. A game that
  has shown its window is never quit for its memory use.
- **Diagnostic log and graphics check-up**: when the game never shows a window, turn on Settings > Advanced > Diagnostic
  log and press Game Start once: the launcher records what Wine and the graphics engine were doing (errors, missing
  features, loaded DLLs, exceptions) in a size-capped log. Every problem report also runs a short graphics check-up
  without the game (does the GPU clock answer, what the graphics engine reports) and starts with a short view of the
  most telling lines, so they survive when the report is shortened for the GitHub link. Nothing here touches the game's
  files.
- **Report a Problem**: builds an English report (environment, state and recent logs) with email addresses, your user name,
  home folder path and launch tokens hidden, lets you read and edit it, then opens a prefilled GitHub issue. You may write the description in your own language.
- **Game Mode**: optionally forces macOS Game Mode on while you play (uses `gamepolicyctl`, which comes with Xcode).
- **Controller button icons** (Settings > Advanced > Controller): the game reads controllers only as XInput (Xbox) pads, so
  a DualSense shows Y A X prompts. Choose PlayStation and the launcher sets the game's own `SP.KeyIcon.ForceDeviceSet`
  value in the user config file `Engine.ini` before play, so the game uses its PS5 button icons (Xbox forces the Xbox
  icons; Game default removes the line). Game files are not touched.
- **In-game web pages** (User Center, the login window): the game draws them with a built-in Chromium whose GPU process
  can't start under Wine, and after six failed tries it closes the whole game. Before play the launcher sets the game's
  own `r.CEFGPUAcceleration=0` in `Engine.ini`, so these pages are drawn without the GPU. To undo it from Terminal:
  `./silverctl.sh set web_gpu 1` (removes only the line the launcher wrote).
- **Text input fix**: hands finished characters from the Mac input method to the game, so Korean, Japanese and Chinese
  text does not break apart.
- **Storage**: move the data folder (Wine, the Windows environment and the game) to an external APFS or Mac OS Extended
  disk and back, clean up logs, downloaded archives and temporary files, or uninstall while keeping or removing the game.

While you play, a few more things happen on their own:

- The official launcher runs only to start the game and while it downloads or patches the game. While this launcher's
  window is open, it starts the official launcher hidden in advance and pauses it (`SIGSTOP`) once it has checked for
  updates, so Play only wakes it and presses its Start button, and the main screen shows each step (Settings > Launcher >
  **Pre-start the official launcher when this launcher opens**, on by default). Closing the window or quitting the app
  quits it.
- The official launcher keeps one CPU core busy even after the game is up. The game keeps running without it once it has
  started, but quitting it earlier made the game quit too, so the launcher quits it once the game window is up and the
  game has run for 2 minutes (Settings > Launcher > **Quit the official launcher once the game window is up**, on by default). A window you
  opened with **Show Launcher** and a launcher that is downloading are left alone. With the setting off, the launcher is
  moved to macOS background priority (`taskpolicy -b`) instead, and back when the game ends or when you open its window
  (`./silverctl.sh set launcher_bg 0` turns that off too).
- The official launcher's window stays hidden. Play hides it even if you opened it with **Show Launcher** before, and
  when you close it with its own close button, the next start is hidden again.
- Because the hidden launcher starts the game, macOS can open the game window behind other windows, where the game stops
  drawing and looks black. If the launcher is the active app when the game window appears, it hands the focus to the game
  and only then moves its own window to the Dock, so the focus cannot fall to another app such as a browser.

### Launcher updates

On start and every 3 hours the launcher checks the latest GitHub release. When a newer version exists it shows a banner
with **Update** and **What's New** (the release notes). With Settings > Launcher > Install new versions automatically (on
by default) it updates by itself when the window opens, unless the game runs, Game Start or a download is in progress, or
the official launcher window is shown. Updating downloads `SilverPalaceLauncher.zip`, checks its SHA-256 (computed by GitHub), bundle ID,
version and code signature, then quits and reopens as the new version. The version it replaced is kept, so Settings >
Launcher can roll back to it. It only replaces the app inside /Applications or ~/Applications. Game updates are done by
the official launcher.

### Publishing a release

Releases are built on the maintainer's Mac, not in GitHub Actions:
```
./release-mac.sh v0.3.2
```
It checks that the tree is clean and pushed and that `docs/releases/<tag>.md` exists, builds the app with that version
(mingw-w64 is needed for `spwin.exe`: `brew install mingw-w64`), checks its signature and translations, packages
`SilverPalaceLauncher.dmg` (install) and `SilverPalaceLauncher.zip` (in-app updater), then creates the tag and the GitHub
release with `gh` (`brew install gh`, then `gh auth login` once). The release notes are `docs/releases/<tag>.md`, which
the launcher shows before updating, followed by `docs/releases/footer.md`. The `release` workflow does the same in
GitHub Actions, but only when started by hand. A local build without publishing: `./build-app.sh && ./make-dmg.sh`.

Translations live in `app/Localization/<language>.lproj/Localizable.strings`, keyed by the Korean source strings.
`python3 app/Localization/check-strings.py` (CI runs it) checks that every language has every string with the same
placeholders, that every string in the app and in `silverctl.sh` messages has a translation, and that none is left unused.

## Why D3DMetal

Silver Palace is an Unreal Engine 5 game with both D3D11 and D3D12 (SM6) renderers. DXMT only supports D3D11, so the default
engine is D3DMetal from Apple's GPTK, which handles D3D11 and D3D12. Without it the launcher falls back to DXMT and
starts the game with `-dx11`.

The default is D3DMetal 4 from the GPTK 4.0 beta 4 (it needs macOS 27). Apple's GPTK license allows non-commercial
distribution of the whole D3DMetal.framework and the redist files (sections 2A(iii) and 2C), so the `d3dmetal-4.0b4`
release of this repo has the GPTK 4.0 beta 4 `redist` folder, unmodified, with Apple's License.rtf. On macOS 27 the
launcher shows that license in Settings > Graphics > Get D3DMetal 4 and downloads it only after you agree
(`./silverctl.sh d3dmetal-license`, `./silverctl.sh get-d3dmetal --accept`); it checks the SHA-256 and Apple's
signature before installing. The `d3dmetal-3.0` release holds GPTK 3.0 the same way: Settings > Graphics > D3DMetal
version switches between 4.0 beta (default) and 3.0 (`get-d3dmetal --accept 3`; 3.0 also runs below macOS 27).
This launcher is free, which that license requires. You can still download
"Evaluation environment for Windows games" from developer.apple.com and import it yourself (Settings > Graphics >
Import…); on older macOS, use GPTK 3.0 that way. If a Mac on macOS 27 still has an imported D3DMetal 3,
Settings > Graphics suggests getting D3DMetal 4.

On Macs with 16 GB of memory or less, D3DMetal would tell the game it can use about two thirds of the Mac's memory as
graphics memory (Metal's recommended working set, about 10.7 GB on a 16 GB Mac). The launcher lowers that to half of the
Mac's memory (8 GB on a 16 GB Mac) so macOS and Wine keep enough: `spvram.dylib` (`app/spvram.m`) is loaded into the
Wine processes and caps `recommendedMaxWorkingSetSize`, which D3DMetal passes on to the game. Setting `vram_cap`
(Settings > Graphics) is off by default until it has been tried in game (ACE has not been tested with it); Macs with more than 16 GB are not touched. `SILVER_VRAM_CAP_MB=<MB>`
forces a value for testing.

## Command line

```
./build-app.sh                         # build/Silver Palace Launcher.app
./silverctl.sh setup                   # Wine runtime + Windows environment + D3DMetal (if found)
./silverctl.sh install-runtime         # replace Wine in place with this launcher's Silver Wine
./silverctl.sh get-game [--force]      # Download button: official installer (if needed), install, then game-update
./silverctl.sh game-update [--show] [--force]  # the official launcher downloads or patches the game (--show: with its window)
                                       # get-game and game-update stop first if free space is below the official 115 GB;
                                       # --force skips that check
./silverctl.sh install [installer.exe] # without a file, uses the installer the launcher downloaded
./silverctl.sh set-exe game <game.exe> # choose the executable yourself
./silverctl.sh link-game <folder>      # or import a game folder copied from a Windows PC
./silverctl.sh probe                   # engine, DX11/DX12, anti-cheat → verdict
./silverctl.sh play                    # the hidden official launcher starts the game (steps and times: logs/play-times.log)
./silverctl.sh launcher-warm [<pid>]   # pre-start the official launcher hidden; with the pid of the process it waits
                                       # for (the app), it is paused once ready and quit when that process ends
./silverctl.sh launcher-quit [--warm]  # quit the hidden official launcher (--warm: only a pre-started, idle one)
./silverctl.sh playtime                # total, today and the last 7 days
./silverctl.sh diagnose                # one line per check: check=<id>|ok|warn|fail|<value>
./silverctl.sh memory                  # what the memory guard sees now: Wine processes, their memory, the limits
./silverctl.sh gfx-probe               # graphics check-up without the game: what the engine reports, GPU clock (read-only)
./silverctl.sh report                  # English problem report with personal details hidden (logs/report-*.txt)
./silverctl.sh cleanup [--apply logs,runtime,temp,crashes,update]   # runtime: old Wine versions and cached archives
./silverctl.sh move-home <folder>      # move the data folder to another disk (move-home --internal moves it back)
./silverctl.sh uninstall --keep-game   # or --all to remove the game too
```
Settings: `./silverctl.sh set engine d3dmetal|dxmt`, `set dx auto|11|12`, `set metal_hud 1`, `set extra_args "-windowed"`,
`set game_mode_force 1`, `set auto_quit 1`, `set mem_guard 0|1` (the memory guard, on by default), `set wine_log 0|1` (diagnostic log), `set game_hangul 0|1`, `set left_cmd_ctrl 0|1`, `set launcher_close 0|1`, `set launcher_warm 0|1`, `set launcher_bg 0|1`,
`set tpshell 0|1` (Silver Wine only, on by default in silverctl; new app installs since 0.3.27 start with it off. When on, Wine gives Tencent's protection shell stand-ins for two
ntdll functions; ACE may treat that as tampering, so the account could be banned. The value is always passed to Wine as
`WINE_SILVER_TPSHELL`, because Silver Wine builds disagree on what an unset value means.),
`set metalfx 0|1` (D3DMetal only; on by default in silverctl, but new app installs start with it off in the first-run setup,
after a report of a GPU-timeout quit with MetalFX at 4K Very High. It passes `D3DM_ENABLE_METALFX=1`, so the game's anti-aliasing list offers
DLSS, which D3DMetal runs on Apple's MetalFX upscaler. How ACE treats it is not known yet. The game inherits the value
from the official launcher, so a change quits that launcher right away when it is hidden and idle; otherwise the next
Play restarts it.)

## Wine runtime

The launcher uses one Wine: Silver Wine (`silver-wine-cx26.3.0-dxmt0.80-sp13`), built only for this game from CrossOver
26.3 sources with DXMT 0.80 and the ACE patches below. It is built on a Mac with `runtime/release-wine-mac.sh` and
published as the `wine-sp13` release (and `wine-sp13-lite` for slower Macs); the launcher checks its SHA-256 before installing it. Since sp3 a game window
that cannot be seen (behind other windows, or with the screen locked) draws at most 60 frames a second, as a visible
one does on a 60 Hz display: on the title screen behind another window that saved about 0.8 CPU core. Since sp10 Wine
is built with SDL2, so a DualSense, DualShock 4, Switch Pro or other known controller reaches the game as an XInput
controller (the only way the game reads controllers; before, only Xbox controllers worked). Since sp11 small stick moves near
the centre are ignored, so they do not make the game switch its button prompts between controller and keyboard. Since sp12 a folder on an external disk
(`Z:\Volumes\<disk>\...`) reports its free space, so the official installer no longer shows "Storage available: -1B" there.
Since sp13 the Dock and menu bar stay hidden while the game is full screen and in front, so the pointer at the bottom edge no longer brings up the Dock and the Mac cursor.

- `install-runtime` replaces the Wine in `wine/` in place. It refuses while the game, the official launcher or any other
  Wine program runs, and puts the old Wine back if the swap fails.
- When a launcher update brings a newer Silver Wine, the app replaces it by itself the next time nothing is running.
  Settings > Wine has the same action as a button.
- `install-runtime --from <tar.xz>` installs a Wine you built yourself (for example with `runtime/build-wine.sh`). It is
  named after its `.silver-wine` marker, and the launcher never replaces it by itself; `install-runtime` without
  `--from` goes back to Silver Wine.
- Wine versions and the ACE module from earlier launcher versions (`runtimes/`, `engines/ace/`) stay on disk until you
  remove them with Settings > Advanced > Cleanup or `cleanup --apply runtime`.

### ACE patches

The game folder contains Tencent's Anti-Cheat Expert (ACE), which stock Wine cannot run.
[Endfield_FineWine](https://github.com/stoicswe/Endfield_FineWine), which runs Arknights: Endfield (also ACE) on Mac,
ported the ACE patches of Linux dw-proton to CrossOver 26.3, and Silver Wine builds them in: Rosetta 2 exception fixes
(`0F 1F` NOP, privileged instructions), msync fixes for UE5's many worker threads, the ntoskrnl kernel functions,
callbacks and server objects that ACE's kernel component needs, and NtDelayExecution waits on QPC. Silver Wine's
`.silver-wine` marker says `ace=builtin`, so they are always on; Settings > Advanced only has the tpshell switch (see
`set tpshell` above). No patch files are stored here: `runtime/build-wine.sh` downloads them at pinned commits, and its
header lists each one.

## Contributing

Problem reports, test results from your Mac, translation fixes and pull requests are welcome. See
[CONTRIBUTING.md](CONTRIBUTING.md) for how to report, build the app, and what changes the project will and will not take.

## License

The launcher's own code is under the [MIT License](LICENSE). The Silver Wine runtime it downloads is built from Wine
(LGPL 2.1+), DXMT 0.80 (MIT) and the Endfield_FineWine patches (GPL 3.0), so each runtime archive is distributed
under the GPL 3.0; sources and details are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). Silver Palace and its
official launcher belong to Happy Elements; this project is not affiliated with them.

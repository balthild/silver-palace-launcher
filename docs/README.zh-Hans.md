# Silver Palace Mac 启动器（非官方，实验性）

[English](../README.md) · [한국어](README.ko.md) · [日本語](README.ja.md) · **简体中文** · [繁體中文](README.zh-Hant.md) · [ไทย](README.th.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · [Bahasa Indonesia](README.id.md)

提问和解决问题：欢迎加入 [Discord 社区](https://discord.gg/y9mxJv2ctT)。

这是一个在 Apple 芯片 Mac 上用 Wine 和 D3DMetal（Apple GPTK）运行 Silver Palace PC 版的启动器。
本项目为非官方项目，与 Elementa Games、Apple、CodeWeavers 无关。游戏账号出现的任何问题需自行承担。

## 需要什么

| | |
|---|---|
| 芯片 | Apple 芯片（M1 或更新）。不支持 Intel Mac |
| macOS | 推荐 27。已确认 26.6 或更高版本可以启动游戏。在 macOS 26.2 上游戏窗口不会出现，只有内存不断增长（[#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)）。同一台 Mac 更新到 macOS 27 后可以启动。26.3 到 26.5 尚未测试。启动器本身可在 14 Sonoma 及以上打开，低于 27 时会在开始游戏前提示一次更新 |
| Rosetta 2 | 必需。在“终端”中运行 `softwareupdate --install-rosetta --agree-to-license` |
| 存储空间 | 游戏需 115 GB（官方 PC 配置要求，按 macOS 的算法约 124 GB），Wine 约 1 GB。下载游戏前启动器会检查剩余空间 |
| Apple GPTK | 推荐（见下方 [D3DMetal](#d3dmetal-apple-gptk)） |

### Mac 预估配置（估计）

这些是估计值，不是测试出的极限。它们依据下面 [Mac 兼容性](#mac-兼容性目前收到的报告) 表中的报告，野外和战斗的数据会随报告陆续补上。游戏是 Windows PC 游戏，通过 Wine 和 Rosetta 2 运行，所以 Mac 需要比官方 Windows 配置（最低 GTX 1060 和 12 GB 内存，推荐 RTX 3060 和 16 GB）更宽裕。

| | 最低（估计） | 推荐（估计） | 已测试 |
|---|---|---|---|
| 芯片 | M1 Pro、M2 Pro、M3、M4 | M3 Max、M4 Pro、M5 Pro 或更新 | M5 Pro（16 核 GPU） |
| 内存 | 16 GB（8 GB 的 Mac 预计运行不流畅） | 24 GB 或以上 | |
| macOS | 26.6 | 27 或更新 | 27 |
| 剩余空间 | 游戏 115 GB + Wine 约 1 GB | 同左，并留出补丁空间 | |
| Silver Wine | 低配版（下载约 56 MB，磁盘少占约 1 GB；不会更快） | 标准版 | 两者 |
| 游戏设置 | 低画质、开启超分辨率、限制 30 FPS | 高画质、DLSS（MetalFX）、60 FPS | 标题画面，3600x2338，高画质：60 Hz 下 60 FPS（GPU 每帧约 12 ms）；120 Hz 下用 DLSS（MetalFX）107-120 FPS。60 FPS 时游戏占用约 2.2-2.8 GB 内存和 1.5-2.5 个 CPU 核心 |

### Mac 兼容性（目前收到的报告）

玩家和开发者在自己的 Mac 上看到的结果。每行一份报告。表里没有的 Mac 也可能可以运行。

| Mac | 芯片 | 内存 | macOS | 图形 | 结果 | 说明 | 来源 |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ 可以玩 | 12/14 实际游玩，用 Metal HUD 测量（未记录场景，帧率封顶 60）：平均 50-58 FPS；较长的几局里最低的一秒为 10-36 FPS。Metal HUD 的进程内存最高约 16 GB | 开发者 |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ 可以玩 | 与 26.2 那一行是同一台 Mac，升级 macOS 后可以启动。游戏内网页（用户中心）在 DX11 下会让游戏退出，v0.3.32 已修复 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ 可以玩 | 4K 显示器（1 倍）：从 v0.3.21 起配合 MetalFX 以 3840x2160 渲染 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ 可以玩，有问题 | 两个版本都能打开游戏窗口。把默认浏览器从 Safari 换成 Chrome 后才能登录 | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ 可以玩，有问题 | 4K 极高 + DLSS 质量：约 15 分钟后在对话场景中 GPU 卡死。关闭 MetalFX、体积雾和光照调到中后正常 | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ 可以玩，有问题 | DX11 下游戏内登录页面是黑的。DirectX 设为自动或 DX12 后正常 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ 可以玩 | 报告者玩过，说运行流畅 | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ 游戏窗口不出现 | 两种引擎下内存都以每秒约 125 MB 增长，窗口始终不出现 | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ 游戏窗口不出现 | 内存以每秒约 100 MB 增长到 27 GB，窗口不出现 | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

尚无报告：macOS 26.3 到 26.5、8 GB 内存的 Mac、M1 和 M2 芯片，以及野外和战斗中的 FPS 与内存。**添加你的 Mac：** 打开 **设置 > 图形 > Metal HUD**，让游戏保持在最前面玩一段时间，然后选择 **报告问题 > 运行正常：分享我的 Mac 的结果**。报告会包含你的 Mac、macOS 和设置，以及上一局每分钟的内存、CPU 和 FPS（窗口出现后的前 5 分钟，通常是标题和登录，会单独统计）。不开 Metal HUD 时只有内存和 CPU。

## 安装

1. 从 [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest) 下载 `SilverPalaceLauncher.dmg`。
2. 打开磁盘映像，把 **Silver Palace Launcher** 拖到“应用程序”文件夹。
3. 从“应用程序”中打开。该 App 未经公证，所以第一次打开时 macOS 会阻止它。请在 **系统设置 > 隐私与安全性** 中点按一次 **仍要打开**。

## 开始使用

第一次打开时会询问启动器的语言。可以从游戏支持的 12 种语言中选择，之后也可以在 **设置 > 启动器** 中更改。

右下角的大按钮会显示下一步要做的事，按顺序点按即可。

1. **开始准备**：下载为 Silver Palace 编译的 Wine（Silver Wine），并创建 Windows 环境。
2. **下载**：从[官方网站](https://silverpalace.elementagames.com)下载 PC 安装程序，在 Wine 中运行以安装官方启动器，然后直接进入第 3 步。安装程序的步骤和条款同意请自己完成。
3. **下载游戏**：官方启动器会隐藏窗口，在后台下载游戏（约 42 GB）。进度显示在左侧卡片上。
4. **开始游戏**：隐藏的官方启动器会启动游戏。游戏只有由官方启动器启动才能运行，所以本启动器会替你按下官方启动器的开始按钮。账号登录在游戏内进行。

游戏更新也由官方启动器在后台完成。想查看官方启动器的界面时，请按 **显示启动器**。

## D3DMetal (Apple GPTK)

Silver Palace 是虚幻引擎 5 游戏，所以默认图形引擎是支持 DirectX 12 的 D3DMetal。D3DMetal 不能再分发，需要自己下载：在 [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games) 用 Apple 账户下载“Evaluation environment for Windows games”，然后在 **设置 > 图形** 中导入。如果没有，则使用 DXMT 以 DirectX 11 模式启动。

## 设置（⌘,）

- **游戏**：已安装的游戏和官方启动器、游戏文件夹检查、DirectX（自动/DX11/DX12）、游戏参数
- **Wine**：正在使用的 Wine、winecfg、Wine 终端、C 盘
- **图形**：D3DMetal/DXMT、MetalFX、导入 D3DMetal、Retina、Metal HUD、macOS 游戏模式
- **启动器**：语言、游戏结束后的操作、菜单栏图标和快捷键、游戏时长、背景、更新
- **高级**：输入、故障排除、反作弊、数据文件夹、清理、卸载

**高级 > 反作弊** 中的 **tpshell 兼容处理** 在新安装时默认关闭（自 0.3.27 起，已有设置不变）。它会向腾讯保护壳提供两个 ntdll 函数的替代函数；如果反作弊将此视为篡改，账号可能会被封禁。

## 便捷功能

- **菜单栏图标**：状态和今天的游戏时长、开始游戏、截图、强制退出、报告问题
- **快捷键**：⌘⇧9 截取游戏窗口（保存到“图片 > Silver Palace”），⌃⌥⌘G 强制退出游戏、官方启动器和 Wine
- **游戏期间**：启动器窗口会收进程序坞，游戏结束后重新出现（可以更改）
- **游戏时长**：今天、最近 7 天、总计。只记录在这台 Mac 上
- **卡死检测**：游戏窗口超过 30 秒没有响应时会提醒你，也可以设置为再等 1 分钟后自动关闭
- **内存守护**：在游戏窗口出现之前，启动器会把它启动的所有 Wine 进程（游戏、官方启动器、Wine 服务）的内存加起来，算法与“活动监视器”相同。如果在没有窗口的情况下超过 Mac 内存的 70%（内存压力为“严重”时为 40%），它会先暂停游戏，保存一份用于问题报告的内存记录，然后在 macOS 开始暂停应用之前关闭游戏。已经显示过窗口的游戏不会因为内存占用而被关闭
- **诊断日志与图形检查**: 如果游戏窗口始终不出现，请在 设置 > 高级 中开启“诊断日志”，然后按一次开始游戏。启动器会把 Wine 和图形引擎的动作（错误、缺失的功能、加载的 DLL、异常）记录到有大小上限的日志中。每次生成问题报告时，还会在不启动游戏的情况下运行一次简短的图形检查（GPU 时钟是否应答、图形引擎报告的数值），并在报告开头放一段只含最关键内容的摘要，这样即使报告因 GitHub 链接长度被截断也能保留下来。不会改动游戏文件。
- **报告问题**：生成隐藏了个人信息的英文报告，并可作为 GitHub Issue 提交；说明可以用中文填写
- **文字输入修正**：防止游戏内的中文、日文、韩文输入被拆散
- **存储空间**：可以把数据文件夹（Wine、Windows 环境、游戏）移到外置 SSD，也可以清理或卸载

## 启动器更新

启动时会检查新版本，有新版本时会先显示更新内容再更新。会核对下载文件的校验和与签名，并保留替换前的版本，可以在 **设置 > 启动器** 中回退。

## 遇到问题时

- 游戏画面发黑或看起来卡住时，请点按游戏窗口，把它移到最前面。被其他窗口遮挡时，游戏会停止绘制。
- 如果仍然不行，请通过 **设置 > 高级 > 报告问题…** 发送报告。
- 命令行、构建、Wine 运行环境等技术内容请见[英文 README](../README.md)。

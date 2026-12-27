<p align="center">
  <img src="SickoBanner.png">
</p>

<h1 align="center">👺 SickoMenu 简体中文汉化版</h1>

<p align="center">
  <a href="https://github.com/chenikunli/SickoMenu-zh-CN/actions"><img src="https://img.shields.io/github/actions/workflow/status/chenikunli/SickoMenu-zh-CN/build.yml?style=flat-square&label=构建"></a>
  <a href="https://github.com/chenikunli/SickoMenu-zh-CN"><img src="https://img.shields.io/github/license/chenikunli/SickoMenu-zh-CN?style=flat-square&label=许可证"></a>
  <a href="https://dsc.gg/sickos"><img src="https://img.shields.io/badge/Discord-加入服务器-5865F2?style=flat-square&logoColor=white" alt="Discord"></a>
</p>

这是基于 [SickoMenu](https://github.com/g0aty/SickoMenu) 制作的简体中文界面汉化源码，用于学习游戏机制、研究反作弊系统以及在私人环境中进行实验。

> **仅限教育和实验用途。请勿在公开房间中使用，也不要用来影响其他玩家的正常游戏。**

## 目录

- [免责声明](#免责声明)
- [合规使用要求](#合规使用要求)
- [功能概览](#功能概览)
- [支持的平台](#支持的平台)
- [下载与安装](#下载与安装)
- [默认快捷键](#默认快捷键)
- [编译方式](#编译方式)
- [GitHub Actions 自动编译](#github-actions-自动编译)
- [参与贡献](#参与贡献)
- [致谢](#致谢)

## 免责声明

本项目由本汉化维护者维护，基于上游 SickoMenu 源码制作，不代表 Innersloth LLC，也未得到 Innersloth LLC 的官方认可或支持。

本项目仅用于教育、研究和非商业实验。下载、编译、安装或使用本项目，即表示你同意：

- 你将自行承担使用本项目产生的一切责任；
- 不使用本项目违反 Innersloth 服务条款或干扰公开游戏；
- 不将本项目用于骚扰、恶意破坏、作弊或影响不知情玩家；
- 开发者和贡献者不对账号封禁、数据丢失、游戏损坏或任何直接、间接损失负责。

游戏相关内容可能属于 Innersloth LLC 的知识产权，版权归其所有。请同时遵守 [Among Us Modding Policy](https://www.innersloth.com/among-us-mod-policy/) 和游戏服务条款。软件按“现状”提供，不附带任何明示或默示保证。

## 合规使用要求

使用 SickoMenu 即表示你同意：

1. 只在所有参与者知情并同意的私人房间中使用；
2. 不在公开比赛中利用功能，也不借此骚扰其他玩家；
3. 尊重 Innersloth 的服务条款和游戏完整性；
4. 如果误入公开房间，立即使用 `PAUSE BREAK` 快捷键禁用菜单。

滥用可能导致 Among Us 账号受到处罚甚至永久封禁。本项目不鼓励作弊。如发现不当使用，请通过 [Discord](https://discord.gg/sickos) 反馈。

## 功能概览

SickoMenu 包含大量游戏内工具，以下是部分示例：

- 穿墙（`CTRL`）；
- 查看幽灵；
- 外观混淆功能；
- 缩小视野；
- 禁用击杀动画；
- SickoChat（`/sc [消息]`）；
- 雷达、回放、ESP、玩家和房主工具；
- 角色能力、任务、破坏、舱门及自定义设置。

完整功能列表请查看 [`FEATURES.md`](FEATURES.md)。部分功能可能受到安全模式、房主权限、游戏版本或平台限制。

## 截图

<p align="center">
  <img src="screenshot.png">
</p>

## 支持的平台

- ✅ Steam：支持；
- ✅ itch.io：支持；
- ✅ Epic Games：支持；
- ✅ Microsoft Store / Xbox App（Windows）：支持；
- 🟡 非正版版本：可能可以运行，但不提供支持，也不鼓励使用；
- ❌ iOS / iPadOS / Android：不支持；
- ❌ Nintendo Switch / Xbox 主机 / PlayStation：不支持。

请使用与 Among Us 平台和版本匹配的 DLL。上游游戏更新后，菜单可能需要重新适配。

## 下载与安装

### Windows

构建完成后，在本仓库的 **Actions → Build SickoMenu DLLs → Artifacts** 中下载 `SickoMenu-Release.zip`。也可以使用仓库 Releases 中发布的版本（如有）。

压缩包通常包含：

- `SickoMenu.dll`：需要通过可靠的 DLL 注入器加载；
- `version.dll`：放入包含 `Among Us.exe` 的游戏目录，由游戏代理加载；
- `LICENSE`：许可证文件。

常见游戏目录入口：

- **Steam**：库中右键 Among Us → 管理 → 浏览本地文件；
- **itch.io**：打开你平时运行 `Among Us.exe` 的目录；
- **Epic Games**：库中右键 Among Us → 管理 → 安装位置；
- **Microsoft Store / Xbox App**：在应用安装目录中找到 Among Us 文件夹。WindowsApps 目录可能需要额外权限。

不要混用不同 Among Us 版本、不同构建配置或不同来源的 DLL。安装前建议备份游戏文件。

### Linux（Proton / Wine）

Linux 仅建议尝试 `version.dll` 代理方式：

1. 将 `version.dll` 放入 Among Us 游戏目录；
2. 在 Steam 启动选项中加入：

   ```text
   WINEDLLOVERRIDES="version=n,b" %command%
   ```

如果仍无法加载，可以使用 `protontricks` / `winecfg` 将 `version` DLL 覆盖设置为原生 Windows DLL。不同发行版和 Proton 版本的行为可能不同，本项目不提供 Linux 运行保证。

### macOS

macOS 只能通过 CrossOver、Wine、PlayOnMac 或 Whisky 等兼容层尝试 `version.dll` 代理方式。需要在对应 Wine bottle 的 Among Us 目录中放置 DLL，并将 `version` 设置为 Native Windows DLL。Apple Silicon 设备通常需要兼容的 64 位 Wine 环境。该方式未经本汉化项目实机验证。

## 默认快捷键

| 操作 | 快捷键 |
|---|---|
| 显示菜单 | `DELETE` |
| 显示雷达 | `INSERT` |
| 显示控制台 | `HOME` |
| 显示回放 | `END` |
| 修复破坏 | `PAGE DOWN` |
| 穿墙 | `CTRL` |
| 紧急禁用 SickoMenu | `PAUSE BREAK` |

快捷键可以在游戏内 **设置 → 快捷键** 中自定义。

## 编译方式

### Windows 本地编译

需要 Visual Studio 2022，并安装“使用 C++ 的桌面开发”、MSVC v143 工具集和 Windows SDK。项目目标平台为 `x64`，工程使用 C++20。

在 Visual Studio 的 x64 Native Tools Command Prompt 中，从项目根目录执行：

```bat
MSBuild.exe SickoMenu.sln /m /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143
MSBuild.exe SickoMenu.sln /m /p:Configuration=Release_Version /p:Platform=x64 /p:PlatformToolset=v143
```

主要输出位置：

- `x64\Release\SickoMenu.dll`；
- `x64\Release_Version\version.dll`。

`Debug` 与 `Debug_Version` 配置也可用于调试。

### GitHub Actions 自动编译

仓库中的 [`.github/workflows/build.yml`](.github/workflows/build.yml) 会在推送代码、创建 Pull Request 或手动运行时启动 Windows 编译。工作流会分别构建 `Release` 和 `Debug`，检查两个 DLL 是否生成，并上传：

- `SickoMenu-Release.zip`；
- `SickoMenu-Debug.zip`。

在 GitHub 仓库的 **Actions** 页面打开对应运行记录，即可从 **Artifacts** 下载构建包。

## 参与贡献

欢迎提交翻译修正、兼容性报告和代码改进：

1. Fork 本仓库；
2. 创建功能分支：`git checkout -b feature/your-feature-name`；
3. 提交修改：`git commit -am "说明你的修改"`；
4. 推送分支：`git push origin feature/your-feature-name`；
5. 创建 Pull Request。

请让每个提交保持目标单一，并在提交说明中清楚描述修改内容。涉及游戏功能、网络行为或安全模式的改动，请先在 Issue 或 Discord 中讨论。

## 上游项目与许可证

- 上游项目：[g0aty/SickoMenu](https://github.com/g0aty/SickoMenu)；
- 本项目许可证：见 [`LICENSE`](LICENSE)；
- 汉化说明：见 [`README-zh-CN.md`](README-zh-CN.md)、[`TRANSLATION-NOTES.md`](TRANSLATION-NOTES.md) 和 [`BUILD-zh-CN.md`](BUILD-zh-CN.md)。

## 致谢

- [BitCrackers](https://github.com/BitCrackers) 团队及其 [AmongUsMenu](https://github.com/BitCrackers/AmongUsMenu)；
- [KulaGGin](https://github.com/KulaGGin)；
- [tomsa000](https://github.com/tomsa000)；
- [cddjr](https://github.com/cddjr)；
- 所有参与上游项目和本汉化项目的贡献者。

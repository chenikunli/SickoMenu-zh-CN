# SickoMenu 简体中文汉化源码（非官方）

本目录基于 SickoMenu 上游源码制作，目标是提供简体中文界面。此汉化包不隶属于 SickoMenu 原作者，也不代表上游官方发布。

## 本次修改

- 翻译了菜单导航、设置、ESP、雷达、回放、玩家、房主、任务、破坏、舱门等多个界面的常见标签、按钮和提示。
- 为 DirectX/ImGui 菜单增加中文字体加载：优先使用 `C:\\Windows\\Fonts\\msyh.ttc`（微软雅黑），其次尝试 `simhei.ttf`（黑体），最后回退到 Arial。
- 保留原有功能代码和快捷键逻辑；未主动修改游戏功能实现。

## 重要说明

1. 这是**汉化源码初版**，不是已经编译并通过游戏实测的 DLL。部分低频提示、日志、动态拼接文本和游戏内专有名词仍可能显示英文。
2. 字体加载依赖 Windows 字体文件。若系统没有微软雅黑或黑体，回退到 Arial 后中文可能显示为方框。
3. 项目原生使用 Dear ImGui。中文字符范围使用项目现有的全字符范围；在某些系统上可能增加字体图集占用。
4. 当前运行环境无法执行 Windows MSVC/MSBuild，因此没有在此处生成或验证 `SickoMenu.dll` / `version.dll`。请先在隔离环境中编译和测试。
5. 建议仅在获得所有参与者同意的私人房间中使用，并遵守游戏服务条款。使用第三方修改工具可能导致账号处罚。

## 编译方式（Windows）

需要 Visual Studio 2022，并安装“使用 C++ 的桌面开发”工作负载及 MSVC v143 工具集。

在项目根目录打开 `SickoMenu.sln`，选择 `x64` 平台：

- 编译 `Release`：生成 `SickoMenu.dll`
- 编译 `Release_Version`：生成 `version.dll`

也可在已配置 MSBuild 的开发者命令提示符中执行：

```bat
MSBuild.exe SickoMenu.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143
MSBuild.exe SickoMenu.sln /p:Configuration=Release_Version /p:Platform=x64 /p:PlatformToolset=v143
```

请按上游项目的发布说明使用对应平台的 DLL。不要将本汉化源码生成的文件与其他版本的 DLL 混用。

## 上游项目

- GitHub： https://github.com/g0aty/SickoMenu
- 上游许可证：见 `LICENSE`

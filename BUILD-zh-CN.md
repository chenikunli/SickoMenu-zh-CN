# SickoMenu 简体中文汉化版 - DLL 编译说明

## 当前状态

本包是汉化源码，不包含已编译的汉化 DLL。项目目标为 Windows x64，使用 Visual Studio 2022 / MSVC v143 / C++20。

## 方法一：GitHub Actions（无需本地安装 Visual Studio）

1. 在 GitHub 新建一个空仓库。
2. 将本目录中的全部文件和隐藏目录（尤其是 `.github/workflows/build.yml`）上传到仓库根目录。
3. 打开仓库的 **Actions** 页面，并允许运行 Actions。
4. 选择 **Build Project** 工作流，点击 **Run workflow**。
5. 等待 Release 和 Debug 两个任务完成。
6. 在本次工作流运行页面的 **Artifacts** 区域下载 `Release`。其中应包含 `SickoMenu.dll`、`version.dll` 和 `LICENSE`。

如果仓库的 Actions 页面没有显示工作流，确认 `.github/workflows/build.yml` 已上传到默认分支。

## 方法二：Windows 本地编译

1. 安装 Visual Studio 2022，并勾选“使用 C++ 的桌面开发”。
2. 确认安装 MSVC v143、Windows 10/11 SDK。
3. 用 Visual Studio 打开 `SickoMenu.sln`。
4. 选择平台 `x64`，配置 `Release`。
5. 生成 `SickoMenu` 项目。
6. 再选择配置 `Release_Version`（若配置列表显示为 `Release_Version`），生成 `version` 项目。
7. 生成文件通常位于 `x64\Release\SickoMenu.dll` 与 `x64\Release_Version\version.dll`。以实际构建输出为准。

也可以在 **x64 Native Tools Command Prompt for VS 2022** 中，于项目目录运行：

```bat
MSBuild.exe SickoMenu.sln /m /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143
MSBuild.exe SickoMenu.sln /m /p:Configuration=Release_Version /p:Platform=x64 /p:PlatformToolset=v143
```

## 注意

- 首次编译成功不等于游戏内测试通过。
- 目前汉化覆盖属于初版，少量动态文本、日志或游戏专有名称仍可能显示英文。
- 请先备份原版文件；不要将未经验证的 DLL 注入正式在线对局。
- 如果编译失败，请提供完整的 MSBuild 输出/错误列表，尤其是第一条 `error`，不要只截最后一行。

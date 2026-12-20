# KCAD 2027 SDK

**Windows x64 · v0.5.0 · ABI 1 · C / C++**

[下载开发包 / Download SDK](https://github.com/yuan60814-ux/KCAD-SDK/releases/latest) · [KCAD 2027](https://github.com/yuan60814-ux/KCAD-2027) · [API](API.md) · [授权 / Terms](LICENSE.md)

给 KCAD 添加一个菜单、一条命令或一项绘图操作。只需包含 [kcad_plugin.h](kcad_plugin.h)，无需安装 Qt 或链接 KCAD 的导入库。SDK 可免费用于开发免费或收费插件。

Build menus, commands and drawing tools for KCAD with one [public header](kcad_plugin.h). No Qt installation or KCAD import library is required. The SDK is free to use for free and paid plug-ins.

## 第一次画线 · Draw your first line

1. 从 [Releases](https://github.com/yuan60814-ux/KCAD-SDK/releases/latest) 下载文件名以 `Public-SDK.zip` 结尾的附件并解压。仓库快照只含示例和开发文件，预编译 DLL 在发行附件中。
2. 在 KCAD 2027 Windows x64 中新建空白图纸，选择「插件 → 安装插件…」并打开 `bin/menu_plugin.dll`。
3. 打开「绘图示例 → 画 50 mm 水平线」，或输入 `EXAMPLE.LINE50`。在指定起点时输入 `0,0` 并回车，即可画出从 (0, 0) 到 (50, 0) 的线段。按 Ctrl+Z 撤销，拾点时按 Esc 取消。

Download and extract the `Public-SDK.zip` release asset for the prebuilt DLLs. Open a blank drawing in KCAD 2027 Windows x64, then choose **Plugins → Install Plugin** and select `bin/menu_plugin.dll`. Type `EXAMPLE.LINE50`, enter `0,0` for the start point and press Enter. The line ends at (50, 0). Press Ctrl+Z to undo or Esc to cancel a pending pick.

## 示例 · Samples

| 文件 / File | DLL | 命令 / Command | 功能 / Action |
| --- | --- | --- | --- |
| [menu.c](menu.c) | `menu_plugin.dll` | `EXAMPLE.LINE50` | 创建顶层菜单并画线 / Add a menu and draw a 50 mm line |
| [hello.cpp](hello.cpp) | `hello_plugin.dll` | `EXAMPLE.HELLO` | 显示消息 / Show a message |
| [geometry.cpp](geometry.cpp) | `geometry_plugin.dll` | `DEMO.LINE` | 拾取两个端点画线 / Pick two points to draw a line |
| [geometry.cpp](geometry.cpp) | `geometry_plugin.dll` | `DEMO.LENGTH` | 先选择曲线，再统计总长度 / Measure the total length of selected curves |

## 独立编译 · Build locally

从包含 `CMakeLists.txt` 的目录执行以下命令。需要 CMake 3.22 或更高版本，以及支持 C11 和 C++17 的 Windows x64 编译器。任选一组命令。

Run one of the following command sets from the directory containing `CMakeLists.txt`. Use CMake 3.22 or newer and a Windows x64 toolchain with C11 and C++17 support.

### MinGW-w64

~~~powershell
cmake -S . -B build-mingw -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-mingw --parallel
cmake --install build-mingw --prefix out
~~~

### Visual Studio 2022

~~~powershell
cmake -S . -B build-vs -G "Visual Studio 17 2022" -A x64
cmake --build build-vs --config Release
cmake --install build-vs --config Release --prefix out
~~~

编译生成的插件位于 `out/bin/`。开发自己的插件时，请更换 DLL 文件名、命令 ID 和菜单标签。同名插件更新前，先在「插件 → 卸载插件」中移除旧版，重启 KCAD 后安装新版。插件与 KCAD 共用进程，只安装可信 DLL。

The built plug-ins are in `out/bin/`. Give your own plug-in a unique DLL name, command ID and menu label. To update a DLL with the same name, uninstall the old plug-in and restart KCAD before installing the replacement. Install only trusted DLLs because they run in the KCAD process.

[开发指南 / API guide](API.md) · [反馈问题 / Report an issue](https://github.com/yuan60814-ux/KCAD-SDK/issues) · [官方网站 / Website](https://cad.kambide.xyz/)

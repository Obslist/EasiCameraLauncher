# EasiCameraLauncher · 希沃视频展台轻量启动器

希沃视频展台轻量启动器（EasiCameraLauncher）：解决展台软件启动时没有任何视觉反馈、老师误以为没启动而反复点击的问题。

## 功能行为

- 双击后立即显示置顶提示窗（显示 `photo.png`），同时检测希沃视频展台。
- **展台已在运行**：直接把它切到前台（最小化状态会自动还原）。
- **展台未运行**：调用展台启动器（只执行一次），等主界面出现后切到前台，然后自身退出。
- **单实例**：连续点击只会保留一个实例，多余的立即退出。
- 最长等待 **60 秒**，到点自动退出，不留下任何后台进程。
- 淡入结束后界面完全静止，无转圈动画。

## 使用方法

1. 解压，保持 `Launcher.exe` 与 `photo.png` 在同一个文件夹。
2. 双击 `Launcher.exe`：首次运行会按展台默认安装路径搜索启动器，找不到时会提示手动选择。
3. 初始化时可选择在桌面生成快捷方式（快捷方式图标使用展台图标）。

## 说明

- 支持 **Windows 10 / 11 x64**；原生程序，不依赖 .NET 或任何运行库。
- 程序本体约 **33 KB**；显示提示窗期间内存约 9 MB，静止时 CPU 占用约 0.5%。
- 判断展台是否已运行时按进程名 `EasiCamera.exe` 或“窗口标题 + 安装目录”双重匹配，避免被同名窗口误判。
- 源码在本仓库；构建需要 [TinyCC](https://bellard.org/tcc/)，`build.bat` 优先使用同目录 `tcc\tcc.exe`，没有则使用 PATH 中的 `tcc`。

## 项目结构

| 文件 | 说明 |
| --- | --- |
| `EasiCameraLauncher.c` | 程序源码（C 语言） |
| `build.bat` | Windows 构建脚本 |
| `kernel32x.def` / `user32x.def` | 导入函数定义 |
| `photo.png` | 提示窗显示的图片 |
| `LICENSE` | GPL-3.0 许可证 |

## 从源码构建

1. 安装 TinyCC（TCC），将 `tcc.exe` 放入项目目录下的 `tcc\` 文件夹，或加入系统 PATH。
2. 双击运行 `build.bat`，即可生成启动器可执行文件。

## 下载

最新版本：[v1.0.0](https://github.com/Obslist/EasiCameraLauncher/releases/tag/v1.0.0)

- 打包好的程序：`EasiCameraLauncher-v1.0.0.zip`
- 源码包：`v1.0.0.zip` / `v1.0.0.tar.gz`

## 许可证

本项目基于 [GPL-3.0](LICENSE) 许可证开源。

> （注：部分内容由豆包 AI 生成）
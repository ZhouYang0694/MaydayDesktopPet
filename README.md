# 五月之约

把五月天的一个瞬间，放在桌面上。

初次打开，只有一颗粉球。点一下，看它侧过脸。换到《一颗苹果》，阿信会把青苹果轻轻抛起，再接回掌心。想热闹一点，也可以把整辆飞天巴士开过来。

![粉球转头、阿信接住青苹果、兔兔拔卜卜、倔强卜皱眉的实时动画预览](docs/may.gif)

## 下载 2.0

| 系统 | 安装包 | 安装方法 |
| --- | --- | --- |
| macOS 12 及以上 · Apple 芯片和 Intel | [下载通用版 DMG](https://github.com/ZhouYang0694/MaydayDesktopPet/releases/download/v2.0.0/MaydayDesktopPet-2.0.0-macOS-universal.dmg) | 打开磁盘映像，把「五月之约」拖入「应用程序」。 |
| Windows 10 1809 及以上、Windows 11 · x64 | [下载 EXE 安装程序](https://github.com/ZhouYang0694/MaydayDesktopPet/releases/download/v2.0.0/MaydayDesktopPet-2.0.0-Windows-x64-Setup.exe) | 双击安装，之后可在开始菜单打开，在系统的「已安装的应用」中卸载。 |

[查看版本说明与文件校验值](https://github.com/ZhouYang0694/MaydayDesktopPet/releases/latest)。下载时选择 **DMG** 或 **Setup.exe**。GitHub 另附的 Source code 是源码。

这是独立制作的歌迷项目。Mac 版采用本地签名，未做 Apple 公证。Windows 安装程序没有发布者证书。首次打开可能看到系统提示，请核对下载来源和校验值。更新已有版本时，先从菜单栏或系统托盘退出桌宠。

## 和桌宠一起玩

- **点一下**触发当前款式的动作。平时会轻轻呼吸、看向鼠标。拖动可以换位置。
- **右键点桌宠**可以换款、翻名片、收起或打开设置。在 macOS 上也可以按住 Control 点按。
- **点菜单栏或系统托盘里的圆脸**可以添加桌宠、暂时隐藏全部、重新显示或退出。打开鼠标穿透后，从这个入口恢复点击。
- 想安静一点，可以在设置中暂停动画、调大小、取消置顶，或让大家沿桌面底部排好。

| 可以试着搜 | 试试看 |
| --- | --- |
| 恋爱ING | 点团员领喊，或依次按下 L、O、V、E。 |
| 兔兔拔卜卜 | 按住一会儿，让兔兔多抱一会儿卜卜，再松手。 |
| 七号公园 | 在站姿和坐姿之间切换。点坐姿那款，看看冠佑身边的小机器人。 |
| 笑忘歌 | 一边是阿信和小玫瑰牵手对唱，一边是歌迷手拉手围成圈。 |
| 爱情万岁 | 从专辑封面的五张脸，切换到蓝格子衬衫的复刻合影。 |

30 个入口收录了 39 款场景。带成员按钮的款式可以选一个人、几个人或同台全员。再次启动会记住上次放置的桌宠、位置和设置。

## 关于名片

每一款都配了一张横版名片。点「查看出处」才会打开浏览器。也可以在这里[按款式找出处](references/README.md)。应用本身离线运行，无需账号。图层和公开名片随安装包提供，原始照片不随包分发。

## 自己构建

在安装了 Xcode 命令行工具和 Python 3 的 Mac 上运行以下命令。生成资源会用到 Core Graphics 和 Core Text，仓库已经包含所需插画。

```bash
bash tools/build.sh mac
bash tools/dmg.sh
```

生成的应用位于 `$(cat build/latest-mac)/五月之约.app`，DMG 和名片 PDF 位于 `dist/`。运行 `bash tools/build.sh test` 可以在已登录的 Mac 桌面上验证交互，测试使用独立的临时设置。

编译 Windows 版还需要 Zig 0.14.1。在 Mac 上运行 `ZIG=/path/to/zig bash tools/build.sh windows`。将生成的 `build/Mayday.exe` 和 `build/media/` 放在一起使用。在 Windows 上用 Inno Setup 6 编译 `windows/Setup.iss` 可得到安装程序。完整步骤见 [双平台构建与安装验证](.github/workflows/packages.yml)。

维护者也可在 Mac 本地构建后，运行 `python3 tools/windows_input.py`，将生成的测试压缩包暂存到未发布的 Release 草稿。手动运行工作流时填入该资源的数字 ID 和 SHA-256，即可单独执行 Windows 安装测试。留空则从源码构建两端。测试压缩包只用于构建，发布前从草稿移除。

### 项目结构

| 目录 | 职责 |
| --- | --- |
| `core/` | 两端共用的 C++17 动作、表情、点击判断、选择和状态保存。 |
| `artwork/` | 自制桌宠插画、图标、分层和绘制工具。 |
| `macos/` · `windows/` | AppKit 与 Core Animation、Win32 与 GDI+ 原生窗口和菜单。 |
| `references/` | 场景名称、介绍、动作提示、成员和来源。 |
| `tools/` · `tests/` | 打包、名片、预览、资源和交互检查。 |

动画由程序实时计算。不同窗口共享同款图层，关闭最后一个使用它的窗口后释放。README 动图只用于展示。

运行 `bash tools/build.sh test` 或 `bash tools/build.sh all` 会为每一款连续创建三个场景，检查第二、第三个场景能否复用解码结果，再关闭全部场景，检查图片引用是否已释放。`build/footprint.csv` 分别记录解码次数、图层占用和测试进程的内存占用。

## 许可与署名

个人制作的非官方歌迷项目，和五月天、相信音乐、STAYREAL 没有隶属或代言关系。**MIT 许可仅覆盖程序代码**。角色、插画、图标、名片和预览等内容另见[美术与素材说明](ARTWORK.md)。

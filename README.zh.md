# Fate/Extra CCC 反编译与PC移植版

[English](README.md) | [日本語](README.ja.md) | **简体中文**

![21:9的标题画面](docs/pictures/title-21-9.webp)

本项目由两部分组成：

- PSP游戏 **Fate/Extra CCC**（日版，NPJH50505）的**反编译**。所有函数都用C或C++重写，用当年的编译器编译后，与原版机器码完全一致。游戏本体的代码
  已经全部完成。
- 用这些代码制作的**原生移植版**。它不是模拟器，而是在Windows和Linux上直接运行的普通程序。

## 移植版

**[下载0.1.3版](https://github.com/KurigohantoKamehameha/ccc-decomp/releases)**，支持Windows和Linux。您需要自备游戏的光盘镜像（`.iso`），首次启动时程序会让您选择。
目前还是早期版本，请多留几个存档，遇到问题请[告诉我们](#报告问题)。

程序没有数字签名，首次启动时Windows可能会提示“Windows已保护你的电脑”，请依次点击**更多信息**和**仍要运行**。下载页面上的校验值可以用来确认文件是否完好。

**macOS：** 适用于搭载Apple芯片（M1及更新）的Mac的版本正在测试，目前还不能下载。发布时它是单个应用，拖入“应用程序”文件夹即可。它同样没有签名，所以首次启动会被macOS阻止：请打开**系统设置**中的**隐私与安全性**，点击底部的**仍要打开**。只需操作一次。

### 画面

左边是PSP原本的分辨率，右边是移植版：

![同一地点在PSP分辨率和移植版中的画面](docs/pictures/resolution.webp)

每秒30帧与60帧的对比：

![镜头以30帧和60帧转动](docs/pictures/smooth-60-fps.webp)

- 支持包括4K在内的**任意分辨率**，所有3D画面都按屏幕的分辨率绘制。
- **每秒60帧**，也可以选择原版的30帧。游戏速度不变，中间的画面根据游戏中的动作计算得出。
- 支持**Vulkan、Direct3D 12和OpenGL**，以及精确的软件渲染。可以选择使用哪块显卡。
- 可选功能：平滑边缘、让远处的贴图更清晰、让文字和2D图像更清晰，以及用Anime4K提升动画画质。
- 可以使用为PPSSPP制作的**高清材质包**。材质包不属于本项目。

### 任意画面比例

原版和默认的比例是16:9。其他比例不会拉伸画面，而是显示更多的场景；菜单、对话和提示会用满整个宽度。立绘和动画保持原有比例，四周用游戏战斗画面的
网格装饰。

| 4:3 | 16:10 |
|---|---|
| ![4:3的校舍](docs/pictures/field-4-3.webp) | ![16:10的校舍](docs/pictures/field-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![16:9的校舍](docs/pictures/field-16-9.webp) | ![21:9的校舍](docs/pictures/field-21-9.webp) |

32:9：

![32:9的校舍](docs/pictures/field-32-9.webp)

战斗中，HP和指令会移到画面边缘：

| 4:3 | 16:10 |
|---|---|
| ![4:3的战斗](docs/pictures/battle-4-3.webp) | ![16:10的战斗](docs/pictures/battle-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![16:9的战斗](docs/pictures/battle-16-9.webp) | ![21:9的战斗](docs/pictures/battle-21-9.webp) |

32:9：

![32:9的战斗](docs/pictures/battle-32-9.webp)

对话中的长句会利用多出来的宽度：

| 4:3 | 16:10 |
|---|---|
| ![4:3的对话](docs/pictures/dialogue-4-3.webp) | ![16:10的对话](docs/pictures/dialogue-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![16:9的对话](docs/pictures/dialogue-16-9.webp) | ![21:9的对话](docs/pictures/dialogue-21-9.webp) |

32:9：

![32:9的对话](docs/pictures/dialogue-32-9.webp)

### 战斗、迷宫和菜单

![战斗中的一个回合](docs/pictures/battle-exchange.webp)

| 迷宫 | 战斗 |
|---|---|
| ![迷宫](docs/pictures/dungeon.webp) | ![选择回合的指令](docs/pictures/battle.webp) |

| 主菜单 | 商店 |
|---|---|
| ![主菜单](docs/pictures/menu.webp) | ![商店](docs/pictures/shop.webp) |

### 日语、英语和中文

可以在游戏中切换语言，切换后从同一个地方继续，存档通用。三种语言可以装在一起。

| | 需要什么 |
|---|---|
| **日语** | 只需要原版游戏的光盘镜像 |
| **英语** | 爱好者翻译补丁（1.0版）的ZIP文件，安装时会加到您的日版游戏上 |
| **简体中文** | 汉化完成版（V3.2）的光盘镜像，可以单独使用，也可以和日版一起安装。从下一个版本开始支持 |

两个翻译都由各自的团队制作，不属于本项目。本项目不包含、不提供，也不链接任何含有游戏内容的文件。

![同一段对话的日语、英语和中文](docs/pictures/languages.webp)

#### 致谢

正是因为有两个爱好者团队翻译了整部游戏并无偿分享给大家，我们才能用英语和中文玩到它。衷心感谢：

**英语：CCC Translation Team**

| | |
|---|---|
| cj_iwakura | 制作人、编辑 |
| esperknight | 破解 |
| rikkuchou | 翻译 |
| ItsumoKnight | 翻译、补丁程序的构思 |
| Kotcrab | 破解、补丁程序 |
| Cargodin、IgorAkou、RoboticBomber | 修图 |
| EDreamer | 翻译 |
| Kinsei | 质量检查 |
| JS | 翻译、工具 |
| SnowyAria | 翻译（战斗） |
| khikari | 翻译、补丁程序的插画 |
| Telephone_ghost | 测试 |

**简体中文：月海原外语研究社**

| | |
|---|---|
| 泠 | 组长 |
| 菜菜萝卜 | 程序 |
| 泠、Dye、T、根号三、六条、山酱、Poyo、misato、Godstick、阿飞、污羽、莲姐、黑绘式 | 翻译 |
| 泠、Dye、Y、sumu、T、邻人、天然音、SSeP、根号三 | 校对 |
| anti_paradox、阿灯、梨央、娅刻拉、松鼠、一缕花、桂枝、意林、苍崎阴谋论、恨盈蠹纸 | 润色 |
| 助手、十十浣、小羽、阿祈、酱油 | 修图 |
| 梨央 | 全线精修 |
| 来歌、琉璃 | 汉化组特别鸣谢，以及汉化粉丝群和测试交流群的朋友们 |

名单来自两个翻译附带的说明。如果移植版中的英语或中文有问题，请先告诉我们，不要去打扰翻译团队。

### 操作

- 菜单、战斗、迷宫和对话全部支持**键盘和鼠标**，所有按键都可以修改。
- 支持PlayStation、Xbox等**手柄**，游戏中显示的按键图标会随使用的设备变化。
- 用右摇杆或鼠标控制的**自由视角**，范围有所限制，以保持画面自然。
- **用键盘输入名字**。
- 随游戏镜头摇晃的**振动**。
- **DualSense**：按从者颜色发光的灯条、当作鼠标使用的触摸板、体感视角、带阻力的扳机键，以及由音效生成的触觉反馈。目前只用模拟的手柄测试过。

### 便利功能

- 剧情和战斗的**四倍速快进**。会自动翻页，遇到选项时停下。
- 语音结束后自动翻页的**自动模式**，还可以在历史记录中重听语音。
- **快速存档和快速读档**、切换区域时的自动存档，以及旧存档的备份。
- 可以导入和导出**PSP存档**。
- **拍照模式**（实验性）、截图，以及隐藏界面。
- 减少画面摇晃和闪烁的选项。

![快进剧情](docs/pictures/fast-forward.webp)

### PC设置

以上功能都可以在游戏自己的选项画面中设置，设置页面的外观也与游戏一致。

![显示设置页面](docs/pictures/pc-settings.webp)

### 安装和MOD

首次启动时，选择您自己的光盘镜像，程序会复制需要的数据。光盘版和PlayStation Store版都可以使用，都不需要模拟器。

| 语言 | 英语补丁 |
|---|---|
| ![选择语言](docs/pictures/installer-language.webp) | ![英语补丁的选项](docs/pictures/installer-english.webp) |

MOD是放在`mods`里的文件夹或ZIP文件，可以替换游戏的任何文件。程序还可以把图像导出为PNG，把音乐和语音导出为WAV，方便制作MOD。详细说明见
[移植版的文档](port/README.md)（英语）。

### 今后的计划

macOS版、触屏操作和成就。完整列表见[路线图](port/ROADMAP.md)（英语）。

# 反编译

## 游戏本体的代码

![各模块的进度](docs/progress/game.svg)

游戏本体的代码已经全部一致。目前的工作是为函数命名和统一类型。

## 库

![各个库的进度](docs/progress/libraries.svg)

游戏中附带的中间件和SDK代码。移植版只替换它们之下的PSP系统部分。

两张图的数据见[docs/PROGRESS.md](docs/PROGRESS.md)。

## 文档

以下文档均为英语。

| 文档 | 内容 |
|---|---|
| [准备工作和工具](docs/TOOLS.md) | 构建方法、编译器，以及每个工具的用途 |
| [贡献者指南](AGENTS.md) | 规则和日常工作流程 |
| [匹配](docs/MATCHING.md) | 如何让函数与原版一致，以及重要的编译器规律 |
| [可读性](docs/READABILITY.md) | 目前的工作：让代码更易读的计划和分工 |
| [命名](docs/NAMING.md) | 命名的分工和共用的类型 |
| [引擎](docs/ENGINE.md) | 游戏的结构 |
| [模块](docs/MODULES.md) | 地址范围与子系统的对应关系 |
| [平台](docs/PLATFORM.md) | 原生移植需要替换的部分 |
| [移植版](port/README.md) | 构建方法、层次结构，以及如何添加新平台 |
| [笔记](docs/NOTES.md) | 每次工作的发现 |

## 报告问题

移植版的改进离不开大家的反馈。图像错位、文字放不下、没有声音之类的小问题也欢迎报告。请[提交Issue](https://github.com/KurigohantoKamehameha/ccc-decomp/issues)，
用中文、英语或日语写明：

- 您做了什么，发生了什么，原本应该怎样
- 版本（`READ ME.txt`的第一行）、操作系统和显卡
- 如果能在画面上看到问题，请附上截图
- `problem-report.txt`：在PC设置（系统）中选择“报告问题”，程序会生成该文件，并打开所在文件夹和报告页面。如果游戏无法启动，请改为发送`save`文件夹中的`log.txt`和
  `log-before.txt`
- 如果每次都在同一处发生，请附上发生之前的存档

AMD显卡、Steam Deck，以及DualSense的振动和扳机键还没有在实机上测试过，能正常使用的报告同样欢迎。请绝对不要附上游戏本体或其中的任何部分。

## 许可证

代码和工具以GNU General Public License v3.0或更高版本发布，见[LICENSE](LICENSE)。Fate/Extra CCC及其数据的权利归各权利人所有，本项目不授予任何与游戏有关的权利。
第三方代码和致谢见[docs/TOOLS.md](docs/TOOLS.md#credits)。

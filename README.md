# 作业1：线性表 —— 模仿QQ音乐播放器

这是一个用 C 语言实现的命令行音乐播放器。程序使用**单链表**管理歌曲列表，使用**链式队列**管理播放队列，使用**链式栈**管理播放历史，并提供完整的菜单交互界面。

## 功能

### 歌曲管理（单链表）

- 添加歌曲（歌曲名称、歌手、专辑）
- 按歌曲名称删除歌曲（正确处理头节点、中间节点、尾节点）
- 修改歌曲信息（直接回车可保留原字段的值）
- 按歌曲名称查询歌曲
- 显示全部歌曲
- 按歌曲名称排序（冒泡排序，可选功能已实现）
- 统计歌曲数量、随机选择一首歌曲

### 播放队列（链式队列）

- 初始化队列
- 把歌曲加入播放队列（按歌曲名称从歌曲列表中查找）
- 出队并播放歌曲
- 显示播放队列
- 随机打乱播放队列（Fisher-Yates 洗牌算法）
- 清空播放队列并释放内存

### 播放历史（链式栈）

- 初始化栈
- 入栈（每次播放或随机播放后记录）
- 出栈
- 显示播放历史（从最近播放的歌曲开始显示）
- 清空播放历史并释放内存

退出程序时会统一释放歌曲链表、播放队列和播放历史占用的全部动态内存。

## 目录结构

```text
.
├── README.md
├── music-play
│   └── music_player.c   # 作业主程序
└── tests
    ├── run_tests.py     # 编译并运行端到端测试和单元测试
    └── unit_tests.c     # 链表、队列、栈的单元测试
```

## 编译和运行

源文件使用 UTF-8 编码保存。

### Windows（Dev-C++ 自带的 MinGW GCC / 按文档的编译方式）

```powershell
cd music-play
gcc music_player.c -o music_player.exe -fexec-charset=GBK
./music_player.exe
```

`-fexec-charset=GBK` 会把程序里的中文字符串转换为 Windows 控制台能够正确显示的 GBK 编码。

### UTF-8 终端（PowerShell 7、Windows Terminal、Linux、macOS）

```powershell
cd music-play
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 music_player.c -o music_player
```

在原始 Windows PowerShell 中运行 UTF-8 版本前，可先执行 `chcp 65001` 切换控制台代码页。代码只使用了标准 C 库，不依赖操作系统专用接口。

## 使用方法

程序启动后显示主菜单：

```text
========== 音乐播放器 ==========
1. 歌曲管理
2. 播放队列管理
3. 播放历史查看
4. 播放歌曲（从队列中播放）
5. 随机播放（从歌曲列表中随机选择）
0. 退出程序
```

典型操作流程：

1. 选择 `1` 进入歌曲管理，先添加几首歌曲，再用 `5` 查看歌曲列表。
2. 选择 `2` 进入播放队列管理，用 `1` 把已有歌曲加入播放队列。
3. 在“播放队列管理”的 `4` 可以随机打乱播放队列。
4. 返回主菜单后选择 `4`，从队列中取出一首歌播放；播放记录会自动压入播放历史栈。
5. 主菜单选择 `3` 查看播放历史；选择 `5` 会从歌曲列表中随机选择一首歌播放。

输入菜单编号以外的内容时，程序会提示“无效的选择，请重新输入！”并重新显示菜单，不会进入死循环。

## 主要函数

| 模块 | 函数 |
| --- | --- |
| 链表 | `createListNode`、`addSongToList`、`findSongInList`、`deleteSongFromList`、`modifySongInList`、`displayAllSongs`、`sortSongsByName`、`getListLength`、`getRandomSong`、`freeSongList` |
| 队列 | `initQueue`、`enqueue`、`dequeue`、`displayQueue`、`clearQueue`、`shuffleQueue` |
| 栈 | `initStack`、`push`、`pop`、`displayStack`、`clearStack` |
| 菜单/输入 | `showMainMenu`、`showSongMenu`、`showQueueMenu`、`inputSong`、`readLine`、`readInt` |

## 测试

测试脚本会寻找 GCC，使用严格警告选项重新编译程序，然后自动运行一套覆盖完整菜单流程的端到端测试，以及链表/队列/栈的单元测试。

```powershell
python tests/run_tests.py
```

如果 `gcc` 不在 `PATH` 中，可以用 `CC` 环境变量指定编译器路径，或修改 `tests/run_tests.py` 中的候选路径。

测试覆盖：

- 四首歌曲的添加、显示、查询（存在/不存在）
- 按名称排序、修改歌曲信息、删除歌曲（含删除不存在歌曲）
- 播放队列的入队、出队、显示、打乱、清空
- 空队列播放与空歌曲列表随机播放的提示
- 播放历史栈的顺序（最近播放的在最前面）与歌曲数量
- 无效菜单输入的处理和正常退出
- 链表节点创建、删除头/中/尾节点、空链表操作
- 队列 FIFO 行为、清空后复用、打乱后元素不丢失
- 栈 LIFO 行为、清空后复用

## 说明

- 数据全部保存在内存中，退出程序后清空，这是本作业题目要求的数据结构练习范围。
- 文档中标记为可选的“修改歌曲信息”和“按名称排序”均已实现。
- 文档的附录中提到 `getRandomSong`，本程序已实现该函数，并在主菜单 `5. 随机播放` 中使用。
- 队列打乱直接交换已有节点中的 `Song` 数据，不需要释放并重新申请节点；即使内存分配失败也不会丢失原来的播放队列。

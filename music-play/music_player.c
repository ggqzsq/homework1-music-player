/*
 * 作业1：线性表 —— 模仿QQ音乐播放器
 *
 * 功能：
 *   1. 用单链表管理歌曲列表（增、删、查、改、显示、排序）
 *   2. 用链式队列管理播放队列（入队、出队、显示、清空、随机打乱）
 *   3. 用链式栈管理播放历史（入栈、出栈、显示、清空）
 *   4. 菜单驱动的控制台交互界面
 *
 * 编译（Windows + MinGW GCC，与作业文档一致）：
 *   gcc music_player.c -o music_player.exe -fexec-charset=GBK
 *
 * 编译（跨平台 / UTF-8 终端）：
 *   gcc -std=c11 -Wall -Wextra -Wpedantic -O2 music_player.c -o music_player
 */

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==================== 宏定义 ==================== */

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

/* ==================== 数据结构定义 ==================== */

/* 歌曲信息结构体 */
typedef struct {
    char name[MAX_NAME_LEN];       /* 歌曲名称 */
    char artist[MAX_ARTIST_LEN];   /* 歌手 */
    char album[MAX_ALBUM_LEN];     /* 专辑 */
} Song;

/* 链表节点（用于存储歌曲列表） */
typedef struct ListNode {
    Song song;              /* 存储歌曲信息 */
    struct ListNode *next;  /* 指向下一个节点的指针 */
} ListNode;

/* 队列节点（用于播放队列） */
typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

/* 队列结构 */
typedef struct Queue {
    QueueNode *front;  /* 队头指针 */
    QueueNode *rear;   /* 队尾指针 */
    int size;          /* 队列大小 */
} Queue;

/* 栈节点（用于播放历史） */
typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

/* 栈结构 */
typedef struct Stack {
    StackNode *top;  /* 栈顶指针 */
    int size;        /* 栈大小 */
} Stack;

/* ==================== 输入辅助函数 ==================== */

/* 去掉字符串末尾的换行符和回车符 */
static void stripNewline(char *text) {
    size_t len = strlen(text);

    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[--len] = '\0';
    }
}

/*
 * 安全地读取一整行输入。
 * 返回值：1 读取成功；0 输入结束（EOF）或读取失败。
 */
static int readLine(char *buffer, size_t size) {
    if (buffer == NULL || size == 0) {
        return 0;
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    /* 如果这一行超过缓冲区，丢弃剩余字符，避免影响下一次输入。 */
    if (strchr(buffer, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 丢弃 */
        }
    }

    stripNewline(buffer);
    return 1;
}

/* 显示提示并读取一行输入。 */
static int promptLine(const char *prompt, char *buffer, size_t size) {
    fputs(prompt, stdout);
    fflush(stdout);
    return readLine(buffer, size);
}

/*
 * 读取一个整数。
 * 返回值：1 读取成功；0 输入结束（EOF）；-1 输入不是合法整数。
 */
static int readInt(int *value) {
    char buffer[64];
    char *end = NULL;
    long number;

    if (!readLine(buffer, sizeof(buffer))) {
        return 0;
    }

    errno = 0;
    number = strtol(buffer, &end, 10);
    if (end == buffer) {
        return -1;
    }

    while (*end == ' ' || *end == '\t') {
        end++;
    }
    if (*end != '\0' || errno == ERANGE || number < INT_MIN || number > INT_MAX) {
        return -1;
    }

    *value = (int)number;
    return 1;
}

/* 复制字符串，并保证目标字符串以 '\0' 结尾。 */
static void copyText(char *destination, size_t destinationSize, const char *source) {
    if (destination == NULL || destinationSize == 0) {
        return;
    }

    if (source == NULL) {
        destination[0] = '\0';
        return;
    }

    strncpy(destination, source, destinationSize - 1);
    destination[destinationSize - 1] = '\0';
}

/* 打印一首歌曲的详细信息。 */
static void printSongDetail(const Song *song) {
    printf("  名称：%s\n", song->name);
    printf("  歌手：%s\n", song->artist);
    printf("  专辑：%s\n", song->album);
}

/* ==================== 链表操作（歌曲列表管理） ==================== */

/* 创建链表节点 */
ListNode *createListNode(Song song) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));

    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->song = song;
    node->next = NULL;
    return node;
}

/* 在链表末尾添加歌曲 */
void addSongToList(ListNode **head, Song song) {
    ListNode *newNode;

    if (head == NULL) {
        return;
    }

    if (song.name[0] == '\0') {
        printf("歌曲名称不能为空，添加失败！\n");
        return;
    }

    newNode = createListNode(song);
    if (newNode == NULL) {
        return;
    }

    if (*head == NULL) {
        /* 如果链表为空，新节点成为头节点 */
        *head = newNode;
    } else {
        /* 如果链表不为空，找到最后一个节点 */
        ListNode *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        /* 将新节点连接到链表末尾 */
        current->next = newNode;
    }

    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

/* 根据名称查找歌曲 */
ListNode *findSongInList(ListNode *head, const char *name) {
    ListNode *current = head;

    if (name == NULL) {
        return NULL;
    }

    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

/* 根据名称删除歌曲。返回 1 表示删除成功，返回 0 表示删除失败。 */
int deleteSongFromList(ListNode **head, const char *name) {
    ListNode *current;
    ListNode *previous = NULL;

    if (head == NULL || *head == NULL) {
        printf("歌曲列表为空！\n");
        return 0;
    }

    if (name == NULL) {
        return 0;
    }

    current = *head;

    /* 查找要删除的节点，同时记录它的前驱节点。 */
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    if (previous == NULL) {
        /* 删除头节点 */
        *head = current->next;
    } else {
        /* 删除中间节点或尾节点 */
        previous->next = current->next;
    }

    printf("歌曲 \"%s\" 删除成功！\n", current->song.name);
    free(current);
    return 1;
}

/* 修改歌曲信息 */
int modifySongInList(ListNode *head, const char *name) {
    ListNode *node = findSongInList(head, name);
    char input[MAX_NAME_LEN];

    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printSongDetail(&node->song);
    printf("\n请输入新的信息（直接回车保持原值）：\n");

    if (!promptLine("新名称：", input, sizeof(input))) {
        return 0;
    }
    if (input[0] != '\0') {
        copyText(node->song.name, sizeof(node->song.name), input);
    }

    if (!promptLine("新歌手：", input, sizeof(input))) {
        return 0;
    }
    if (input[0] != '\0') {
        copyText(node->song.artist, sizeof(node->song.artist), input);
    }

    if (!promptLine("新专辑：", input, sizeof(input))) {
        return 0;
    }
    if (input[0] != '\0') {
        copyText(node->song.album, sizeof(node->song.album), input);
    }

    printf("歌曲信息修改成功！\n");
    return 1;
}

/* 显示所有歌曲 */
void displayAllSongs(ListNode *head) {
    int index = 1;
    ListNode *current = head;

    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("================================\n\n");
}

/* 按名称排序（冒泡排序，交换节点中的数据） */
void sortSongsByName(ListNode **head) {
    ListNode *ptr1;
    ListNode *lptr = NULL;
    int swapped;

    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        printf("歌曲列表为空或只有一首歌曲，无需排序！\n");
        return;
    }

    do {
        swapped = 0;
        ptr1 = *head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

/* 获取链表长度 */
int getListLength(ListNode *head) {
    int count = 0;
    ListNode *current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

/* 从歌曲列表中随机选择一首歌曲。返回 1 表示成功，返回 0 表示链表为空。 */
int getRandomSong(ListNode *head, Song *song) {
    int length = getListLength(head);
    int target;
    int i;
    ListNode *current = head;

    if (song == NULL || length == 0) {
        return 0;
    }

    target = rand() % length;
    for (i = 0; i < target && current != NULL; i++) {
        current = current->next;
    }

    if (current == NULL) {
        return 0;
    }

    *song = current->song;
    return 1;
}

/* 释放整个歌曲链表 */
void freeSongList(ListNode **head) {
    if (head == NULL) {
        return;
    }

    while (*head != NULL) {
        ListNode *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

/* ==================== 队列操作（播放队列管理） ==================== */

/* 初始化队列 */
void initQueue(Queue *queue) {
    if (queue == NULL) {
        return;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 入队（添加歌曲到播放队列） */
void enqueue(Queue *queue, Song song) {
    QueueNode *newNode;

    if (queue == NULL) {
        return;
    }

    newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        /* 队列为空，新节点既是队头也是队尾 */
        queue->front = queue->rear = newNode;
    } else {
        /* 队列不为空，将新节点连接到队尾 */
        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

/* 出队（播放下一首）。返回 1 表示出队成功，返回 0 表示队列为空。 */
int dequeue(Queue *queue, Song *song) {
    QueueNode *temp;

    if (queue == NULL || song == NULL) {
        return 0;
    }

    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    temp = queue->front;
    *song = temp->song;
    queue->front = queue->front->next;

    /* 如果队列变空，rear 也要设为 NULL */
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

/* 显示播放队列 */
void displayQueue(Queue *queue) {
    int index = 1;
    QueueNode *current;

    if (queue == NULL || queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

/* 清空队列并释放所有节点 */
void clearQueue(Queue *queue) {
    if (queue == NULL) {
        return;
    }

    while (queue->front != NULL) {
        QueueNode *temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }

    queue->rear = NULL;
    queue->size = 0;
}

/* 随机打乱播放队列（Fisher-Yates 洗牌算法） */
void shuffleQueue(Queue *queue) {
    int size;
    int i;
    Song *songs;
    QueueNode *current;

    if (queue == NULL) {
        return;
    }

    if (queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song *)malloc((size_t)size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    /* 将队列中的歌曲复制到数组 */
    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    /* Fisher-Yates 洗牌：从后往前，每个位置与前面的随机位置交换 */
    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    /* 把打乱后的歌曲写回原来的队列节点，不需要重新分配节点。 */
    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        current->song = songs[i];
        current = current->next;
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

/* ==================== 栈操作（播放历史管理） ==================== */

/* 初始化栈 */
void initStack(Stack *stack) {
    if (stack == NULL) {
        return;
    }

    stack->top = NULL;
    stack->size = 0;
}

/* 入栈（记录播放历史） */
void push(Stack *stack, Song song) {
    StackNode *newNode;

    if (stack == NULL) {
        return;
    }

    newNode = (StackNode *)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top;  /* 新节点指向原来的栈顶 */
    stack->top = newNode;        /* 新节点成为新的栈顶 */
    stack->size++;
}

/* 出栈（取出最近播放的一首歌曲）。返回 1 表示成功，返回 0 表示栈为空。 */
int pop(Stack *stack, Song *song) {
    StackNode *temp;

    if (stack == NULL || song == NULL) {
        return 0;
    }

    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

/* 显示播放历史（只遍历，不删除元素） */
void displayStack(Stack *stack) {
    int index = 1;
    StackNode *current;

    if (stack == NULL || stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

/* 清空栈并释放所有节点 */
void clearStack(Stack *stack) {
    if (stack == NULL) {
        return;
    }

    while (stack->top != NULL) {
        StackNode *temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }

    stack->size = 0;
}

/* ==================== 辅助功能 ==================== */

/* 输入歌曲信息 */
Song inputSong(void) {
    Song song;

    memset(&song, 0, sizeof(song));

    printf("请输入歌曲名称：");
    if (!readLine(song.name, sizeof(song.name))) {
        return song;
    }

    printf("请输入歌手：");
    if (!readLine(song.artist, sizeof(song.artist))) {
        return song;
    }

    printf("请输入专辑：");
    if (!readLine(song.album, sizeof(song.album))) {
        return song;
    }

    return song;
}

/* ==================== 菜单函数 ==================== */

/* 主菜单 */
void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/* 歌曲管理子菜单 */
void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/* 播放队列管理子菜单 */
void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/* ==================== 菜单处理函数 ==================== */

/*
 * 处理歌曲管理子菜单。
 * 返回值：1 返回主菜单；0 输入结束（需要退出程序）。
 */
static int handleSongMenu(ListNode **songList) {
    int subChoice;

    while (1) {
        int status;

        showSongMenu();
        status = readInt(&subChoice);
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (subChoice) {
        case 1: { /* 添加歌曲 */
            Song song = inputSong();
            addSongToList(songList, song);
            break;
        }
        case 2: { /* 删除歌曲 */
            char name[MAX_NAME_LEN];
            printf("请输入要删除的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }
            deleteSongFromList(songList, name);
            break;
        }
        case 3: { /* 修改歌曲 */
            char name[MAX_NAME_LEN];
            printf("请输入要修改的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }
            modifySongInList(*songList, name);
            break;
        }
        case 4: { /* 查询歌曲 */
            char name[MAX_NAME_LEN];
            ListNode *found;

            printf("请输入要查询的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }

            found = findSongInList(*songList, name);
            if (found != NULL) {
                printf("\n找到歌曲：\n");
                printSongDetail(&found->song);
            } else {
                printf("未找到歌曲 \"%s\"！\n", name);
            }
            break;
        }
        case 5: /* 显示所有歌曲 */
            displayAllSongs(*songList);
            break;
        case 6: /* 按名称排序 */
            sortSongsByName(songList);
            break;
        case 0: /* 返回主菜单 */
            return 1;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

/*
 * 处理播放队列管理子菜单。
 * 返回值：1 返回主菜单；0 输入结束（需要退出程序）。
 */
static int handleQueueMenu(Queue *playQueue, ListNode *songList) {
    int subChoice;

    while (1) {
        int status;

        showQueueMenu();
        status = readInt(&subChoice);
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (subChoice) {
        case 1: { /* 添加歌曲到播放队列 */
            char name[MAX_NAME_LEN];
            ListNode *found;

            printf("请输入要添加到播放队列的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }

            found = findSongInList(songList, name);
            if (found != NULL) {
                enqueue(playQueue, found->song);
            } else {
                printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
            }
            break;
        }
        case 2: /* 显示播放队列 */
            displayQueue(playQueue);
            break;
        case 3: /* 清空播放队列 */
            clearQueue(playQueue);
            printf("播放队列已清空！\n");
            break;
        case 4: /* 随机打乱播放队列 */
            shuffleQueue(playQueue);
            break;
        case 0: /* 返回主菜单 */
            return 1;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

/* ==================== 主程序 ==================== */

int main(void) {
    ListNode *songList = NULL; /* 歌曲列表（链表） */
    Queue playQueue;           /* 播放队列 */
    Stack playHistory;         /* 播放历史 */
    int running = 1;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL)); /* 初始化随机数种子 */

    printf("欢迎使用音乐播放器！\n");

    while (running) {
        int choice;
        int status;

        showMainMenu();
        status = readInt(&choice);
        if (status == 0) {
            break;
        }
        if (status < 0) {
            printf("无效的选择，请重新输入！\n");
            continue;
        }

        switch (choice) {
        case 1: /* 歌曲管理 */
            if (!handleSongMenu(&songList)) {
                running = 0;
            }
            break;

        case 2: /* 播放队列管理 */
            if (!handleQueueMenu(&playQueue, songList)) {
                running = 0;
            }
            break;

        case 3: /* 播放历史查看 */
            displayStack(&playHistory);
            break;

        case 4: { /* 播放歌曲（从队列中播放） */
            Song playedSong;

            if (dequeue(&playQueue, &playedSong)) {
                printf("\n正在播放：\n");
                printSongDetail(&playedSong);
                printf("播放完成！\n");
                push(&playHistory, playedSong);
            }
            break;
        }

        case 5: { /* 随机播放（从歌曲列表中随机选择） */
            Song randomSong;

            if (getRandomSong(songList, &randomSong)) {
                printf("\n正在随机播放：\n");
                printSongDetail(&randomSong);
                printf("播放完成！\n");
                push(&playHistory, randomSong);
            } else {
                printf("歌曲列表为空，无法随机播放！\n");
            }
            break;
        }

        case 0: /* 退出程序 */
            printf("感谢使用，再见！\n");
            running = 0;
            break;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }

    /* 统一释放所有动态分配的内存。 */
    freeSongList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);

    return 0;
}

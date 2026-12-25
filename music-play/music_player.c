#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct Stack {
    StackNode *top;
    int size;
} Stack;

static void stripNewline(char *text) {
    size_t len = strlen(text);

    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[--len] = '\0';
    }
}

static int readLine(char *buffer, size_t size) {
    if (buffer == NULL || size == 0) {
        return 0;
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    if (strchr(buffer, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {

        }
    }

    stripNewline(buffer);
    return 1;
}

static int promptLine(const char *prompt, char *buffer, size_t size) {
    fputs(prompt, stdout);
    fflush(stdout);
    return readLine(buffer, size);
}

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

static void printSongDetail(const Song *song) {
    printf("  名称：%s\n", song->name);
    printf("  歌手：%s\n", song->artist);
    printf("  专辑：%s\n", song->album);
}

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

        *head = newNode;
    } else {

        ListNode *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }

        current->next = newNode;
    }

    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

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

    while (current != NULL && strcmp(current->song.name, name) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    if (previous == NULL) {

        *head = current->next;
    } else {

        previous->next = current->next;
    }

    printf("歌曲 \"%s\" 删除成功！\n", current->song.name);
    free(current);
    return 1;
}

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

int getListLength(ListNode *head) {
    int count = 0;
    ListNode *current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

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

void initQueue(Queue *queue) {
    if (queue == NULL) {
        return;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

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

        queue->front = queue->rear = newNode;
    } else {

        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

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

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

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

    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        current->song = songs[i];
        current = current->next;
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

void initStack(Stack *stack) {
    if (stack == NULL) {
        return;
    }

    stack->top = NULL;
    stack->size = 0;
}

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
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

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
        case 1: {
            Song song = inputSong();
            addSongToList(songList, song);
            break;
        }
        case 2: {
            char name[MAX_NAME_LEN];
            printf("请输入要删除的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }
            deleteSongFromList(songList, name);
            break;
        }
        case 3: {
            char name[MAX_NAME_LEN];
            printf("请输入要修改的歌曲名称：");
            if (!readLine(name, sizeof(name))) {
                return 0;
            }
            modifySongInList(*songList, name);
            break;
        }
        case 4: {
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
        case 5:
            displayAllSongs(*songList);
            break;
        case 6:
            sortSongsByName(songList);
            break;
        case 0:
            return 1;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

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
        case 1: {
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
        case 2:
            displayQueue(playQueue);
            break;
        case 3:
            clearQueue(playQueue);
            printf("播放队列已清空！\n");
            break;
        case 4:
            shuffleQueue(playQueue);
            break;
        case 0:
            return 1;
        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

int main(void) {
    ListNode *songList = NULL;
    Queue playQueue;
    Stack playHistory;
    int running = 1;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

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
        case 1:
            if (!handleSongMenu(&songList)) {
                running = 0;
            }
            break;

        case 2:
            if (!handleQueueMenu(&playQueue, songList)) {
                running = 0;
            }
            break;

        case 3:
            displayStack(&playHistory);
            break;

        case 4: {
            Song playedSong;

            if (dequeue(&playQueue, &playedSong)) {
                printf("\n正在播放：\n");
                printSongDetail(&playedSong);
                printf("播放完成！\n");
                push(&playHistory, playedSong);
            }
            break;
        }

        case 5: {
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

        case 0:
            printf("感谢使用，再见！\n");
            running = 0;
            break;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }

    freeSongList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);

    return 0;
}

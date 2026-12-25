/*
 * 单元测试：把 music_player.c 中的 main 改名后直接包含进来，
 * 以便对链表、队列和栈的边界行为做单元测试。
 *
 * 编译并运行：
 *   gcc -std=c11 -Wall -Wextra -Wpedantic -O2 tests/unit_tests.c -o unit_tests
 *   ./unit_tests
 */

#define main music_player_program_main
#include "../music-play/music_player.c"
#undef main

#include <assert.h>

static Song makeSong(const char *name) {
    Song song;
    memset(&song, 0, sizeof(song));
    copyText(song.name, sizeof(song.name), name);
    copyText(song.artist, sizeof(song.artist), "Test Artist");
    copyText(song.album, sizeof(song.album), "Test Album");
    return song;
}

static int queueContains(Queue *queue, const char *name) {
    QueueNode *current = queue->front;
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

static void testSongList(void) {
    ListNode *head = NULL;
    ListNode *found;
    Song randomSong;
    int seenA = 0;
    int seenB = 0;
    int seenC = 0;
    int i;

    addSongToList(&head, makeSong("Charlie"));
    addSongToList(&head, makeSong("Alpha"));
    addSongToList(&head, makeSong("Bravo"));

    assert(getListLength(head) == 3);
    assert(strcmp(head->song.name, "Charlie") == 0);
    found = findSongInList(head, "Alpha");
    assert(found != NULL && strcmp(found->song.name, "Alpha") == 0);
    assert(findSongInList(head, "missing") == NULL);
    assert(findSongInList(head, NULL) == NULL);

    sortSongsByName(&head);
    assert(strcmp(head->song.name, "Alpha") == 0);
    assert(strcmp(head->next->song.name, "Bravo") == 0);
    assert(strcmp(head->next->next->song.name, "Charlie") == 0);

    /* 删除中间节点 */
    assert(deleteSongFromList(&head, "Bravo") == 1);
    assert(getListLength(head) == 2);
    assert(findSongInList(head, "Bravo") == NULL);

    /* 删除头节点 */
    assert(deleteSongFromList(&head, "Alpha") == 1);
    assert(head != NULL && strcmp(head->song.name, "Charlie") == 0);

    /* 删除尾节点（同时也是头节点） */
    assert(deleteSongFromList(&head, "Charlie") == 1);
    assert(head == NULL);

    /* 空链表与无效删除 */
    assert(deleteSongFromList(&head, "Charlie") == 0);
    assert(findSongInList(NULL, "Charlie") == NULL);
    assert(getListLength(NULL) == 0);
    assert(getRandomSong(NULL, &randomSong) == 0);

    addSongToList(&head, makeSong("A"));
    addSongToList(&head, makeSong("B"));
    addSongToList(&head, makeSong("C"));

    /* getRandomSong 在固定种子下反复调用，只会返回链表里的歌曲。 */
    srand(12345);
    for (i = 0; i < 300; i++) {
        assert(getRandomSong(head, &randomSong) == 1);
        if (strcmp(randomSong.name, "A") == 0) seenA = 1;
        if (strcmp(randomSong.name, "B") == 0) seenB = 1;
        if (strcmp(randomSong.name, "C") == 0) seenC = 1;
    }
    assert(seenA && seenB && seenC);

    freeSongList(&head);
    assert(head == NULL);
}

static void testQueue(void) {
    Queue queue;
    Song song;
    int i;

    initQueue(&queue);
    assert(queue.front == NULL && queue.rear == NULL && queue.size == 0);
    assert(dequeue(&queue, &song) == 0);

    enqueue(&queue, makeSong("A"));
    enqueue(&queue, makeSong("B"));
    enqueue(&queue, makeSong("C"));
    enqueue(&queue, makeSong("D"));
    assert(queue.size == 4);
    assert(strcmp(queue.front->song.name, "A") == 0);
    assert(strcmp(queue.rear->song.name, "D") == 0);

    /* FIFO：先入先出 */
    assert(dequeue(&queue, &song) == 1 && strcmp(song.name, "A") == 0);
    assert(queue.size == 3);
    assert(dequeue(&queue, &song) == 1 && strcmp(song.name, "B") == 0);
    assert(queue.size == 2);
    assert(queueContains(&queue, "C") && queueContains(&queue, "D"));

    /* 剩余元素经过打乱后仍必须恰好是原来的两首歌 */
    srand(12345);
    for (i = 0; i < 20; i++) {
        shuffleQueue(&queue);
        assert(queue.size == 2);
        assert(queueContains(&queue, "C") && queueContains(&queue, "D"));
        assert(!queueContains(&queue, "A") && !queueContains(&queue, "B"));
    }

    clearQueue(&queue);
    assert(queue.front == NULL && queue.rear == NULL && queue.size == 0);
    assert(dequeue(&queue, &song) == 0);

    /* 清空后仍可继续使用队列 */
    enqueue(&queue, makeSong("E"));
    assert(queue.size == 1);
    enqueue(&queue, makeSong("F"));
    assert(dequeue(&queue, &song) == 1 && strcmp(song.name, "E") == 0);
    assert(dequeue(&queue, &song) == 1 && strcmp(song.name, "F") == 0);
    assert(queue.size == 0);
    assert(queue.front == NULL && queue.rear == NULL);
    assert(dequeue(&queue, &song) == 0);
    clearQueue(&queue);
}

static void testStack(void) {
    Stack stack;
    Song song;

    initStack(&stack);
    assert(stack.top == NULL && stack.size == 0);
    assert(pop(&stack, &song) == 0);

    push(&stack, makeSong("A"));
    push(&stack, makeSong("B"));
    push(&stack, makeSong("C"));
    assert(stack.size == 3);

    /* LIFO：后入先出 */
    assert(pop(&stack, &song) == 1 && strcmp(song.name, "C") == 0);
    assert(pop(&stack, &song) == 1 && strcmp(song.name, "B") == 0);
    assert(pop(&stack, &song) == 1 && strcmp(song.name, "A") == 0);
    assert(stack.size == 0 && stack.top == NULL);
    assert(pop(&stack, &song) == 0);

    push(&stack, makeSong("D"));
    push(&stack, makeSong("E"));
    clearStack(&stack);
    assert(stack.size == 0 && stack.top == NULL);
    assert(pop(&stack, &song) == 0);
}

int main(void) {
    testSongList();
    testQueue();
    testStack();
    printf("All unit tests passed.\n");
    return 0;
}

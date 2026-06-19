#include <stdio.h>
#include <stdlib.h>

// 插入排序：用于小区间优化
static void insert_sort(int arr[], int low, int high) {
    for (int i = low + 1; i <= high; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// 交换函数
static void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Hoare 分区：左右双指针，效率更高
static int partition(int arr[], int low, int high) {
    // 基准选中间，避免有序/逆序最坏情况
    int mid = low + (high - low) / 2;
    int pivot = arr[mid];
    swap(&arr[low], &arr[mid]);

    int i = low - 1;
    int j = high + 1;

    while (1) {
        do ++i; while (arr[i] < pivot);
        do --j; while (arr[j] > pivot);

        if (i >= j) return j;
        swap(&arr[i], &arr[j]);
    }
}

// 非递归快速排序（栈模拟）
void quick_sort_nonrecur(int arr[], int n) {
    if (arr == NULL || n <= 1)
        return;

    // 动态栈，足够容纳 log2(n) 层区间
    int *stack = (int *)malloc(sizeof(int) * n);
    if (stack == NULL)
        return;

    int top = 0;
    stack[top++] = 0;        // low
    stack[top++] = n - 1;    // high

    // 小区间阈值，经验值 8~32 都很好
    const int THRESHOLD = 16;

    while (top > 0) {
        // 出栈：先 high 后 low
        int high = stack[--top];
        int low = stack[--top];

        // 小区间用插入排序，比递归/分区更快
        if (high - low + 1 <= THRESHOLD) {
            insert_sort(arr, low, high);
            continue;
        }

        int p = partition(arr, low, high);

        // 入栈：先右后左（保证左先处理）
        stack[top++] = p + 1;
        stack[top++] = high;

        stack[top++] = low;
        stack[top++] = p;
    }

    free(stack);
}

// 测试
int main(void) {
    int arr[] = {};
    int n = sizeof(arr) / sizeof(arr[0]);

    quick_sort_nonrecur(arr, n);

    for (int i = 0; i < n; ++i)
        printf("%d ", arr[i]);
    puts("");

    return 0;
}
/**
 * Demo B3: Sparse Table for Range Minimum Query (RMQ)
 *
 * Builds a sparse table for O(1) range minimum queries after O(n log n)
 * preprocessing. While the sparse table itself doesn't use a Queue, we
 * demonstrate a practical application: processing a stream of RMQ
 * queries using a Queue to store and batch-process query results.
 *
 * Sparse Table idea:
 *   st[i][j] = minimum of range [i, i + 2^j - 1] (length 2^j)
 *   st[i][0] = arr[i]
 *   st[i][j] = min(st[i][j-1], st[i + 2^(j-1)][j-1])
 *
 * RMQ(l, r): let k = floor(log2(r-l+1))
 *   answer = min(st[l][k], st[r - 2^k + 1][k])
 */

#include "../Queue.h"
#include <math.h>

#define MAXN 100
#define LOG  7   /* floor(log2(MAXN)) + 1 */

static int st[MAXN][LOG];
static int arr[MAXN];
static int n;

/* Build sparse table */
static void buildST(void) {
    for (int i = 0; i < n; i++) st[i][0] = arr[i];
    for (int j = 1; (1 << j) <= n; j++) {
        for (int i = 0; i + (1 << j) - 1 < n; i++) {
            int a = st[i][j - 1];
            int b = st[i + (1 << (j - 1))][j - 1];
            st[i][j] = a < b ? a : b;
        }
    }
}

/* O(1) RMQ */
static int query(int l, int r) {
    int k = (int)log2(r - l + 1);
    int a = st[l][k];
    int b = st[r - (1 << k) + 1][k];
    return a < b ? a : b;
}

int main(void) {
    printf("=== Demo B3: Sparse Table RMQ with Queue ===\n\n");

    /* Example array */
    n = 8;
    int data[] = {5, 2, 9, 1, 7, 3, 8, 6};
    for (int i = 0; i < n; i++) arr[i] = data[i];

    printf("Array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    buildST();

    /* Enqueue RMQ queries */
    typedef struct { int l, r; } Query;
    Query queries[] = {{0, 3}, {2, 5}, {4, 7}, {1, 6}, {0, 7}};
    int qCount = 5;

    Queue *q = queue_create();
    for (int i = 0; i < qCount; i++) {
        Query *qr = (Query*)malloc(sizeof(Query));
        qr->l = queries[i].l; qr->r = queries[i].r;
        queue_push(q, qr);
    }

    /* Process all queries */
    printf("Batch RMQ results:\n");
    while (!queue_empty(q)) {
        Query *qr = (Query*)queue_front(q); queue_pop(q);
        int ans = query(qr->l, qr->r);
        printf("  RMQ(%d, %d) = %d\n", qr->l, qr->r, ans);
        free(qr);
    }

    queue_destroy(q);
    return 0;
}

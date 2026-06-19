#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

typedef int Type;

typedef struct {
    Type heap[MAXN];
    int size;
    int is_min_heap;
} Heap;

inline int cmp(Heap *hp, int a, int b) 
{
    if (hp->is_min_heap)
        return hp->heap[a] < hp->heap[b];  // Min-heap: swap if child < father
    else
        return hp->heap[a] > hp->heap[b];  // Max-heap: swap if child > father
}

inline int heap_empty(Heap *hp) {return hp->size == 0;}

inline void swap(Type *a, Type *b)
{
    Type t = *a;
    *a = *b;
    *b = t;
}

inline void heap_init(Heap *hp, int is_min) 
{
    hp->size = 0;
    hp->is_min_heap = is_min;
}

void up(Heap *hp, int i) //move from down to up
{
    while (i > 1) 
    {
        int fa = i / 2;
        if (cmp(hp, i, fa)) 
        {
            swap(&hp->heap[i], &hp->heap[fa]);
            i = fa;
        } else break;
    }
}

void down(Heap *hp, int i) //move from up to down
{
    int sz = hp->size;
    while (1) 
    {
        int l = i * 2;
        int r = i * 2 + 1;
        int best = i;

        if (l <= sz && cmp(hp, l, best)) best = l;
        if (r <= sz && cmp(hp, r, best)) best = r;

        if (best == i) break;

        swap(&hp->heap[i], &hp->heap[best]);

        i = best;
    }
}

void heap_push(Heap *hp, Type val) {
    if (hp->size >= MAXN - 1) {
        printf("Heap is full.\n");
        return;
    }
    hp->heap[++hp->size] = val;
    up(hp, hp->size);
}

Type heap_pop(Heap *hp) {
    if (heap_empty(hp)) {
        printf("Heap is empty.\n");
        return -1;
    }
    Type top = hp->heap[1];
    hp->heap[1] = hp->heap[hp->size--];
    down(hp, 1);
    return top;
}

Type heap_top(Heap *hp) {
    if (heap_empty(hp)) return -1;
    return hp->heap[1];
}


int main()
{
    int n, weight;
    char c;
    Heap heap;
    heap_init(&heap, 1);//i means heap is min-heap
    scanf("%d", &n);
    for(int i=0;i<n;i++)
    {
        scanf("%d", &weight);
        heap_push(&heap, weight);
    }
    int a, b, ans=0;
    for(int i=0;i<n-1;i++)
    {
        a = heap_pop(&heap);
        b = heap_pop(&heap);
        ans += a+b;
        heap_push(&heap, a+b);
    }
    printf("%d", ans);
    return 0;
}
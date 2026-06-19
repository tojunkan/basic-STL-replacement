#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

typedef struct{
    int sum;
    int i;
    int j;
    int direction;//0 if it's from up, 1 if it's from left
}Type;

typedef struct {
    Type heap[MAXN];
    int size;
    int is_min_heap;
} Heap;

inline int cmp(Heap *hp, int a, int b) 
{
    if (hp->is_min_heap)
        return hp->heap[a].sum < hp->heap[b].sum;  // Min-heap: swap if child < father
    else
        return hp->heap[a].sum > hp->heap[b].sum;  // Max-heap: swap if child > father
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
        Type a = {-1, -1, -1, 1};
        return a;
    }
    Type top = hp->heap[1];
    hp->heap[1] = hp->heap[hp->size--];
    down(hp, 1);
    return top;
}

Type heap_top(Heap *hp) {
    if (heap_empty(hp)) return (Type){-1, -1, -1, 1};
    return hp->heap[1];
}

int cmp_int(const void *a, const void *b) 
{
    return *(int*)a - *(int*)b;
}

int A[MAXN], B[MAXN];
int ans[MAXN];

/*
================================================================================
VISUALIZATION OF THE ALGORITHM
================================================================================

Example:
A = [1, 3, 5]   sorted
B = [2, 4, 6]   sorted

Sum Matrix S[i][j] = A[i] + B[j]:

          j=0      j=1      j=2
        +--------+--------+--------+
   i=0  |  1+2=3 |  1+4=5 |  1+6=7 |
        +--------+--------+--------+
   i=1  |  3+2=5 |  3+4=7 |  3+6=9 |
        +--------+--------+--------+
   i=2  |  5+2=7 |  5+4=9 | 5+6=11 |
        +--------+--------+--------+

We want the FIRST 3 smallest sums.
We use a MIN-HEAP that stores (sum, i, j).
We use a vis[i][j] mark to avoid duplicate insertion.

--------------------------------------------------------------------------------
STEP 1: INIT
vis is all 0.
Push (3, 0, 0) into heap. Mark vis[0][0] = 1.

HEAP STRUCTURE (min-heap, top is smallest):
[ (3,0,0) ]

--------------------------------------------------------------------------------
STEP 2: FIRST POP
Pop TOP: (3, 0, 0) → this is the 1st smallest sum = 3.

Now push its RIGHT (0,1) and LOWER (1,0):
- Push (5, 0, 1), vis[0][1] = 1
- Push (5, 1, 0), vis[1][0] = 1

HEAP BECOMES (two elements, min is still top):
        (5,0,1)
       /
(5,1,0)
Or in array form (min-heap):
[ (5,0,1), (5,1,0) ]

Highlight in matrix:
Popped: (0,0) = 3
To push: RIGHT (0,1)=5, DOWN (1,0)=5

          j=0       j=1      j=2
        +---------+--------+--------+
   i=0  |   <3>   |   →5   |        |
        +---------+--------+--------+
   i=1  |   ↓5    |        |        |
        +---------+--------+--------+
   i=2  |         |        |        |
        +---------+--------+--------+

--------------------------------------------------------------------------------
STEP 3: SECOND POP
Pop TOP: either (5,0,1) or (5,1,0) (sum equal, order doesn't matter).
Suppose we pop (5, 0, 1) → 2nd smallest sum = 5.

Push its RIGHT (0,2) and LOWER (1,1):
- Push (7, 0, 2), vis[0][2] = 1
- Push (7, 1, 1), vis[1][1] = 1

HEAP BEFORE POP:  [ (5,0,1), (5,1,0) ]
HEAP AFTER POP:   [ (5,1,0) ]
AFTER PUSH TWO NEW NODES:
        (5,1,0)
       /        \
(7,0,2)      (7,1,1)

Highlight in matrix:
Popped: (0,1) = 5
To push: RIGHT (0,2)=7, DOWN (1,1)=7

          j=0       j=1       j=2
        +---------+---------+--------+
   i=0  |    3    |   <5>   |   →7   |
        +---------+---------+--------+
   i=1  |    5    |   ↓7    |        |
        +---------+---------+--------+
   i=2  |         |         |        |
        +---------+---------+--------+

--------------------------------------------------------------------------------
STEP 4: THIRD POP
Pop TOP: (5, 1, 0) → 3rd smallest sum = 5.

Push its RIGHT (1,1) (already vis) and LOWER (2,0):
- Only push (7, 2, 0), vis[2][0] = 1

HEAP BECOMES:
        (7,0,2)
       /       \
(7,1,1)         (7,2,0)

Highlight in matrix:
Popped: (1,0) = 5
To push: RIGHT (1,1) already exists, DOWN (2,0)=7

          j=0       j=1       j=2
        +---------+---------+--------+
   i=0  |    3    |    5    |    7   |
        +---------+---------+--------+
   i=1  |   ❮5❯   |    7    |        |
        +---------+---------+--------+
   i=2  |   ↓7    |         |        |
        +---------+---------+--------+

--------------------------------------------------------------------------------
RESULT:
First 3 smallest sums: 3, 5, 5

KEY OBSERVATION:
- We expand ONLY to the RIGHT and DOWN.
- The heap automatically selects the GLOBAL MINIMUM at each step.
- We never need to compare A[2]+B[1] vs A[0]+B[3] manually — the heap does it.
================================================================================
*/

int main() 
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &A[i]);
    for (int i = 0; i < n; i++) scanf("%d", &B[i]);

    qsort(A, n, sizeof(int), cmp_int);
    qsort(B, n, sizeof(int), cmp_int);

    Heap heap;
    heap_init(&heap, 1);
    Type a = {A[0] + B[0], 0, 0, 1};//from left as default
    Type nxt;
    heap_push(&heap, a);
    for(int k=0;k<n;k++)
    {
        a = heap_pop(&heap);
        printf("%d ", a.sum);
        if(a.direction == 1)
        {
            if(a.i+1 < n)
            {
                nxt.sum = A[a.i+1] + B[a.j];
                nxt.i = a.i+1;
                nxt.j = a.j;
                nxt.direction = 0;
                heap_push(&heap, nxt);
            }
            if(a.j+1 < n)
            {
                nxt.sum = A[a.i] + B[a.j+1];
                nxt.i = a.i;
                nxt.j = a.j+1;
                nxt.direction = 1;
                heap_push(&heap, nxt);
            }
        }
        else 
        {
            if(a.i+1 < n)
            {
                nxt.sum = A[a.i+1] + B[a.j];
                nxt.i = a.i+1;
                nxt.j = a.j;
                nxt.direction = 0;
                heap_push(&heap, nxt);
            }
        }
    }
    return 0;
}
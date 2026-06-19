/**
 * Demo B1: BFS Shortest Path in Grid Maze
 *
 * Uses a Queue to perform Breadth-First Search on a 2D grid.
 * BFS guarantees the SHORTEST path in an unweighted graph because
 * nodes are explored in order of increasing distance from the start.
 *
 * Algorithm:
 *   1. Enqueue the starting cell with distance 0.
 *   2. While queue is not empty:
 *      a) Dequeue cell. If it's the TARGET, return distance.
 *      b) For each of 4 neighbors (up/down/left/right):
 *         If valid, unvisited, and not a wall → mark visited, queue_push.
 *
 * Why Queue (not Stack): Queue gives FIFO = layer-by-layer exploration,
 * which is what guarantees shortest-path-in-unweighted-graph.
 *
 * Maze:
 *   S . # . .     S = start
 *   . # . . .     . = open
 *   . . . # .     # = wall
 *   # . . . T     T = target
 *   . . # . .
 */

#include "../Queue.h"
#include <string.h>

#define N 5
#define M 5

/* Maze layout */
static const char maze[N][M] = {
    {'.', '.', '#', '.', '.'},
    {'.', '#', '.', '.', '.'},
    {'.', '.', '.', '#', '.'},
    {'#', '.', '.', '.', '.'},
    {'.', '.', '#', '.', '.'},
};

static int startR = 0, startC = 0;
static int targetR = 3, targetC = 4;

typedef struct { int r, c, dist; } Cell;

static int visited[N][M] = {0};

int main(void) {
    printf("=== Demo B1: BFS Shortest Path in Maze ===\n\n");

    /* Print maze */
    printf("Maze (%dx%d):\n", N, M);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (i == startR && j == startC)      printf("S ");
            else if (i == targetR && j == targetC) printf("T ");
            else printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    Queue *q = queue_create();
    Cell *start = (Cell*)malloc(sizeof(Cell));
    start->r = startR; start->c = startC; start->dist = 0;
    queue_push(q, start);
    visited[startR][startC] = 1;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    int found = 0;

    while (!queue_empty(q)) {
        Cell *cur = (Cell*)queue_front(q); queue_pop(q);

        if (cur->r == targetR && cur->c == targetC) {
            printf("Shortest path length: %d steps\n", cur->dist);
            found = 1;
            free(cur);
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = cur->r + dr[d];
            int nc = cur->c + dc[d];
            if (nr >= 0 && nr < N && nc >= 0 && nc < M &&
                !visited[nr][nc] && maze[nr][nc] != '#') {
                visited[nr][nc] = 1;
                Cell *next = (Cell*)malloc(sizeof(Cell));
                next->r = nr; next->c = nc; next->dist = cur->dist + 1;
                queue_push(q, next);
            }
        }
        free(cur);
    }

    if (!found) printf("No path found!\n");

    /* Clean up remaining items in queue */
    while (!queue_empty(q)) { Cell *c = (Cell*)queue_front(q); queue_pop(q); free(c); }
    queue_destroy(q);
    return 0;
}

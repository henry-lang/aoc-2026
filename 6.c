#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "util/queue.h"

QUEUE(int_queue, int);

typedef struct Cell {
    int amnt;
    int border[4];
} Cell;

void cell_add(Cell *cell, int id) {
    for(int i = 0; i < 4; i++) {
        if(cell->border[i] == id) {
            return;
        }
    }
    cell->border[cell->amnt] = id;
    cell->amnt++;
}

int bfs_dist(Cell *grid, int origin, int target) {
    int_queue q = {0};
    int dist[2048];
    memset(dist, -1, sizeof(dist));
    dist[origin] = 0;

    int_queue_push(&q, origin);

    int cur = -1;
    int result = -1;

    while(int_queue_pop(&q, &cur)) {
        if(cur == target) {
            result = dist[cur];
            break;
        }

        for(int i = 0; i < grid[cur].amnt; i++) {
            int next = grid[cur].border[i];
            if(dist[next] == -1) {
                dist[next] = dist[cur] + 1;
                int_queue_push(&q, next);
            }
        }
    }

    int_queue_free(&q);
    return result;
}

int main(int argc, char **argv) {
    Cell grid[2048] = {0};
    int maxid = -1;

    while(true) {
        char buf[128] = {0};
        if(scanf("%127s", buf) == -1) break;

        char *tok = strtok(buf, "-");
        int id = atoi(tok);
        maxid = (id > maxid) ? id : maxid;

        int count = 0;
        while ((tok = strtok(NULL, ",")) != NULL) {
            if (count > 3) break;
            int tokdec = atoi(tok);
            cell_add(&grid[id], tokdec);
            cell_add(&grid[tokdec], id);
        }
    }
    
    int_queue q = {0};
    bool visited[2048] = {0};

    for(int i = 1; i < maxid; i++) {
        if(grid[i].amnt == 2 || grid[i].amnt == 3) {
            int_queue_push(&q, i);
        }
    }

    int cur = -1;
    while(int_queue_pop(&q, &cur)) {
        for(int i = 0; i < grid[cur].amnt; i++) {
            int next = grid[cur].border[i];
            if(!visited[next]) {
                int_queue_push(&q, next);
                visited[next] = true;
            }
        }
    }

    int_queue_free(&q);
    printf("Part a: %d\n", cur);

    int xs[3] = {47, 29, 56};
    int ys[3] = {30, 59, 35};
    int ds[3] = {bfs_dist(grid, 1, 2026), bfs_dist(grid, 2, 2026), bfs_dist(grid, 3, 2026)};

    for(int y = 0; y < 1000; y++) {
        for(int x = 0; x < 1000; x++) {
            bool works = true;
            for(int i = 0; i < 3; i++) {
                int md = abs(xs[i] - x) + abs(ys[i] - y);
                if(md != ds[i]) {
                    works = false;
                }
            }
            if(works) {
                printf("WORKS: %d, %d\n", x, y);
            }
        }
    }
}

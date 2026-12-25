#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char **argv) {
    int board[1024][1024] = {{0}};
    int sz = 0;

    int r = 0;
    while(true) {
        char buf[1024] = {0};
        if(scanf("%1023s", buf) == -1) break;
        if(!sz) sz = strlen(buf);

        for(int i = 0; i < sz; i++) {
            board[r][i] = (int)(buf[i] == '#');
        }

        r++;
    }

    int maps = 0;
    for(int y = 0; y < sz; y++) {
        for(int x = 0; x < sz; x++) {
            if(!board[y][x]) continue;

            for(int nx = x + 1; nx < sz; nx++) {
                int dx = nx - x;
                if(!board[y][nx] || !board[y + dx][x] || !board[y + dx][nx]) continue;
                maps++;
            }
        }
    }

    printf("Part a: %d\n", maps);

    int mapsb = 0;

    for(int y = 0; y < sz; y++) {
        for(int x = 0; x < sz; x++) {
            if(!board[y][x]) continue;

            for(int ny = y; ny < sz; ny++) {
                for(int nx = x + 1; nx < sz; nx++) {
                    int dy = ny - y;
                    int dx = nx - x;

                    if(!board[ny][nx] || !board[y + dx][x - dy] || !board[ny + dx][nx - dy]) continue;
                    mapsb++;
                }
            }
        }
    }

    printf("Part b: %d\n", mapsb);
}

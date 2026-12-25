#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 65535

char line[MAX_LENGTH] = {0};
char pat[MAX_LENGTH] = {0};

int main(int argc, char **argv) {
    int total = 0;

    while(true) {
        if(scanf("%s", line) == -1) break;

        int len = strlen(line);

        for(int patlen = 1; patlen <= len; patlen++) {
            memset(pat, 0, patlen + 1);
            int works = 1;

            for(int i = 0; i < len; i++) {
                int pos = i % patlen;
                if(line[i] == '?') continue;
                if(pat[pos] && line[i] != pat[pos]) {
                    works = 0;
                    break;
                }
                pat[pos] = line[i];
            }
            
            if(works) {
                total += patlen;
                break;
            }
        }
    }

    printf("Part a: %d\n", total);
}

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main(int argc, char **argv) {
    int counts[1000] = {0};

    while(1) {
        int num = 0;
        int result = scanf("%d", &num);

        if(!num) {
            break;
        }

        counts[num]++;
    }

    // Highest tracker
    int ai = -1, bi = -1, ci = -1;
    int ax = 0, bx = 0, cx = 0;

    // Lowest tracker
    int di = -1, ei = -1, fi = -1;
    int dx = 100000, ex = 100000, fx = 100000;

    for (int i = 100; i < 1000; i++) {
        if(counts[i] > ax) {
            ci = bi;
            bi = ai;
            ai = i;

            cx = bx;
            bx = ax;
            ax = counts[i];
        } else if (counts[i] > bx) {
            ci = bi;
            bi = i;

            cx = bx;
            bx = counts[i];
        } else if(counts[i] > cx) {
            ci = i;
            cx = counts[i];
        }

        if (!counts[i]) continue;

        if(counts[i] < dx) {
            fi = ei;
            ei = di;
            di = i;

            fx = ex;
            ex = dx;
            dx = counts[i];
        } else if (counts[i] < ex) {
            fi = ei;
            ei = i;

            fx = ex;
            ex = counts[i];
        } else if (counts[i] < fx) {
            fi = i;
            fx = counts[i];
        }
    }
    
    printf("The top 3 are %d, %d, and %d\n", ax, bx, cx);
    printf("Indices of %d, %d, %d\n", ai, bi, ci);
    printf("Answer: %d\n", ai * bi * ci);
    printf("\n");
    printf("The bottom 3 are %d, %d, and %d\n", dx, ex, fx);
    printf("Indices of %d, %d, %d\n", di, ei, fi);
    printf("Answer: %d\n", di * ei * fi);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int parse(char c) {
    int cmd = -1;
    if(c == 'r') { cmd = 0; }
    if(c == 'o') { cmd = 1; }
    if(c == 'y') { cmd = 2; }
    if(c == 'g') { cmd = 3; }
    if(c == 'b') { cmd = 4; }
    if(c == 'v') { cmd = 5; }

    return cmd;
}

int dist(int pos, int cmd) {
    int off = (6 - (pos - cmd)) % 6;
    if (off == 0) off = 6;

    return off;
}

int main(int argc, char **argv) {
    int total = 0;

    char input[10000] = {0};

    scanf("%9999s", input);
    int len = strlen(input);
    
    int pos = 0;
    for(int i = 0; i < len; i++) {
        char c = input[i];
        int cmd = parse(c);
        
        total += dist(pos, cmd);
        pos = cmd;
    }

    printf("Part a: %d\n", total);
    
    // PART B

    int counts[6] = {0};

    for(int i = 0; i < len; i++) {
        counts[parse(input[i])]++;
    }

    int totalb = 1;
    for(int i = 5; i >= 0; i--) {
        totalb += 5 + 6 * (counts[i] - 1);
    }
    printf("Part b: %d\n", totalb); 
}

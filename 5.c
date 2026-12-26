#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "util/hashmap.h"

// [0->7] [*7] [1->9] [*6] [1] [6] [/3] [bksp] [oct]
// [9] [*9] [/2] [1->9] [oct] [bksp]
typedef enum OpType {
    OP_APPEND,
    OP_MUL,
    OP_DIV,
    OP_REPLACE, // uses a and b
    OP_OCTAL,
    OP_BKSP
} OpType;

typedef struct Op {
    OpType type;
    int a, b;
} Op;

Op input[] = {
    /*{OP_APPEND, 9},
    {OP_MUL, 9},
    {OP_DIV, 2},
    {OP_REPLACE, 1, 9},
    {OP_OCTAL},
    {OP_BKSP}*/

    {OP_REPLACE, 0, 7},
    {OP_MUL, 7},
    {OP_REPLACE, 1, 9},
    {OP_MUL, 6},
    {OP_APPEND, 1},
    {OP_APPEND, 6},
    {OP_DIV, 3},
    {OP_BKSP},
    {OP_OCTAL}
};

#define NUM_OPS (sizeof(input) / sizeof((input)[0]))

INT_MAP(seen_list, int)

typedef struct OpResult {
    int val;
    bool success;
} OpResult;

OpResult try(int old, int new) {
    if(new > 9999) {
        return (OpResult) {old, false};
    } else {
        return (OpResult) {new, true};
    }
}

OpResult operate(int v, Op op) {
    switch(op.type) {
        case OP_APPEND:
            return try(v, v * 10 + op.a);
        case OP_MUL:
            return try(v, v * op.a);
        case OP_DIV:
            return try(v, v / op.a);
        case OP_REPLACE: {
            char buf[256];
            snprintf(buf, sizeof(buf), "%d", v);
            int len = strlen(buf);
            for(int i = 0; i < len; i++) {
                if(buf[i] == ('0' + ((char) op.a))) {
                    buf[i] = '0' + ((char) op.b);
                }
            }
            
            char *endptr;
            int final = (int) strtol(buf, &endptr, 10);
            return try(v, final);
        }
        case OP_OCTAL: {
            int decimal = v;
            int octal = 0, place = 1;

            while (decimal != 0) {
                int remainder = decimal % 8;
                octal += remainder * place;
                decimal /= 8;
                place *= 10;
            }

            return try(v, octal);
        }
        case OP_BKSP:
            return try(v, v / 10);
    }

    return (OpResult) {0, false};
}

void traverse_n(long cur, int n, seen_list *seen) {
    if(n == 0) return;

    for(size_t i = 0; i < NUM_OPS; i++) {
        Op nextop = input[i];
        OpResult res = operate(cur, nextop);
        
        int *ref = seen_list_get(seen, res.val);
        if(ref == NULL) {
            seen_list_put(seen, res.val, 1);
        }

        traverse_n(res.val, n - 1, seen);
    }
}

void traverse(long cur, seen_list *seen) {
    for(size_t i = 0; i < NUM_OPS; i++) {
        Op nextop = input[i];
        OpResult res = operate(cur, nextop);

        if(!res.success) continue;
        
        int *ref = seen_list_get(seen, res.val);
        if(ref == NULL) {
            seen_list_put(seen, res.val, 1);
            traverse(res.val, seen);
        }
    }
}

int main(void) {
    seen_list seen = {0};
    
    traverse_n(0, 3, &seen);

    int suma = 0;
    for (size_t i = 0; i < seen.cap; i++) {
        for (seen_list_entry *e = seen.buckets[i]; e; e = e->next) {
            suma += e->key;
        }
    }

    printf("Part a: %d\n", suma);

    seen_list seenb = {0};
    int sumb = 0;

    traverse(0, &seenb);

    for (size_t i = 0; i < seenb.cap; i++) {
        for (seen_list_entry *e = seenb.buckets[i]; e; e = e->next) {
            sumb += e->key;
        }
    }

    printf("Part b: %d\n", sumb);
    

    seen_list_free(&seen);
}

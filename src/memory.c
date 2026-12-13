#include "memory.h"

extern char _end[];
char *next = _end;

char *freed[64];
int freed_count = 0;

char* alloc(int size) {
    if (freed_count > 0) {
        freed_count = freed_count - 1;
        return freed[freed_count];
    }
    char *start = next;
    if ((unsigned long)start+size > 0x800FF0000) {
        return 0;
    }
    next = next + size;
    return start;
}

void dealloc(char *spot) {
    int c = 0;
    while (c < freed_count) {
        if (freed[c] == spot) {
            return;
        }
        c++;
    }
    freed[freed_count] = spot;
    freed_count = freed_count + 1;
}
#include "memory.h"

extern char _end[];
char *next = _end;

char* alloc(int size) {
    char *start = next;
    if ((unsigned long)start+size > 0x800FF0000) {
        return 0;
    }
    next = next + size;
    return start;
}
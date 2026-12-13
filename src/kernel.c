#include "uart.h"
#include "number.h"

extern char _end[];
char *next = _end;

int strings_equal(char *a, char *b) {
    while (*a != 0) {
        if (*a != *b) {
            return 0;
        }
        a = a + 1;
        b = b + 1;
    }

    if (*b == 0) {
        return 1;
    }
    return 0;
}

void crashed() {
    unsigned long where;
    unsigned long why;
    __asm__("mrs %0, elr_el1" : "=r"(where));
    __asm__("mrs %0, esr_el1" : "=r"(why));
    newline();
    puts("================================");
    newline();
    puts("        KERNEL CRASHED          ");
    newline();
    puts("================================");
    newline();
    puts("   where :  0x");
    puthex(where);
    newline();
    puts("   why   :  0x");
    puthex(why);
    newline();
    puts("   kind  :  0x");
    puthex(why >> 26);
    newline();
    puts("--------------------------------");
    newline();
    puts("         system halted          ");
    while (1) {
    }
}

char* alloc(int size) {
    char *start = next;
    if ((unsigned long)start+size > 0x800FF0000) {
        return 0;
    }
    next = next + size;
    return start;
}

void kmain() {
    char line[64];
    int len = 0;

    puts("Welcome to oops!");
    newline();
    puts("> ");
    while (1) {
        char key = getc();
        if (key == 13) {
            line[len] = 0;
            len = 0;
            newline();
            if (strings_equal(line, "hello")) {
                puts("Hello from oops!");
            } else if (strings_equal(line, "help")) {
                puts("commands: hello, help, crash");
            } else if (strings_equal(line, "crash")) {
                __asm__("udf #0");
            } else if (strings_equal(line, "mem")) {
                puts("kernel ends at 0x");
                puthex((unsigned long)_end);
                newline();
                puts("free bytes: 0x");
                puthex(0x800FF0000 - (unsigned long)next);
            } else if (strings_equal(line, "grab")) {
                char *allocated = alloc(16);
                puts("got 0x");
                puthex((unsigned long)allocated);
            } else {
                puts("unknown command");
            }
            newline();
            puts("> ");
        } else if (key == 127) {
            if (len > 0){
                putc('\b');
                putc(' ');
                putc('\b');
                len = len - 1;
            }
        } else {
            if (len < 63) {
                line[len] = key;
                len = len + 1;
                putc(key);
            }
        }
    }
}

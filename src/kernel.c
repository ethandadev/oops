#include "uart.h"
#include "number.h"
#include "memory.h"

void shell();

int strings_equal(char *a, char *b) {
    while (*a != 0) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }

    if (*b == 0) {
        return 1;
    }
    return 0;
}

void kernel_crashed() {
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

void program_crashed(unsigned long number, char *text) {
    unsigned long where;
    unsigned long why;
    __asm__("mrs %0, elr_el1" : "=r"(where));
    __asm__("mrs %0, esr_el1" : "=r"(why));

    if (why>>26 == 0x15) {
        if (number == 64){
            puts(text);
        } else if (number == 93) {
            newline();
            puts("program exited"); 
            __asm__("msr elr_el1, %0" :: "r"((unsigned long)shell));
            __asm__("msr spsr_el1, %0" :: "r"((unsigned long)5));
        } else {
            newline();
            puts("unknown svc request.");
        }
    } else {
        newline();
        puts("+------------------------------+");
        newline();
        puts("|       PROGRAM CRASHED        |");
        newline();
        puts("+------------------------------+");
        newline();
        puts("   where :  0x");
        puthex(where);
        newline();
        puts("   kind  :  0x");
        puthex(why >> 26);
        newline();
        puts("+------------------------------+");
        newline();
        puts("   your kernel is still alive   ");
        while (1) {}
    }
}

void hello_program() {
    puts("hello from the 1st ever program :D");
    newline();
    __asm__("mov x8, 64\n mov x1, %0\n svc 0" :: "r"("svc request.") : "x8", "x1");
    newline();
    puts("12345");
    __asm__("mov x8, 93\n svc 0" ::: "x8");
    while (1) {}
}

__attribute__((aligned(16))) char user_stack[4096];
void run_program() {
    __asm__("msr elr_el1, %0" :: "r"((unsigned long)hello_program));
    __asm__("msr spsr_el1, %0" :: "r"((unsigned long)0));
    __asm__("msr sp_el0, %0" :: "r"((unsigned long)user_stack + 4096));
    __asm__("eret");
}

void shell() {
    char line[64];
    int len = 0;
    char *last = 0;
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
                puts("oops commands");
                newline();
                puts("----------------------------");
                newline();
                puts("hello     say hi");
                newline();
                puts("help      show this menu");
                newline();
                puts("mem       show free memory");
                newline();
                puts("grab      take 16 bytes");
                newline();
                puts("drop      give them back");
                newline();
                puts("crash     break on purpose");
                newline();
                puts("exit      power off");
                newline();
                puts("level     shows how powerful kernel is");
                newline();
                puts("----------------------------");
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
                last = allocated;
                puts("got 0x");
                puthex((unsigned long)allocated);
            } else if (strings_equal(line, "drop")) {
                dealloc(last);
                puts("dropped");
            } else if (strings_equal(line, "exit")) {
                puts("Exiting oops...");
                __asm__("ldr x0, =0x84000008\n hvc 0");
            } else if (strings_equal(line, "level")) {
                unsigned long level;
                __asm__("mrs %0, CurrentEL" : "=r"(level));
                puts("I am at EL");
                putnum(level >> 2);
            } else if (strings_equal(line, "run")) {
                run_program();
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
                len--;
            }
        } else {
            if (len < 63) {
                line[len] = key;
                len++;
                putc(key);
            }
        }
    }
}

void kmain() {
    puts("Welcome to oops!");
    shell();
}

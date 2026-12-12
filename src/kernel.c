void putc(char c) {
    char *uart = (char *)0x201000000;
    *uart = c;
}

void puts(char *s) {
    while (*s != 0) {
        putc(*s);
        s = s + 1;
    }
}

void newline() {
    putc('\n');
}

char getc() {
    volatile char *flag = (volatile char *)0x201000018;
    while ((*flag & 16)!= 0) {
    }
    volatile char *data = (volatile char *)0x201000000;
    return *data;
}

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

void putdigit(int n) {
    putc('0' + n);
}

void putnum(int n) {
    if (n == 0) {
        putdigit(0);
    }
    char digits[20];
    int count = 0;

    while (n > 0) {
        digits[count] = n % 10; 
        count = count + 1; 
        n = n / 10;
    }

    while (count > 0) {
        count = count - 1;        // step back one box
        putdigit(digits[count]);         // print what's in that box
    }
}


void puthexdigit(int n) {
    if (n < 10) {
        putdigit(n);
    } else {
        putc('a' + (n%10));
    }
}

void puthex(unsigned long n) {
    if (n == 0) {
        putdigit(0);
    }
    char digits[20];
    int count = 0;

    while (n > 0) {
        digits[count] = n % 16; 
        count = count + 1; 
        n = n / 16;
    }

    while (count > 0) {
        count = count - 1;        // step back one box
        puthexdigit(digits[count]);         // print what's in that box
    }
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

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

int equal(char *a, char *b) {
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
    char digits[20];    // boxes to hold the digits
    int count = 0;      // how many boxes are filled

    while (n > 0) {
        digits[count] = n % 10;   // grab the last digit
        count = count + 1;        // move to the next box
        n = n / 10;               // cut off that digit
    }
}

void kmain() {
    char line[64];
    int len = 0;

    puts("Welcome to oops!");
    putnum(123);
    newline();
    puts("> ");
    while (1) {
        char key = getc();
        if (key == 13) {
            line[len] = 0;
            len = 0;
            newline();
            if (equal(line, "hello")) {
                puts("Hello from oops!");
            } else if (equal(line, "help")) {
                puts("commands: hello, help");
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

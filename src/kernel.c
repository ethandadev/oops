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


void kmain() {
    puts("Hi");
}

void putc(char c) {
    char *uart = (char *)0x201000000;
    *uart = c;
}

void kmain() {
    putc('Z');
}

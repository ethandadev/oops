void kmain() {
    char *uart = (char *)0x201000000;
    *uart = 'H';
}

#include "uart.h"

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
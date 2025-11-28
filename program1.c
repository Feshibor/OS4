#include <unistd.h>
#include "functions.h"

static void print_str(const char *s) {
    int len = 0;
    while (s[len]) len++;
    write(1, s, len);
}

static void print_int(int n) {
    char buf[16];
    int i = 0, neg = 0;
    if (n < 0) { neg = 1; n = -n; }
    if (n == 0) buf[i++] = '0';
    while (n > 0) { buf[i++] = '0' + n % 10; n /= 10; }
    if (neg) buf[i++] = '-';
    while (i--) write(1, &buf[i], 1);
}

static void print_float(float f) {
    if (f < 0) { print_str("-"); f = -f; }
    print_int((int)f);
    print_str(".");
    f -= (int)f;
    for (int i = 0; i < 6; i++) {
        f *= 10;
        char c = '0' + (int)f;
        write(1, &c, 1);
        f -= (int)f;
    }
}

static int read_line(char *buf, int max) {
    int n = 0;
    char c;
    while (n < max - 1 && read(0, &c, 1) > 0 && c != '\n')
        buf[n++] = c;
    buf[n] = 0;
    return n;
}

static const char* parse_int(const char *s, int *r) {
    while (*s == ' ') s++;
    int sign = 1, num = 0;
    if (*s == '-') { sign = -1; s++; }
    while (*s >= '0' && *s <= '9') num = num * 10 + (*s++ - '0');
    *r = num * sign;
    return s;
}

int main() {
    char buf[256];
    print_str("Program 1 (compile-time linking, lib1)\n");
    print_str("Commands: 1 a b | 2 k | q\n");
    
    while (1) {
        print_str("> ");
        if (read_line(buf, 256) == 0) continue;
        if (buf[0] == 'q') break;
        
        int cmd;
        const char *p = parse_int(buf, &cmd);
        
        if (cmd == 1) {
            int a, b;
            p = parse_int(p, &a);
            p = parse_int(p, &b);
            print_str("prime_count = ");
            print_int(prime_count(a, b));
            print_str("\n");
        } else if (cmd == 2) {
            int k;
            parse_int(p, &k);
            print_str("pi = ");
            print_float(pi(k));
            print_str("\n");
        }
    }
    return 0;
}

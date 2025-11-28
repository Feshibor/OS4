#include <unistd.h>
#include <dlfcn.h>

typedef int (*prime_count_fn)(int, int);
typedef float (*pi_fn)(int);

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

static const char *libs[] = {"./libfunc1.so", "./libfunc2.so"};
static int cur = 0;
static void *handle = 0;
static prime_count_fn fn_prime = 0;
static pi_fn fn_pi = 0;

static int load_lib(int idx) {
    if (handle) dlclose(handle);
    handle = dlopen(libs[idx], RTLD_NOW);
    if (!handle) { print_str("dlopen error\n"); return -1; }
    fn_prime = (prime_count_fn)dlsym(handle, "prime_count");
    fn_pi = (pi_fn)dlsym(handle, "pi");
    if (!fn_prime || !fn_pi) { print_str("dlsym error\n"); return -1; }
    cur = idx;
    print_str("Loaded: "); print_str(libs[idx]); print_str("\n");
    return 0;
}

int main() {
    char buf[256];
    print_str("Program 2 (runtime loading)\n");
    print_str("Commands: 0 (switch lib) | 1 a b | 2 k | q\n");
    
    if (load_lib(0) < 0) return 1;
    
    while (1) {
        print_str("> ");
        if (read_line(buf, 256) == 0) continue;
        if (buf[0] == 'q') break;
        
        int cmd;
        const char *p = parse_int(buf, &cmd);
        
        if (cmd == 0) {
            load_lib(1 - cur);
        } else if (cmd == 1) {
            int a, b;
            p = parse_int(p, &a);
            p = parse_int(p, &b);
            print_str("prime_count = ");
            print_int(fn_prime(a, b));
            print_str("\n");
        } else if (cmd == 2) {
            int k;
            parse_int(p, &k);
            print_str("pi = ");
            print_float(fn_pi(k));
            print_str("\n");
        }
    }
    if (handle) dlclose(handle);
    return 0;
}

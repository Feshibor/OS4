CC = gcc
CFLAGS = -Wall -fPIC

all: libfunc1.so libfunc2.so program1 program2

libfunc1.so: functions1.c functions.h
	$(CC) $(CFLAGS) -shared -o $@ functions1.c

libfunc2.so: functions2.c functions.h
	$(CC) $(CFLAGS) -shared -o $@ functions2.c

program1: program1.c libfunc1.so
	$(CC) $(CFLAGS) -o $@ program1.c -L. -lfunc1 -Wl,-rpath,.

program2: program2.c
	$(CC) $(CFLAGS) -o $@ program2.c -ldl

clean:
	rm -f *.so program1 program2

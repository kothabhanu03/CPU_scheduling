CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -O2

all: cpu_scheduler

cpu_scheduler: main.c
	$(CC) $(CFLAGS) main.c -o cpu_scheduler

clean:
	rm -f cpu_scheduler cpu_scheduler.exe

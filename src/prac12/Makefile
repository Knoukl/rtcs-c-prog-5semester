CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = task1_polling thread_pool_server task2_thread_pool_server

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(PROGRAMS)

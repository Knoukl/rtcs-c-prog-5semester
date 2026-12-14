CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

.PHONY: all clean
all: message_queue tcp_relay

message_queue: message_queue.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f message_queue tcp_relay

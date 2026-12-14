CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

.PHONY: all clean
all: production_line

production_line: production_line.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f production_line

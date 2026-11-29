CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = task1_numbers task2_feed_cats

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(PROGRAMS)

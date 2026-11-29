CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = mutex1 join1 employees_without_mutex employees_with_mutex

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(PROGRAMS)

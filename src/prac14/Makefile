CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = listing14_1_unix_server listing14_2_unix_client \
           listing14_3_http_client listing14_4_http_client \
           task3_unix task4_inet_server task4_inet_client \
           philosophers_ordered philosophers_atomic

.PHONY: all clean

all: $(PROGRAMS)

philosophers_ordered philosophers_atomic: THREAD_FLAGS = -pthread

%: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(THREAD_FLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(PROGRAMS)

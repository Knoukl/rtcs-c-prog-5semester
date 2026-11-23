CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0
LDLIBS = -lrt

PROGRAMS = listing12_1_sharmem listing12_2_shm_write listing12_3_shm_read listing12_4_msgq_send listing12_5_msgq_recv task3_shared_memory task3_message_queue

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f $(PROGRAMS)

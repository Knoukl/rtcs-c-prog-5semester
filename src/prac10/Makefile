CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = listing13_1_write_cntr_shm listing13_2_read_cntr_shm listing13_3_write_cntr_with_sem listing13_4_server listing13_5_client task3_without_sem task3_with_sem

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

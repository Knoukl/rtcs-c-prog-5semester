CC = gcc
CFLAGS = -std=gnu99 -Wall -Wextra -O0

PROGRAMS = listing11_1_sortuniq listing11_2_talk listing11_3_connect listing11_4_talk3 listing11_5_servertalk1 listing11_6_clienttalk1 listing11_7_servertalk2 listing11_8_clienttalk2 task3_ls_wc task3_who_wc task4_one_way task4_two_way

.PHONY: all clean

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

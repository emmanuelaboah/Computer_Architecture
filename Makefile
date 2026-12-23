CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic

.PHONY: test
test: build/test_schedule
	./build/test_schedule

build/test_schedule: tests/test_schedule.c Traffic_light_intersection/schedule.h
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_schedule.c -o $@

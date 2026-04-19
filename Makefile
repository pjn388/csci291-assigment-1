CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS = -lm

SRCS = main.c simulate.c stats.c report.c print.c
PROVIDED = cli.c profile.c rng.c
OBJS = build/main.o build/simulate.o build/stats.o build/report.o build/print.o build/cli.o build/profile.o build/rng.o

TARGET = steelsim
BUILD_DIR = build

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

build/main.o: main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c main.c -o $@

build/simulate.o: simulate.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c simulate.c -o $@

build/stats.o: stats.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c stats.c -o $@

build/report.o: report.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c report.c -o $@

build/print.o: print.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c print.c -o $@

build/cli.o: cli.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c cli.c -o $@

build/profile.o: profile.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c profile.c -o $@

build/rng.o: rng.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c rng.c -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
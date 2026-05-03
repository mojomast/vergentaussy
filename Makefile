CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = vergenta
SRC = main.c vergenta.c
TEST_SRC = test_vergenta.c vergenta.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRC) vergenta.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

test: $(TEST_SRC) vergenta.h greatest.h
	$(CC) $(CFLAGS) -o test_runner $(TEST_SRC)
	./test_runner

clean:
	rm -f $(TARGET) test_runner *.o .built VERGENTA-REPORT.md

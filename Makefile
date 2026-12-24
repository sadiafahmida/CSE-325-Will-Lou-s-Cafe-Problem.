CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -pthread -O2
TARGET = cafe
SOURCE = src/cafe.c

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

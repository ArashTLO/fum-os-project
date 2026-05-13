CC      = gcc
CFLAGS  = -Wall -Wextra -pthread -fsanitize=thread -Iinclude
SRCS    = src/main.c src/manager.c src/searcher.c src/work_queue.c src/search.c
TARGET  = search

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

.PHONY: all clean

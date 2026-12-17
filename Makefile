CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRCS = main.c array.c stack.c queue.c linkedlist.c tree.c graph.c
OBJS = $(SRCS:.c=.o)
TARGET = dispatch_system

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

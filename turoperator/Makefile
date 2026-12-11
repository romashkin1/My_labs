CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = app
OBJS = main.o tours.o

all: $(TARGET)

$(TARGET): $(OBJS)
  $(CC) $(LDFLAGS) $^ -o $@

main.o: main.c tours.h
  $(CC) $(CFLAGS) -c $< -o $@

tours.o: tours.c tours.h
  $(CC) $(CFLAGS) -c $< -o $@

clean:
  rm -f $(OBJS) $(TARGET)

run: $(TARGET)
  ./$(TARGET)

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
TARGET = addressbook
SOURCES = main.c contact.c file.c populate.c

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCES) contact.h file.h populate.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

CC = gcc

CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -lcjson -lm

PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin

# Auto-discover every translation unit under apps/, src/ and plugins/.
# The vendored stb_image implementation is excluded from the wildcard.
SRC = $(filter-out plugins/ascii/stb_image.c,$(shell find apps src plugins -name '*.c'))

TARGET = swift

.PHONY: all run clean install uninstall

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

install: all
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)
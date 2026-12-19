CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -Wno-unused-parameter
EXTRA_CFLAGS ?=

PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib

SRCDIR ?= src
TARGET = libishstub.so
SOURCES = $(wildcard $(SRCDIR)/*.c)

.PHONY: all install uninstall clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -fPIC -shared -o $@ $^

install: $(TARGET)
	install -d $(LIBDIR)
	install -m 755 $(TARGET) $(LIBDIR)/$(TARGET)

uninstall:
	rm -f $(LIBDIR)/$(TARGET)

clean:
	rm -f $(TARGET)

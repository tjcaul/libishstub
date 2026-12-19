CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -Wno-unused-parameter

PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib
BINDIR ?= $(PREFIX)/bin

BUILD_DIR ?= build

LIB_SRCDIR = src/libishstub
LIB_TARGET = libishstub.so
LIB_TARGET_DBG = libishstub.debug.so
LIB_SOURCES = $(wildcard $(LIB_SRCDIR)/*.c)

ISHSTUB_TARGET = ishstub
ISHSTUB_SOURCE = src/tools/ishstub.c

.PHONY: all install uninstall clean

TARGETS := $(BUILD_DIR)/$(LIB_TARGET)
TARGETS += $(BUILD_DIR)/$(LIB_TARGET_DBG)
TARGETS += $(BUILD_DIR)/$(ISHSTUB_TARGET)
all: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/$(LIB_TARGET): $(LIB_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) \
		-fPIC -shared -o $@ $^

$(BUILD_DIR)/$(LIB_TARGET_DBG): $(LIB_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) \
		-DDEBUG \
		-fPIC -shared -o $@ $^

$(BUILD_DIR)/$(ISHSTUB_TARGET): $(ISHSTUB_SOURCE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) \
		-DLIBISHSTUB_PATH='"$(LIBDIR)/$(LIB_TARGET)"' \
		-DLIBISHSTUB_DBG_PATH='"$(LIBDIR)/$(LIB_TARGET_DBG)"' \
		-o $@ $^

install: $(TARGETS)
	install -d $(LIBDIR)
	install -m 755 $(BUILD_DIR)/$(LIB_TARGET) \
		$(LIBDIR)/$(LIB_TARGET)
	install -m 755 $(BUILD_DIR)/$(LIB_TARGET_DBG) \
		$(LIBDIR)/$(LIB_TARGET_DBG)
	install -d $(BINDIR)
	install -m 755 $(BUILD_DIR)/$(ISHSTUB_TARGET) \
		$(BINDIR)/$(ISHSTUB_TARGET)

uninstall:
	rm -f $(LIBDIR)/$(LIB_TARGET)
	rm -f $(LIBDIR)/$(LIB_TARGET_DBG)
	rm -f $(BINDIR)/$(ISHSTUB_TARGET)

clean:
	rm -f $(BUILD_DIR)/$(LIB_TARGET)
	rm -f $(BUILD_DIR)/$(LIB_TARGET_DBG)
	rm -f $(BUILD_DIR)/$(ISHSTUB_TARGET)
	rm -rf $(BUILD_DIR)

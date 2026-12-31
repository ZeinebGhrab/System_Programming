CC      ?= gcc
CFLAGS  += -D_GNU_SOURCE -Wall -Werror
CPPFLAGS += -Iinclude

BUILD := build
LIB   := $(BUILD)/libutils.a

SRCS := $(wildcard 0*/*.c 0*/*/*.c)
BINS := $(addprefix $(BUILD)/,$(basename $(notdir $(SRCS))))

vpath %.c $(sort $(dir $(SRCS)))

all: $(BINS)

$(BUILD):
	mkdir -p $@

$(BUILD)/utils.o: lib/utils.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIB): $(BUILD)/utils.o
	$(AR) rcs $@ $^

$(BUILD)/%: %.c include/utils.h $(LIB) | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $< $(LIB) -o $@

clean:
	rm -rf $(BUILD)
	rm -f 05_named_pipes/*/versserveur 05_named_pipes/*/versclient

.PHONY: all clean

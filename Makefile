CC       ?= gcc
CFLAGS   += -D_GNU_SOURCE -Wall -Werror
CPPFLAGS += -Iinclude

BUILD := build
LIB   := $(BUILD)/libutils.a

SRCS := $(wildcard TD*/*/*.c TD*/*/*/*.c)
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

$(BUILD)/pipeline $(BUILD)/pipeline_args: TD4/04_pipeline/pipeline_common.h

clean:
	rm -rf $(BUILD)
	find . \( -name versserveur -o -name versclient \) -type p -delete

.PHONY: all clean

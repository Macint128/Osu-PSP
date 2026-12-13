CC ?= cc
CFLAGS := -std=c11 -Wall -Wextra -Werror -O2 -I../include
TARGET := test_core
SOURCES := test_core.c ../src/osu_parser.c ../src/mania_ruleset.c \
           ../src/basic_mode.c ../src/catch_mode.c

.PHONY: all clean

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

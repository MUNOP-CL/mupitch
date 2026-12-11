CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -O2 -g
CPPFLAGS = -Iinclude
LDLIBS   = -lm
# Step 2 (ALSA): add -lasound to APP_LDLIBS
APP_LDLIBS = $(LDLIBS)

BUILD = build
LIB   = $(BUILD)/libmupitch.a

LIB_SRC  = src/pitch.c src/notes.c
APP_SRC  = app/main.c app/capture.c
TEST_SRC = tests/test_notes.c

LIB_OBJ  = $(LIB_SRC:%.c=$(BUILD)/%.o)
APP_OBJ  = $(APP_SRC:%.c=$(BUILD)/%.o)
TEST_OBJ = $(TEST_SRC:%.c=$(BUILD)/%.o)

.PHONY: all lib app test clean

all: lib app

lib: $(LIB)

app: $(BUILD)/mupitch-check

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

$(BUILD)/mupitch-check: $(APP_OBJ) $(LIB)
	$(CC) $(CFLAGS) $^ -o $@ $(APP_LDLIBS)

$(BUILD)/test_notes: $(TEST_OBJ) $(LIB)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

test: $(BUILD)/test_notes
	./$(BUILD)/test_notes

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

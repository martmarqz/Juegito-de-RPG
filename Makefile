
CC      := gcc
INCDIR  := inc
SRCDIR  := src
OBJDIR  := obj

CFLAGS  := -std=c11 -Wall -Wextra -g -I$(INCDIR)
LDFLAGS :=
LDLIBS  :=

TARGET  := mazmorra
MAPA    ?= mazmorra.txt

SRCS    := $(wildcard $(SRCDIR)/*.c)
OBJS    := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
DEPS    := $(OBJS:.o=.d)

VALGRIND_FLAGS := --leak-check=full --show-leak-kinds=all \
                  --track-origins=yes --error-exitcode=1

.PHONY: all run valgrind clean rebuild

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJDIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET) $(MAPA)

valgrind: $(TARGET)
	valgrind $(VALGRIND_FLAGS) ./$(TARGET) $(MAPA)

clean:
	rm -rf $(OBJDIR) $(TARGET)

rebuild: clean all

-include $(DEPS)
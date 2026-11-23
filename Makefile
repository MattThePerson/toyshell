.SECONDARY:

CC = gcc
# CFLAGS = -std=c99 -g -Wall -Wextra -Wwrite-strings -Wshadow -Wformat=2 -Wnull-dereference
CFLAGS = -std=c99 -g
LDFLAGS =
LDLIBS = #-lreadline

SRC = src
OBJ = obj
DIST = dist

INTSRC = $(SRC)/internal
INTOBJ = $(OBJ)/internal
CMDSRC = $(SRC)/cmd
CMDOBJ = $(OBJ)/cmd

DEFAULT = main

SRCFILES = $(wildcard $(INTSRC)/*.c) $(wildcard $(INTSRC)/**/*.c)
OBJFILES = $(patsubst $(INTSRC)/%.c,$(INTOBJ)/%.o,$(SRCFILES))

default: clean run
run: run/$(DEFAULT)
build: dist/$(DEFAULT)

# = RUN ================

run/%: $(DIST)/%
	@./$(DIST)/$* $(ARGS)

# = BUILD ====================

$(DIST)/%: $(CMDOBJ)/%.o $(OBJFILES)
	@mkdir -p $(@D)
	$(CC) $^ $(LDFLAGS) -o $@ $(LDLIBS)

$(INTOBJ)/%.o: $(INTSRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(CMDOBJ)/%.o: $(CMDSRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# = MISC ================

tidy:
	rm -rf $(OBJ)

clean: tidy
	rm -rf $(DIST)

.PHONY: default run build tidy clean


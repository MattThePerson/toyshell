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

DEFAULT = toysh
DTARGET = $(DIST)/$(DEFAULT)

SRCFILES = $(wildcard $(INTSRC)/*.c) $(wildcard $(INTSRC)/**/*.c)
OBJFILES = $(patsubst $(INTSRC)/%.c,$(INTOBJ)/%.o,$(SRCFILES))

BINDIR = /usr/local/bin

default: build

# = RUN ======================

run: run/$(DEFAULT)

run/%: $(DIST)/%
	@./$(DIST)/$* $(ARGS)

# = BUILD ====================

build: $(DTARGET)

$(DIST)/%: $(CMDOBJ)/%.o $(OBJFILES)
	@mkdir -p $(@D)
	$(CC) $^ $(LDFLAGS) -o $@ $(LDLIBS)

$(INTOBJ)/%.o: $(INTSRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(CMDOBJ)/%.o: $(CMDSRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# = INSTALL ==================

install:
	@test -f $(DTARGET) || { echo "error: $(DTARGET) not found, run 'make' first" >&2; exit 1; }
	install -d $(BINDIR)
	install -m 755 $(DTARGET) $(BINDIR)/

uninstall:
	rm -rf $(BINDIR)/$(notdir $(DTARGET))

# = MISC ================

tidy:
	rm -rf $(OBJ)

clean: tidy
	rm -rf $(DIST)

.PHONY: default run build tidy clean


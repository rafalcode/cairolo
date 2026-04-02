CC=gcc
CPP=g++
CFLAGS=-g -Wall
SPECLIBS=-lcairo -lm

define PROG_WITH_PNG_OUTPUT
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}
	./$@
	feh $@.png
endef

define PROG_WITH_SVG_OUTPUT
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}
	./$@
	rsvg-convert $@.svg -b white -o $@.png
	feh $@.png
endef

# below included file defines the $EXECUTABLES var.
include executables.mk

# source files beginning
m%: m%.c
	$(PROG_WITH_PNG_OUTPUT)
t%: t%.c
	$(PROG_WITH_PNG_OUTPUT)
b%: b%.c
	$(PROG_WITH_PNG_OUTPUT)

# svg output progs
s%: s%.c
	$(PROG_WITH_SVG_OUTPUT)

.PHONY: clean

clean:
	rm -f ${EXECUTABLES}

CC=gcc
CPP=g++
CFLAGS=-g -Wall
SPECLIBS=-lcairo -lm
SPECINC=-I/home/nutria/mylocal/include
# NOTE: beware cairomm, it can be a little devil to compile
# prob due to its being part of a bigger project
SPECINC2=`pkg-config --cflags cairomm-1.0`
SPECLIBS2=`pkg-config --libs cairomm-1.0`

EXECUTABLES=bin11 six m0 m2

#  The dots is one thing, the lines connecting them is another. Started to butcher this one. It's recovered.
b11: b11.c
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}

#  Get the first six points
six: six.c
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}
fourl0: fourl0.c
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}
m0: m0.c
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}
m2: m2.c
	${CC} ${CFLAGS} -o $@ $^ ${SPECLIBS}

.PHONY: clean

clean:
	rm -f ${EXECUTABLES}

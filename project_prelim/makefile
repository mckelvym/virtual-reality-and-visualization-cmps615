#Edit here if needed
PROG=project_prelim
####################

CC=g++
CPPFLAGS+=-Wall -Werror -g -I/usr/include -L/usr/lib
LDFLAGS= -lGLU -lglut -lXmu

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

default: all

#Edit here if needed
$(PROG):$(OBJECTS)
	$(CC) $(LDFLAGS) -o $(PROG) $(OBJECTS) 
####################

all:	$(PROG)
clean:
	rm -f $(PROG) $(OBJECTS) *~
%.o:	%.C
	$(CC) $(CPPFLAGS) -o $@ -c $<

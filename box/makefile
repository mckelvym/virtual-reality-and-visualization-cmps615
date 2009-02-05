#Edit here if needed
PROG=demo
####################

VJ_BASE_DIR=/usr/local

CC=g++
CPPPLAGS+=-Wall -Werror -g 
CPPFLAGS+=-I/usr/include
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/vrjuggler-2.2 -I$(VJ_BASE_DIR)/include/vpr-2.0
CPPFLAGS+=-DVR_JUGGLER
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/gadgeteer-1.2 -I$(VJ_BASE_DIR)/include/jccl-1.2

LDFLAGS+=-L/usr/lib
LDFLAGS+=-L$(VJ_BASE_DIR)/lib/gadgeteer -L$(VJ_BASE_DIR)/lib/jccl
LDFLAGS+=-L$(VJ_BASE_DIR)/lib 

#LDLIBS+=-lGL -lGLU -lglut -lXmu
LDLIBS+=-lGLU -lglut -lXmu
LDLIBS+=-lvrj_ogl-2_2
LDLIBS+=-lboost_filesystem

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

default: all

#Edit here if needed
$(PROG):$(OBJECTS)
	$(CC) $(LDFLAGS) $(LDLIBS) -o $(PROG) $(OBJECTS) 
####################

all:	$(PROG)
clean:
	rm -f $(PROG) $(OBJECTS) *~
%.o:	%.C
	$(CC) $(CPPFLAGS) -o $@ -c $<

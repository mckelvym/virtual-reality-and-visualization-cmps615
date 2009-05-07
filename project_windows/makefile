#Edit here if needed
PROG=vrproj
####################

#VJ_BASE_DIR=/usr/local
VJ_BASE_DIR=/usr
#VJ_BASE_DIR=$(CBSUPPORT)

CC=g++
CPPFLAGS+=-DVR_JUGGLER -Wall -Werror -Wno-deprecated -g 
CPPFLAGS+=-I/usr/include
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/gmtl-0.5.4
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/cppdom-0.7.10/
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/vrjuggler-2.2
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/vpr-2.0
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/gadgeteer-1.2 
CPPFLAGS+=-I$(VJ_BASE_DIR)/include/jccl-1.2

LDFLAGS+=-L/usr/lib64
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

.PHONY: clean

# Disable implicit rules
.SUFFIXES:

CC = gcc
CFLAGS = 
LDFLAGS =

# Note: -lnsl does not seem to work on Mac OS but will
# probably be necessary on Solaris for linking network-related functions 
#LIBS += -lsocket -lnsl -lrt
LIBS += -lpthread

INCLUDE = csapp.h
OBJS = csapp.o
INCLDIR = -I.

PROGS = commande_sans_fils commande lambda-dup2 lambda-fils lambda mycopy mycopy2 pipe_empty_hello toto_titi tube_simple_2w tube_simple tube_fils tube my_cmd fileinfo cmd_cat_nl

all: $(PROGS)

%.o: %.c $(INCLUDE)
	$(CC) $(CFLAGS) $(INCLDIR) -c -o $@ $<

%: %.o $(OBJS)
	$(CC) -o $@ $(LDFLAGS) $^ $(LIBS)

clean:
	@rm -f $(PROGS) *.o
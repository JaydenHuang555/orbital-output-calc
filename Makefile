NAME=orbit
CC=gcc
SRC=$(shell find . -type f -name '*.c')

LIBS:= -lcjson 
# -lncurses
THREAD:= 
#-pthread
# LIBS=ncurses
LARGS=-Icommon -I$(shell pwd)
all:
	make build
build:
	$(CC) -Wall $(LARGS) -Wextra -pedantic $(THREAD) $(LIBS) $(SRC) -no-pie -o $(NAME)	
debug:
	$(CC) -Wall $(LARGS) -Wextra -pedantic $(THREAD) $(LIBS) $(SRC) -g -no-pie -o $(NAME)	
bear:
	bear -- $(CC) -Wall $(LARGS) -Wextra -pedantic $(THREAD) $(LIBS) $(SRC) -no-pie -o $(NAME)

CC=gcc
CFLAGS=-O2 -Iinclude
TARGET=a.out
SRC=main.c command-line_arguments.c container.c
SRCDIR=src
OBJDIR=build
OBJ=$(SRC:%.c=%.o)
SRCS=$(SRC:%=$(SRCDIR)/%)
OBJS=$(OBJ:%=$(OBJDIR)/%)


RMCMD=rm -f
ifeq ($(OS), Windows_NT)
	RMCMD=del /f
endif


all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) -c $(CFLAGS) $^ -o $@

clean:
	$(RMCMD) $(TARGET)

cleanobj: clean
	$(RMCMD) $(OBJS)

cleanall: clean cleanobj

.PHONY: all clean
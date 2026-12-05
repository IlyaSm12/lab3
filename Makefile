CC=gcc
CFLAGS=-O2 -Iinclude
TARGET=a.out

SRC=main.c command-line_arguments.c container.c print_table.c csv.c sortings.c generation.c struct_publication.c comparators.c sort_data.c

SRCDIR=src
TESTDIR=tests
OBJDIR=build

OBJ=$(SRC:%.c=%.o)
OBJS=$(OBJ:%=$(OBJDIR)/%)


TEST_CONTAINER_SRC=testing_container.c container.c
TEST_CONTAINER_OBJ=$(TEST_CONTAINER_SRC:%.c=%.o)
TEST_CONTAINER_OBJS=$(TEST_CONTAINER_OBJ:%=$(OBJDIR)/%)

vpath %.c $(SRCDIR) $(TESTDIR)

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
	RMCMD=del /f
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(OBJDIR):
	mkdir $(OBJDIR)

test_container: $(TEST_CONTAINER_OBJS)
	$(CC) $^ -o test_container_runner
	./test_container_runner

test: test_container

clean:
	$(RMCMD) $(TARGET) test_container_runner

# cleanobj: clean
# 	$(RMCMD) $(OBJS)
cleanobj: clean
ifeq ($(OS), Windows_NT)
	del /f /q $(OBJDIR)\*.o 2>nul
	rmdir /s /q $(OBJDIR) 2>nul
else
	rm -f $(OBJS) $(TEST_CONTAINER_OBJS)
	rm -rf $(OBJDIR)
endif

cleanall: clean cleanobj

.PHONY: all clean test test_container
CC=gcc
CFLAGS=-O2 -Iinclude
TARGET=a.out

LIB_SRC=command-line_arguments.c container.c print_table.c csv.c sortings.c generation.c struct_publication.c comparators.c sort_data.c
LIB_OBJ=$(LIB_SRC:%.c=%.o)
LIB=libproject.dll

MAIN_SRC=main.c

TEST_CONTAINER_SRC=testing_container.c
TEST_CONTAINER_BIN=test_container_runner

TEST_STRUCT_PUBLICATION_SRC=testing_struct_publication.c
TEST_STRUCT_PUBLICATION_BIN=test_struct_publication_runner

TEST_COMMAND_LINE_ARGS_SRC=testing-command_line_arguments.c
TEST_COMMAND_LINE_ARGS_BIN=test_command-line_arguments_runner

SRCDIR=src
TESTDIR=tests
OBJDIR=build

LIB_OBJS=$(LIB_OBJ:%=$(OBJDIR)/%)

vpath %.c $(SRCDIR) $(TESTDIR)

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
	RMCMD=del /f
endif

all: lib $(TARGET)

lib: $(LIB_OBJS)
	$(CC) -shared -o libproject.dll $(LIB_OBJS) -Wl,--out-implib,libproject.dll.a -Wl,--export-all-symbols

$(TARGET): $(OBJDIR)/main.o $(LIB)
	$(CC) $< -L. -lproject -o $@

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(OBJDIR):
	mkdir $(OBJDIR)

test_container: $(OBJDIR)/testing_container.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_CONTAINER_BIN)
	./$(TEST_CONTAINER_BIN)

test_struct_publication: $(OBJDIR)/testing_struct_publication.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_STRUCT_PUBLICATION_BIN)
	./$(TEST_STRUCT_PUBLICATION_BIN)

test_command-line_arguments: $(OBJDIR)/testing_command-line_arguments.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_COMMAND_LINE_ARGS_BIN)
	./$(TEST_COMMAND_LINE_ARGS_BIN)

test: test_container test_struct_publication test_command-line_arguments

clean:
	$(RMCMD) $(TARGET) $(TEST_CONTAINER_BIN) $(TEST_STRUCT_PUBLICATION_BIN) $(TEST_COMMAND_LINE_ARGS_BIN) $(LIB)

cleanobj: clean
ifeq ($(OS), Windows_NT)
	del /f /q $(OBJDIR)\*.o 2>nul
	rmdir /s /q $(OBJDIR) 2>nul
else
	rm -f $(LIB_OBJS) $(OBJDIR)/main.o $(OBJDIR)/testing_*.o
	rm -rf $(OBJDIR)
endif

cleanall: clean cleanobj

.PHONY: all clean test test_container test_struct_publication test_command-line_arguments lib
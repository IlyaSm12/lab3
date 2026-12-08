CC=gcc
CFLAGS=-O2 -Iinclude
TARGET=a.out


LIB_SRC=command-line_arguments.c container.c print_table.c csv.c sortings.c generation.c struct_publication.c comparators.c sort_data.c container_VList.c cycle_sort_VList.c
LIB_OBJ=$(LIB_SRC:%.c=%.o)
LIB=libproject.dll

MAIN_SRC=main.c

TEST_CONTAINER_BIN=test_container_runner
TEST_STRUCT_PUBLICATION_BIN=test_struct_publication_runner
TEST_COMMAND_LINE_ARGS_BIN=test_command-line_arguments_runner
TEST_CSV_BIN=test_csv_runner
TEST_PRINT_TABLE_BIN=test_print_table_runner
TEST_GENERATION_BIN=test_generation_runner
TEST_COMPARATORS_BIN=test_comparators_runner
TEST_SORTINGS_BIN=test_sortings_runner
TEST_SORT_DATA_BIN=test_sort_data_runner

TEST_VLIST_BIN=test_container_VList_runner
TEST_CYCLE_SORT_VLIST_BIN=test_cycle_sort_VList_runner


BENCHMARK_SRC=benchmark\benchmark.c
BENCHMARK_BIN=benchmark\benchmark_runner
BENCHMARK_CSV=benchmark\benchmark_results.csv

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




$(OBJDIR)/benchmark.o: $(BENCHMARK_SRC) | $(OBJDIR)
	$(CC) -c $(CFLAGS) $< -o $@

benchmark: $(OBJDIR)/benchmark.o $(LIB)
	$(CC) $< -L. -lproject -lm -o $(BENCHMARK_BIN)
	benchmark\benchmark_runner > benchmark\benchmark_results.csv
	@echo "Бенчмарк завершен. Результаты в $(BENCHMARK_CSV)"
	@echo "Для анализа запустите: python3 benchmark/analyze.py $(BENCHMARK_CSV)"



test_container: $(OBJDIR)/testing_container.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_CONTAINER_BIN)
	./$(TEST_CONTAINER_BIN)

test_struct_publication: $(OBJDIR)/testing_struct_publication.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_STRUCT_PUBLICATION_BIN)
	./$(TEST_STRUCT_PUBLICATION_BIN)

test_command-line_arguments: $(OBJDIR)/testing_command-line_arguments.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_COMMAND_LINE_ARGS_BIN)
	./$(TEST_COMMAND_LINE_ARGS_BIN)

test_csv: $(OBJDIR)/testing_csv.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_CSV_BIN)
	./$(TEST_CSV_BIN)

test_print_table: $(OBJDIR)/testing_print_table.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_PRINT_TABLE_BIN)
	./$(TEST_PRINT_TABLE_BIN)
	
test_generation: $(OBJDIR)/testing_generation.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_GENERATION_BIN)
	./$(TEST_GENERATION_BIN)

test_comparators: $(OBJDIR)/testing_comparators.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_COMPARATORS_BIN)
	./$(TEST_COMPARATORS_BIN)

test_sortings: $(OBJDIR)/testing_sortings.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_SORTINGS_BIN)
	./$(TEST_SORTINGS_BIN)

test_sort_data: $(OBJDIR)/testing_sort_data.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_SORT_DATA_BIN)
	./$(TEST_SORT_DATA_BIN)



test_container_VList: $(OBJDIR)/testing_container_VList.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_VLIST_BIN)
	./$(TEST_VLIST_BIN)

test_cycle_sort_VList: $(OBJDIR)/testing_cycle_sort_VList.o $(LIB)
	$(CC) $< -L. -lproject -o $(TEST_CYCLE_SORT_VLIST_BIN)
	./$(TEST_CYCLE_SORT_VLIST_BIN)




test: test_container test_struct_publication test_command-line_arguments test_csv test_print_table test_generation test_comparators test_sortings test_sort_data test_container_VList test_cycle_sort_VList

clean:
	$(RMCMD) $(TARGET) $(TEST_CONTAINER_BIN) $(TEST_STRUCT_PUBLICATION_BIN) $(TEST_COMMAND_LINE_ARGS_BIN) $(TEST_CSV_BIN) $(TEST_PRINT_TABLE_BIN) $(TEST_GENERATION_BIN) $(TEST_COMPARATORS_BIN) $(TEST_SORTINGS_BIN) $(TEST_SORT_DATA_BIN) $(TEST_VLIST_BIN) $(TEST_CYCLE_SORT_VLIST_BIN) $(BENCHMARK_BIN) $(BENCHMARK_CSV) $(LIB)

cleanobj: clean
ifeq ($(OS), Windows_NT)
	del /f /q $(OBJDIR)\*.o 2>nul
	rmdir /s /q $(OBJDIR) 2>nul
else
	rm -f $(LIB_OBJS) $(OBJDIR)/main.o $(OBJDIR)/testing_*.o
	rm -rf $(OBJDIR)
endif

cleanall: clean cleanobj

.PHONY: all clean test test_container test_struct_publication test_command-line_arguments test_csv test_print_table test_generation test_comparators test_sortings test_sort_data test_container_VList test_cycle_sort_VList benchmark lib
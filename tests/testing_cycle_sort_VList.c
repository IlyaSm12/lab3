#include "test.h"
#include "cycle_sort_VList.h"
#include "comparators.h"
#include "struct_publication.h"



int main()
{
    printf("=== Cycle Sort VList Tests ===\n\n");

    

    printf("\nResults: %d/%d passed, %d failed\n", tests_passed, tests_run, tests_failed);

    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}
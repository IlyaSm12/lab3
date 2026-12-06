#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

#define TEST_BEGIN(name) \
    static void test_##name(void) { \
        const char *test_name = #name; \
        tests_run++; \
        printf("TEST: %s\n", test_name);

#define TEST_END \
        printf("  [PASS] %s\n\n", test_name); \
        tests_passed++; \
        return; \
    }

#define ASSERT(condition) \
    if (!(condition)) { \
        printf("  [FAIL] %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        tests_failed++; \
        return; \
    }

#define ASSERT_EQ(a, b) \
    if ((a) != (b)) { \
        printf("  [FAIL] %s:%d: %s != %s\n", __FILE__, __LINE__, #a, #b); \
        tests_failed++; \
        return; \
    }

#define ASSERT_STR_EQ(a, b) \
    if (strcmp((a), (b)) != 0) { \
        printf("  [FAIL] %s:%d: \"%s\" != \"%s\"\n", __FILE__, __LINE__, (a), (b)); \
        tests_failed++; \
        return; \
    }

#define RUN_TEST(name) test_##name()

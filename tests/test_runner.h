#ifndef K10D_TEST_RUNNER_H
#define K10D_TEST_RUNNER_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static int _k10d_tests_run = 0;
static int _k10d_tests_failed = 0;
static int _k10d_asserts_run = 0;
static int _k10d_cur_failed = 0;

/* Live allocation counter from host_runtime.c (detects leaks in every test) */
extern int k10d_host_live_allocs(void);
extern void k10d_host_reset_allocs(void);

#define ASSERT_TRUE(cond) do { \
    _k10d_asserts_run++; \
    if (!(cond)) { \
        fprintf(stderr, "  FAIL %s:%d: ASSERT_TRUE(%s)\n", __FILE__, __LINE__, #cond); \
        _k10d_cur_failed++; \
    } \
} while (0)

#define ASSERT_EQ_U32(actual, expected) do { \
    uint32_t _a = (uint32_t)(actual); \
    uint32_t _e = (uint32_t)(expected); \
    _k10d_asserts_run++; \
    if (_a != _e) { \
        fprintf(stderr, "  FAIL %s:%d: %s == 0x%x (%u), expected 0x%x (%u)\n", \
                __FILE__, __LINE__, #actual, _a, _a, _e, _e); \
        _k10d_cur_failed++; \
    } \
} while (0)

#define ASSERT_EQ_I32(actual, expected) do { \
    int32_t _a = (int32_t)(actual); \
    int32_t _e = (int32_t)(expected); \
    _k10d_asserts_run++; \
    if (_a != _e) { \
        fprintf(stderr, "  FAIL %s:%d: %s == %d, expected %d\n", \
                __FILE__, __LINE__, #actual, _a, _e); \
        _k10d_cur_failed++; \
    } \
} while (0)

#define ASSERT_MEM_EQ(actual, expected, len) do { \
    _k10d_asserts_run++; \
    if (memcmp((actual), (expected), (len)) != 0) { \
        fprintf(stderr, "  FAIL %s:%d: memcmp(%s, %s, %u) != 0\n", \
                __FILE__, __LINE__, #actual, #expected, (unsigned)(len)); \
        _k10d_cur_failed++; \
    } \
} while (0)

#define RUN_TEST(fn) do { \
    int _before_allocs = k10d_host_live_allocs(); \
    _k10d_cur_failed = 0; \
    _k10d_tests_run++; \
    fn(); \
    if (k10d_host_live_allocs() != _before_allocs) { \
        fprintf(stderr, "  FAIL %s: memory leak (%d live allocs delta)\n", \
                #fn, k10d_host_live_allocs() - _before_allocs); \
        _k10d_cur_failed++; \
    } \
    if (_k10d_cur_failed == 0) { \
        printf("  PASS %s\n", #fn); \
    } else { \
        fprintf(stderr, "  FAIL %s (%d assertion failure(s))\n", #fn, _k10d_cur_failed); \
        _k10d_tests_failed++; \
    } \
} while (0)

#define TEST_SUITE_SUMMARY(suite_name) do { \
    printf("[%s] %d/%d tests passed (%d assertions)\n", \
           (suite_name), _k10d_tests_run - _k10d_tests_failed, \
           _k10d_tests_run, _k10d_asserts_run); \
    return _k10d_tests_failed ? 1 : 0; \
} while (0)

#endif /* K10D_TEST_RUNNER_H */

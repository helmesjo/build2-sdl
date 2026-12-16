// HAVE___SYNC_LOCK_TEST_AND_SET

#undef HAVE___SYNC_LOCK_TEST_AND_SET

// NOTE: keep consistent with HAVE___SYNC_BOOL_COMPARE_AND_SWAP.

/* Check for the __sync_lock_test_and_set() function.
 * __sync_lock_test_and_set() is a GCC/Clang builtin that atomically stores a
 * value and returns the previous one (with acquire semantics).
 *
 * Available on Linux/glibc, Mac OS, and Windows including MinGW when compiling
 * with GCC 4.1 or later or with Clang (including clang-cl). Not available with
 * MSVC.
 */
#if defined(__clang__) || \
    (defined(__GNUC__) && \
     (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 1)))
#  define HAVE___SYNC_LOCK_TEST_AND_SET 1
#endif

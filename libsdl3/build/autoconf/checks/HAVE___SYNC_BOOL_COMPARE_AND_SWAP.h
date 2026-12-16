// HAVE___SYNC_BOOL_COMPARE_AND_SWAP

#undef HAVE___SYNC_BOOL_COMPARE_AND_SWAP

// NOTE: keep consistent with HAVE___SYNC_LOCK_TEST_AND_SET.

/* Check for the __sync_bool_compare_and_swap() function.
 * __sync_bool_compare_and_swap() is a GCC/Clang builtin that atomically
 * compares and swaps a value and reports whether the swap took place.
 *
 * Available on Linux/glibc, Mac OS, and Windows including MinGW when compiling
 * with GCC 4.1 or later or with Clang (including clang-cl). Not available with
 * MSVC.
 */
#if defined(__clang__) || \
    (defined(__GNUC__) && \
     (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 1)))
#  define HAVE___SYNC_BOOL_COMPARE_AND_SWAP 1
#endif

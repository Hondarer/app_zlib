/* 可変長 API は通常の関数 API 表と分けて管理する。 */
#ifndef MOCK_VARIADIC
    #error MOCK_VARIADIC must be defined
#endif

/* API 表は 1 行に 1 つの API を並べる表のため、clang-format の折り返しの対象から外す。 */
/* clang-format off */
MOCK_VARIADIC(int, gzprintf, zlib_app_gzprintf, (gzFile file, const char *format), (file, format), (const char *caller_file, int caller_line, const char *caller_function, gzFile file, const char *format, va_list args), (caller_file, caller_line, caller_function, file, format, args))

/* clang-format on */

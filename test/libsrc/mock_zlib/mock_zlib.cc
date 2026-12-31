#define MOCK_ZLIB_DISABLE_CALLER_INJECTION
#include <mock_zlib.h>
#undef MOCK_ZLIB_DISABLE_CALLER_INJECTION

#include <mock_trace.h>

Mock_zlib *mock_zlib_instance = nullptr;

#ifndef _WIN32
    #define MOCK_ZLIB_IMPL(return_type, name, ...) MOCK_WEAK_IMPL(return_type, name, __VA_ARGS__)
#else
    #define MOCK_ZLIB_IMPL(return_type, name, ...) extern "C" return_type ZEXPORT name(__VA_ARGS__)
#endif

#define MOCK_ZLIB_EXPAND(...) __VA_ARGS__

#define MOCK_ZLIB_RET(return_type, original_name, api_name, parameters, arguments, mock_parameters, mock_arguments, \
                      matchers) \
    return_type delegate_real_##api_name mock_parameters \
    { \
        (void)caller_file; \
        (void)caller_line; \
        (void)caller_function; \
        static auto real_fn = \
            reinterpret_cast<decltype(&api_name)>(resolveSharedSymbolOrExit(kLibZlibName, #api_name)); \
        return real_fn arguments; \
    } \
    MOCK_ZLIB_IMPL(return_type, api_name, MOCK_ZLIB_EXPAND parameters) \
    { \
        const char *caller_file = "<unknown>"; \
        const int caller_line = 0; \
        const char *caller_function = "<unknown>"; \
        return mock_##api_name mock_arguments; \
    } \
    extern "C" return_type mock_##api_name mock_parameters \
    { \
        const testfw::MockTrace trace = testfw::MockTraceFunction(#api_name).withCaller mock_arguments; \
        return_type return_value; \
        if (auto mock_call = TESTFW_MOCK_ACQUIRE(mock_zlib_instance); mock_call) \
            return_value = mock_call->api_name mock_arguments; \
        else \
            return_value = delegate_real_##api_name mock_arguments; \
        trace.finish(return_value); \
        return return_value; \
    }

#define MOCK_ZLIB_VOID(return_type, original_name, api_name, parameters, arguments, mock_parameters, mock_arguments, \
                       matchers) \
    return_type delegate_real_##api_name mock_parameters \
    { \
        (void)caller_file; \
        (void)caller_line; \
        (void)caller_function; \
        static auto real_fn = \
            reinterpret_cast<decltype(&api_name)>(resolveSharedSymbolOrExit(kLibZlibName, #api_name)); \
        real_fn arguments; \
    } \
    MOCK_ZLIB_IMPL(return_type, api_name, MOCK_ZLIB_EXPAND parameters) \
    { \
        const char *caller_file = "<unknown>"; \
        const int caller_line = 0; \
        const char *caller_function = "<unknown>"; \
        mock_##api_name mock_arguments; \
    } \
    extern "C" return_type mock_##api_name mock_parameters \
    { \
        const testfw::MockTrace trace = testfw::MockTraceFunction(#api_name).withCaller mock_arguments; \
        if (auto mock_call = TESTFW_MOCK_ACQUIRE(mock_zlib_instance); mock_call) \
            mock_call->api_name mock_arguments; \
        else \
            delegate_real_##api_name mock_arguments; \
        trace.finish(); \
    }

#include <mock_zlib_api_table.h>

#undef MOCK_ZLIB_VOID
#undef MOCK_ZLIB_RET
#undef MOCK_ZLIB_EXPAND
#undef MOCK_ZLIB_IMPL

Mock_zlib::Mock_zlib()
{
#define MOCK_ZLIB_RET(return_type, original_name, api_name, parameters, arguments, mock_parameters, mock_arguments, \
                      matchers) \
    ON_CALL(*this, api_name matchers).WillByDefault(delegate_real_##api_name);
#define MOCK_ZLIB_VOID(return_type, original_name, api_name, parameters, arguments, mock_parameters, mock_arguments, \
                       matchers) \
    ON_CALL(*this, api_name matchers).WillByDefault(delegate_real_##api_name);
#include <mock_zlib_api_table.h>
#undef MOCK_ZLIB_VOID
#undef MOCK_ZLIB_RET

    TESTFW_REGISTER_MOCK_INSTANCE(mock_zlib_instance);
}

Mock_zlib::~Mock_zlib()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(mock_zlib_instance);
}

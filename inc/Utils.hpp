#ifndef UTILS_HPP
#define UTILS_HPP
#include <SDL_assert.h>
#include <cstdlib>
#include <iostream>

#define FILE __FILE__
#define LINE __LINE__

struct AssertionCTX
{
    const char *file;
    const int line;
    const char *msg;
};

#define assert_always(condition, msg)                                                              \
    do                                                                                             \
    {                                                                                              \
        if (!(condition)) assertKill(AssertionCTX {FILE, LINE, msg});                              \
    } while (0)

#define assert_never(condition, msg)                                                               \
    do                                                                                             \
    {                                                                                              \
        (void)sizeof((msg));                                                                       \
        (void)sizeof((condition));                                                                 \
    } while (0)

#ifdef NDEBUG
# define assert_debug(condition, msg) assert_never(condition, msg)
#else
# define assert_debug(condition, msg) assert_always(condition, msg)
#endif

[[noreturn]] static inline void assertKill(AssertionCTX ctx)
{
    std::cerr << "\033[1m" << ctx.file << ':' << ctx.line << ": \033[22;31merror:\033[0m "
              << ctx.msg << std::endl;
    exit(128); // whatever
}

#define unreachable() assert_always(false, "THIS IS UNREACHABLE")

#define todo(msg) assert_debug(false, ("Todo: " msg))
#endif

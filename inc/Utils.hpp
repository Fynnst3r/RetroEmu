#include <cassert>

#define unreachable() assert(false && "THIS IS UNREACHABLE")

# define todo(msg) assert(false && ("Todo: " msg))

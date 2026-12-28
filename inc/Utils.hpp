#include <cassert>

#define unreachable() assert(false && __FILE__ ": Encountered unreachable")

# define todo(msg) assert(false && ("Todo in " __FILE__ ": " msg))

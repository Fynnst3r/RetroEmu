#include <cassert>

#define unreachable() assert(false && __FILE__ ": Encountered unreachable")

#ifdef NDEBUG
# define todo(msg) (void)(msg)
#else
# define todo(msg) assert(false && ("Todo in " __FILE__ ": " msg))
#endif

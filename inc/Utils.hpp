# ifdef FAIL_ON_TODO
#define todo(msg) assert(false && "Todo: " msg)
#else
    #define todo(msg) (void)"Todo: " msg
#endif
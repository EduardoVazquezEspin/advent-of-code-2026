#define assert(boolean) if(!boolean) return 1

#define test(func, funcname) if(func()) {        \
        printf("Error in test '%s'\n", funcname); \
        return 1;                       \
    }  

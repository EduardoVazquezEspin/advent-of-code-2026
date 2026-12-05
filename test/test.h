#define assert(boolean) if(!(boolean)) return 1

#define test(func, funcname) \
    if(!func()){        \
        printf("\033[32m OK     %s\033[0m\n", funcname);  \
    }else{ \
        printf("\033[31mNOK     %s\033[0m\n", funcname); \
    }

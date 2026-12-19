#ifdef DEBUG //Compile with -DDEBUG to get flooded with messages from every stubbed syscall
#include <stdio.h>
#else
#define printf(...) ((void)0)
#endif

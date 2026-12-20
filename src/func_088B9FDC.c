#include "game/funcs.h"
typedef struct P { int d[0x1E0 / 4]; } P;
void func_088B9FDC(void *l, char *name, P *src)
{
    if (src) {
        P *p = Layout_FindPartPtr(l, name);
        if (p)
            *p = *src;
    }
}

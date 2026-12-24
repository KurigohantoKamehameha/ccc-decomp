#include "game/file_funcs.h"
#include "game/file_globals.h"

typedef int (*Fn)(int);

int File_PickHeap(int a, int b)
{
    if (a == -1) {
        a = 3;
        if ((*(Fn *)&D_08A29A08))
            a = (*(Fn *)&D_08A29A08)(b);
    }
    return a;
}

extern "C" {
#include "game/save.h"
typedef struct Cfg { int v[7]; } Cfg;

int func_08806AF4(int id)
{
    if (id == -1) return -1;
    if (g_Save.lang == 1 && ((id >> 16) & 0xFFFF)) return (id >> 16) & 0xFFFF;
    return id & 0xFFFF;
}

}

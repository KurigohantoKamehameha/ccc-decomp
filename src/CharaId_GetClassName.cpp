#include "game/chara_id_funcs.h"

struct S1 {
    int names[1];
};

extern "C" S1 g_ServantClassNames;

int CharaId_GetClassName(int arg0)
{
    int result = CharaId_GetClass(arg0);
    if (result == -1) {
        return 0;
    }
    return g_ServantClassNames.names[result];
}

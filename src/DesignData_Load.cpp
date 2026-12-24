#include "game/design_parts.h"
#include "game/design_data_funcs.h"
#include "game/file_funcs.h"

struct E32 {
    int w[8];
};

struct E96 {
    int w[24];
};

struct Mdl {
    int f0;
    int n4;
    int n8;
    int nC;
    E32 *e10;
    DesignPart *e14;
    E96 *e18;
    int f1C;
};

void *DesignData_Load(char *src)
{
    Mdl *m = (Mdl *)File_Load(src, 0, 0, -1, 0, 0);
    if (!m)
        return 0;
    m->e10 = (E32 *)(m + 1);
    m->e14 = (DesignPart *)(m->e10 + m->n4);
    m->e18 = (E96 *)(m->e14 + m->n8);
    return m;
}

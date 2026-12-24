#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"

struct Groups;
extern "C" {
extern char *g_InfoMatrixTabParts[6];
extern const int g_InfoMatrixRuleIds[27];
extern const int D_089B6EF0[6];
extern const int D_089B6F08[6];
extern const int D_089B6F20[4];
}

inline bool Any(Groups *g, const int *t, int n, int idx)
{
    for (int i = 0; i < n; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)g, t[i], idx))
            return true;
    return false;
}

void InfoMatrix_GetTabNames(void *groups, int idx, int kind, char **n0, bool *b0, char **n1, bool *b1, char **n2, bool *b2)
{
    unsigned int i;
    bool all = false;
    for (i = 0; i < 27; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixRuleIds[i], idx)) {
            all = true;
            break;
        }
    bool a = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), D_089B6EF0[i], idx)) {
            a = true;
            break;
        }
    bool b = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), D_089B6F08[i], idx)) {
            b = true;
            break;
        }
    bool c = false;
    for (i = 0; i < 4; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), D_089B6F20[i], idx)) {
            c = true;
            break;
        }
    switch (kind) {
    case 0:
        char *n[3] = {g_InfoMatrixTabParts[3], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *n0 = n[0];
        *b0 = a;
        *n1 = n[1];
        *b1 = b;
        *n2 = n[2];
        *b2 = c;
        break;
    case 1: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *b0 = all;
        *n0 = n[0];
        *b1 = b;
        *n1 = n[1];
        *b2 = c;
        *n2 = n[2];
        break;
    }
    case 2: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[5]};
        *b0 = all;
        *n0 = n[0];
        *b1 = a;
        *n1 = n[1];
        *b2 = c;
        *n2 = n[2];
        break;
    }
    case 3: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[2]};
        *b0 = all;
        *n0 = n[0];
        *b1 = a;
        *n1 = n[1];
        *b2 = b;
        *n2 = n[2];
        break;
    }
    }
}

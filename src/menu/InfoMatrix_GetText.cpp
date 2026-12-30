#include "game/info_matrix_funcs.h"
#include "game/info_matrix.h"

inline int Id(const InfoMatrixParams *self)
{
    const InfoMatrixParams *infoMatrixParams = self;
    return infoMatrixParams->chara;
}

extern "C" char *InfoMatrix_GetText(InfoMatrix *matrix, int i, int n, int m)
{
    switch (n) {
    case 1:
        char **p = ((char **)&matrix->texts);
        if (!p)
            return 0;
        if (m == 0) {
            int id = Id(&(*(InfoMatrixParams *)&matrix->params));
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 6, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 7, id);
            if (a)
                return p[i] + 0x6004;
            else if (b)
                return p[i] + 0x7804;
        }
        if (m == 1)
            return p[i] + 0x4;
        if (m == 2)
            return p[i] + 0x3004;
        return 0;
    case 2: {
        char **p = ((char **)&matrix->texts);
        if (!p)
            return 0;
        int id = Id(&(*(InfoMatrixParams *)&matrix->params));
        if (m == 0) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 21, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 22, id);
            if (a)
                return p[i] + 0x9004;
            else if (b)
                return p[i] + 0xA804;
        }
        if (m == 1) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 23, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 24, id);
            if (a)
                return p[i] + 0xC004;
            else if (b)
                return p[i] + 0xD804;
        }
        if (m == 2) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 25, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 26, id);
            if (a)
                return p[i] + 0xF004;
            else if (b)
                return p[i] + 0x10804;
        }
        return 0;
    }
    case 3: {
        char **p = ((char **)&matrix->texts);
        if (!p)
            return 0;
        int id = Id(&(*(InfoMatrixParams *)&matrix->params));
        if (m == 0) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 12, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 13, id);
            if (a)
                return p[i] + 0x12004;
            else if (b)
                return p[i] + 0x13804;
        }
        if (m == 1) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 14, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)((char *)&matrix->rules), 15, id);
            if (a)
                return p[i] + 0x15004;
            else if (b)
                return p[i] + 0x16804;
        }
        return 0;
    }
    }
    return 0;
}

#include "game/info_matrix.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"

struct HH {
    int sub, id;
    InfoMatrix *s;

    HH(InfoMatrix *a, int b, int c) : sub(c), id(b), s(a) {}
};

inline int Same(int v)
{
    int k = v;
    if (k != v)
        k = 0;
    return k;
}

int InfoMatrix_GetIdEntryState(InfoMatrix *matrix, int id, int sub)
{
    HH h(matrix, id, sub);
    int idx = InfoMatPop_GetIndex(id);
    id = h.id;
    int k2 = Same(h.sub);
    matrix = h.s;
    if (idx < 0)
        return 0x30;
    switch (id) {
    case 0x24:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 0;
            else
                return 1;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 2;
            else
                return 3;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 4;
            else
                return 5;
        }
    case 0x22:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 6;
            else
                return 7;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 8;
            else
                return 9;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 10;
            else
                return 11;
        }
    case 0x29:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 12;
            else
                return 13;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 14;
            else
                return 15;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 16;
            else
                return 17;
        }
    case 0x25:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 18;
            else
                return 19;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 20;
            else
                return 21;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 22;
            else
                return 23;
        }
    case 0x23:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 24;
            else
                return 25;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 26;
            else
                return 27;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 28;
            else
                return 29;
        }
    case 0x27:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 30;
            else
                return 31;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 32;
            else
                return 33;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 34;
            else
                return 35;
        }
    case 0xE:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 36;
            else
                return 37;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 38;
            else
                return 39;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 40;
            else
                return 41;
        }
    case 0x14:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 42;
            else
                return 43;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 44;
            else
                return 45;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 46;
            else
                return 47;
        }
    }
    return 0x30;
}

#include "game/save.h"

extern "C" {
extern char s_rin[1], s_ran[1], s_psl[1], s_zin[1], s_eli[1], s_mll_2[1], s_ner[1], s_emi[1], s_tam[1], s_gil[1],
    s_ksk[1], s_kia[1];
int Sg_IsUnlocked(int, int, int, int);

char *Sg_GetCharaCode(int a, int k, int c, int d)
{
    char *r;
    if (!Sg_IsUnlocked(a, k, c, d))
        return 0;
    r = 0;
    switch (k) {
    case 8:
        r = s_kia;
        break;
    case 7:
        r = s_ksk;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case 0x11:
            r = s_ner;
            break;
        case 0x12:
            r = s_emi;
            break;
        case 0x13:
            r = s_tam;
            break;
        case 0x14:
            r = s_gil;
            break;
        }
        break;
    case 5:
        r = s_mll_2;
        break;
    case 4:
        r = s_eli;
        break;
    case 3:
        r = s_zin;
        break;
    case 2:
        r = s_psl;
        break;
    case 1:
        r = s_ran;
        break;
    case 0:
        r = s_rin;
        break;
    }
    return r;
}
}

#include "game/save.h"
#include "game/sg_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern char s_rin[1], s_ran[1], s_psl[1], s_zin[1], s_eli[1], s_mll_2[1], s_ner[1], s_emi[1], s_tam[1], s_gil[1],
    s_ksk[1], s_kia[1];

char *Sg_GetCharaCode(int a, int k)
{
    char *r;
    if (!Sg_IsUnlocked(a, k))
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
        case CHARA_SABER:
            r = s_ner;
            break;
        case CHARA_ARCHER:
            r = s_emi;
            break;
        case CHARA_CASTER:
            r = s_tam;
            break;
        case CHARA_GILGAMESH:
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

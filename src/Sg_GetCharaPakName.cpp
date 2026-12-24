#include "game/save.h"
#include "game/chara_ids.h"
struct Sg;

extern "C" {
extern char s_pack_sg_chr_kia[1];
extern char s_pack_sg_chr_ksk[1];
extern char s_pack_sg_chr_ner[1];
extern char s_pack_sg_chr_emi[1];
extern char s_pack_sg_chr_tam[1];
extern char s_pack_sg_chr_gil[1];
extern char s_pack_sg_chr_mll[1];
extern char s_pack_sg_chr_eli[1];
extern char s_pack_sg_chr_zin[1];
extern char s_pack_sg_chr_psl[1];
extern char s_pack_sg_chr_ran[1];
extern char s_pack_sg_chr_rin[1];
struct MenuState;
extern int Sg_IsUnlocked(struct MenuState *menu, int entry);

char *Sg_GetCharaPakName(Sg *menu, int entry)
{
    if (Sg_IsUnlocked((MenuState *)menu, entry) != 0) {
        switch (entry) {
        case 8:
            return s_pack_sg_chr_kia;
        case 7:
            return s_pack_sg_chr_ksk;
        case 6:
            switch (g_Save.chosenServantId) {
            case CHARA_SABER:
                return s_pack_sg_chr_ner;
            case CHARA_ARCHER:
                return s_pack_sg_chr_emi;
            case CHARA_CASTER:
                return s_pack_sg_chr_tam;
            case CHARA_GILGAMESH:
                return s_pack_sg_chr_gil;
            }
            break;
        case 5:
            return s_pack_sg_chr_mll;
        case 4:
            return s_pack_sg_chr_eli;
        case 3:
            return s_pack_sg_chr_zin;
        case 2:
            return s_pack_sg_chr_psl;
        case 1:
            return s_pack_sg_chr_ran;
        case 0:
            return s_pack_sg_chr_rin;
        }
    }
    return 0;
}
}

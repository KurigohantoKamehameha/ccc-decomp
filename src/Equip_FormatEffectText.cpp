#include "game/item_param.h"

extern "C" {

extern char g_EquipEffectText[0x100];
extern char g_EquipEffectDigits[8];
extern char g_EquipEffectWideDigits[8];
extern const char s_fmt_02d_4[1], s_fmt_03d[1], D_089BB90C[1];
extern short *g_FullWidthDigits;
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
int Number_CountDigits(int);
void memmove(char *, const short *, unsigned int);
const char *ChaData_Text3(int);
const char *ChaData_Text4(int);

void Equip_FormatEffectText(EquipParam *equipParam, char **number, const char **a, const char **b)
{
    if (equipParam) {
        int n = equipParam->maxMp;
        memset(g_EquipEffectText, 0, 0x100);
        memset(g_EquipEffectDigits, 0, 8);
        memset(g_EquipEffectWideDigits, 0, 8);
        if (Number_CountDigits(n) == 2) {
            sprintf(g_EquipEffectDigits, s_fmt_02d_4, n);
            g_EquipEffectDigits[0] -= '0';
            g_EquipEffectDigits[1] -= '0';
            const short *d0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *d1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            memmove(g_EquipEffectWideDigits, d0, 2);
            memmove(g_EquipEffectWideDigits + 2, d1, 2);
        } else {
            sprintf(g_EquipEffectDigits, s_fmt_03d, n);
            g_EquipEffectDigits[0] -= '0';
            g_EquipEffectDigits[1] -= '0';
            g_EquipEffectDigits[2] -= '0';
            const short *d0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *d1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            const short *d2 = &g_FullWidthDigits[g_EquipEffectDigits[2]];
            memmove(g_EquipEffectWideDigits, d0, 2);
            memmove(g_EquipEffectWideDigits + 2, d1, 2);
            memmove(g_EquipEffectWideDigits + 4, d2, 2);
        }
        sprintf(g_EquipEffectText, D_089BB90C, g_EquipEffectWideDigits);
        *number = g_EquipEffectText;
        *a = ChaData_Text3(equipParam->skill2);
        *b = ChaData_Text4(equipParam->skill2);
    }
}
}

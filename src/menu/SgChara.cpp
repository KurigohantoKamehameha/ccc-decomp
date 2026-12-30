#include "game/sg_funcs.h"
#include "game/libc_funcs.h"
#include "game/sg_chara_funcs.h"

extern "C" {
extern char g_SgCharaDatPath[];
extern char g_SgCharaMobPath[];
extern char g_SgCharaTxbPath[];
extern char g_SgCharaBinPath[];
extern char g_SgCharaText1Path[];
extern char g_SgCharaText2Path[];
extern char g_SgCharaText3Path[];
extern char g_SgCharaText4Path[];
extern char g_SgCharaTextExPath[];
extern char s_fmt_s_s_s_s[], s_interface_sg_2[], s_sg[], s_dat[], s_s_smot_s_s[], s_mob[], s_txb[], s_bin_2[],
    s_s_s_s_text1_s[], s_s_s_s_text2_s[], s_s_s_s_text3_s[], s_s_s_s_text4_s[], s_ssg_kia_textEx_bin[];
}

void *SgChara_MakeDatPath(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaDatPath), 0, 0x80);
    sprintf(
        (char *)(&g_SgCharaDatPath), (const char *)(&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_dat));
    return (&g_SgCharaDatPath);
}

void *SgChara_MakeMobPath(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaMobPath), 0, 0x80);
    sprintf((char *)(&g_SgCharaMobPath), (const char *)(&s_s_smot_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_mob));
    return (&g_SgCharaMobPath);
}

void *SgChara_MakeTxbPath(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaTxbPath), 0, 0x80);
    sprintf(
        (char *)(&g_SgCharaTxbPath), (const char *)(&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_txb));
    return (&g_SgCharaTxbPath);
}

void *SgChara_MakeBinPath(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaBinPath), 0, 0x80);
    sprintf(
        (char *)(&g_SgCharaBinPath), (const char *)(&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_bin_2));
    return (&g_SgCharaBinPath);
}

void *SgChara_MakeText1Path(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaText1Path), 0, 0x80);
    sprintf((char *)(&g_SgCharaText1Path), (const char *)(&s_s_s_s_text1_s), (&s_interface_sg_2), (&s_sg), result,
        (&s_bin_2));
    return (&g_SgCharaText1Path);
}

void *SgChara_MakeText2Path(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaText2Path), 0, 0x80);
    sprintf((char *)(&g_SgCharaText2Path), (const char *)(&s_s_s_s_text2_s), (&s_interface_sg_2), (&s_sg), result,
        (&s_bin_2));
    return (&g_SgCharaText2Path);
}

void *SgChara_MakeText3Path(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaText3Path), 0, 0x80);
    sprintf((char *)(&g_SgCharaText3Path), (const char *)(&s_s_s_s_text3_s), (&s_interface_sg_2), (&s_sg), result,
        (&s_bin_2));
    return (&g_SgCharaText3Path);
}

void *SgChara_MakeText4Path(Sg *sg, int arg1)
{
    char *result = Sg_GetCharaCode((int)sg, arg1);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaText4Path), 0, 0x80);
    sprintf((char *)(&g_SgCharaText4Path), (const char *)(&s_s_s_s_text4_s), (&s_interface_sg_2), (&s_sg), result,
        (&s_bin_2));
    return (&g_SgCharaText4Path);
}

void *SgChara_MakeTextExPath(Sg *sg, int p1)
{
    if (p1 != 8) {
        return 0;
    }
    memset((&g_SgCharaTextExPath), 0, 0x80);
    sprintf((char *)(&g_SgCharaTextExPath), (const char *)(&s_ssg_kia_textEx_bin), (&s_interface_sg_2));
    return (&g_SgCharaTextExPath);
}

struct Sg;
extern "C" char g_SgCharaTxbPath[];
extern "C" char s_fmt_s_s_s_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_txb[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void *, int, int);
extern "C" int sprintf(void *, void *, void *, void *, int, void *);

extern "C" void *SgChara_MakeTxbPath(Sg *sg, int arg1)
{
    int result = Sg_GetCharaCode();
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaTxbPath), 0, 0x80);
    sprintf((&g_SgCharaTxbPath), (&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_txb));
    return (&g_SgCharaTxbPath);
}

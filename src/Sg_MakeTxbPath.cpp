struct Osioki;
struct S1 {
    char pad0[0x324];
    int charaId;
};

extern "C" char g_SgTxbPath[];
extern "C" char s_ssg_s_txb[];
extern "C" char s_interface_sg[];
extern "C" int Osioki_GetCharaCode(S1 *, int);
extern "C" int memset(void *, int, int);
extern "C" int sprintf(void *, void *, void *, int);

extern "C" void *Sg_MakeTxbPath(Osioki *osioki, int arg1)
{
    S1 *sg = (S1 *)osioki;
    int result = Osioki_GetCharaCode(sg, sg->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgTxbPath), 0, 0x40);
    sprintf((&g_SgTxbPath), (&s_ssg_s_txb), (&s_interface_sg), result);
    return (&g_SgTxbPath);
}

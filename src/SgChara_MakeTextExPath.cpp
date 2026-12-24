struct Sg;
extern "C" char g_SgCharaTextExPath[];
extern "C" char s_ssg_kia_textEx_bin[];
extern "C" char s_interface_sg_2[];
extern "C" int memset(void *, int, int);
extern "C" int sprintf(void *, void *, void *);

extern "C" void *SgChara_MakeTextExPath(Sg *sg, int p1)
{
    if (p1 != 8) {
        return 0;
    }
    memset((&g_SgCharaTextExPath), 0, 0x80);
    sprintf((&g_SgCharaTextExPath), (&s_ssg_kia_textEx_bin), (&s_interface_sg_2));
    return (&g_SgCharaTextExPath);
}

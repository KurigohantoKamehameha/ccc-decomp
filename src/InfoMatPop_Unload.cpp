extern "C" char g_InfoMatPopText[];
extern "C" int FileRef_Free(void *);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);

extern "C" int InfoMatPop_Unload(void)
{
    FileRef_Free((&g_InfoMatPopText));
    TexBank_Free(0x139);
    ResTable_Remove(0x412);
    int result = LayoutRes_Unload(0x412);
    return result;
}

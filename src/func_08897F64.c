extern void *g_Sound;
extern char D_089B8AC8[1];
extern int D_08B65518[2];
extern int File_Free();
extern int LayoutRes_Unload();
extern int Layout_Release();
extern int Sound_FreeBank();
extern int TexBank_Free();
extern int FileRef_Free();
extern int FileBuf_Release();
extern int ResTable_Remove();
extern int func_089564D0();
extern int func_0895668C();
extern int func_089A2B48();

void func_08897F64(int screen)

{

    Layout_Release((void *)(screen + 0x50));
    Layout_Release((void *)(screen + 0x110));
    Layout_Release((void *)(screen + 0xb0));
    Layout_Release((void *)(screen + 0x170));
    Layout_Release((void *)(screen + 0x1d0));
    Layout_Release((void *)(screen + 0x230));
    Layout_Release((void *)(screen + 0x290));
    if (*(void **)(screen + 0x920)) {
        func_0895668C(*(void **)(screen + 0x920));
        File_Free(*(void **)(screen + 0x920));
        *(void **)(screen + 0x920) = 0;
    }
    if (*(unsigned char *)(screen + 0x930))
        func_089564D0();
    Sound_FreeBank(g_Sound, 0xe);
    FileBuf_Release((void *)(screen + 0x2f0));
    FileRef_Free(D_08B65518);
    TexBank_Free(0x265);
    TexBank_Free(0x295);
    TexBank_Free(0x294);
    ResTable_Remove(0x42c);
    ResTable_Remove(0x433);
    LayoutRes_Unload(0x42c);
    LayoutRes_Unload(0x436);
    LayoutRes_Unload(0x437);
    LayoutRes_Unload(0x435);
    LayoutRes_Unload(0x434);
    LayoutRes_Unload(0x433);
    LayoutRes_Unload(0x432);
    D_08B65518[0] = 0;
    D_08B65518[1] = 0;
    func_089A2B48((void *)(screen + 0x2fc), D_089B8AC8, '\0');
}

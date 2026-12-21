struct Res { int f0, f4, f8, fC, f10, f14; int ids[5]; int slots[5]; };
struct Screen { char p0[0x50]; char a[0x60], b[0x60], c[0x120]; char seq[0xE0]; char label[0x3390]; char l2[0x10], l3[0x10], l1[0x10], l0[0x10]; };
extern "C" {
extern Res D_08B65540;
extern const char D_089B9220[1];
void func_0889CBF8(void *); void func_089A32F8(void *); void Layout_Release(void *); void File_Free(int); void FileRef_Free(void *);
void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); void func_089A3080(void *, const char *, int);
void func_0889DB74(Screen *s)
{
    func_0889CBF8(s->label);
    func_089A32F8(s->l0);
    func_089A32F8(s->l1);
    func_089A32F8(s->l2);
    func_089A32F8(s->l3);
    Layout_Release(s->c);
    Layout_Release(s->b);
    Layout_Release(s->a);
    File_Free(D_08B65540.f8);
    FileRef_Free(&D_08B65540);
    D_08B65540.f0 = 0;
    D_08B65540.f4 = 0;
    D_08B65540.f8 = 0;
    D_08B65540.fC = 0;
    D_08B65540.f10 = 0;
    D_08B65540.f14 = 0;
    for (unsigned int i = 0; i < 5; i++)
        D_08B65540.ids[i] = 0;
    for (unsigned int i = 0; i < 5; i++)
        D_08B65540.slots[i] = 0;
    TexBank_Free(0x258);
    ResTable_Remove(0x42D);
    ResTable_Remove(0x42B);
    ResTable_Remove(0x42A);
    ResTable_Remove(0x429);
    LayoutRes_Unload(0x42D);
    LayoutRes_Unload(0x42B);
    LayoutRes_Unload(0x42A);
    LayoutRes_Unload(0x429);
    func_089A3080(s->seq, D_089B9220, 0);
}
}

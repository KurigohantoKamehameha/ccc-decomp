struct S1;
struct S2;

struct S1 {
    char pad0[0x48];
    S2 *saveDialog;
};

struct S2 {
    char pad0[0x48];
    int f48;
};

extern "C" S1 *g_SystemDialog;
extern "C" char g_Save[];
extern "C" char D_67410[];
extern "C" int memcpy(void *, int, void *);
extern "C" int Save_ApplyLoaded();

extern "C" void Save_LoadFromDialog(void)
{
    memcpy((&g_Save), (g_SystemDialog->saveDialog->f48 + 8), (&D_67410));
    Save_ApplyLoaded();
    return;
}

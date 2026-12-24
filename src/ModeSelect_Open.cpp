extern "C" int g_ModeSelect;
extern "C" int Mem_New(int);
extern "C" int ModeSelect_Ctor(int);

extern "C" void ModeSelect_Open(void)
{
    if (g_ModeSelect != 0) {
        return;
    }
    int result = Mem_New(0x200);
    if (result == 0) {
        return;
    }
    ModeSelect_Ctor(result);
}

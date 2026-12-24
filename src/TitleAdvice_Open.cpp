extern "C" int g_TitleAdvice;
extern "C" int Mem_New(int);
extern "C" int TitleAdvice_Ctor(int);

extern "C" void TitleAdvice_Open(void)
{
    if (g_TitleAdvice != 0) {
        return;
    }
    int result = Mem_New(0x58);
    if (result == 0) {
        return;
    }
    TitleAdvice_Ctor(result);
}

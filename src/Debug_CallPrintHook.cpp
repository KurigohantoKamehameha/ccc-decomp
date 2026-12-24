typedef void (*Fn)(int, int, void *);
extern "C" Fn g_DebugPrintHook;

extern "C" int Debug_CallPrintHook(int a, int b, void *c)
{
    if (g_DebugPrintHook)
        g_DebugPrintHook(a, b, c);
    return 0;
}

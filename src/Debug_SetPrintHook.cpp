extern "C" void *g_DebugPrintHook;

extern "C" void Debug_SetPrintHook(void *f)
{
    g_DebugPrintHook = f;
}

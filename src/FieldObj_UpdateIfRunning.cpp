extern "C" int g_GameState;
extern "C" int FieldObj_UpdateManual(int);

extern "C" void FieldObj_UpdateIfRunning(void)
{
    if (g_GameState != 0) {
        return;
    }
    FieldObj_UpdateManual(g_GameState);
    return;
}

extern "C" int g_ScriptMemRefHandler;

extern "C" void Script_SetMemRefHandler(int x)
{
    g_ScriptMemRefHandler = x;
}

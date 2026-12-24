extern "C" int g_Choice;
extern "C" int Choice_SetupParts(int, int, int);

extern "C" void Choice_Commit(int p0)
{
    if (g_Choice == 0) {
        return;
    }
    Choice_SetupParts(g_Choice, p0, p0);
    return;
}

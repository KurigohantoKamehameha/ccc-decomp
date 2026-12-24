struct Battle;
extern "C" int g_Battle;

extern "C" Battle *Battle_Get(void)
{
    return (Battle *)g_Battle;
}

extern "C" char g_GameFlow[];
extern "C" int GameFlow_Update(void *);

extern "C" int GameFlow_UpdateCurrent(void)
{
    return GameFlow_Update(g_GameFlow);
}

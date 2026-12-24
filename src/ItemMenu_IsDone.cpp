extern "C" unsigned int g_ItemMenu;

extern "C" int ItemMenu_IsDone(void)
{
    return g_ItemMenu < 1;
}

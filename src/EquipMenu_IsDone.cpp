extern "C" int g_EquipMenu;

extern "C" int EquipMenu_IsDone(void)
{
    if (g_EquipMenu != 0) {
        return 0;
    }
    return 1;
}

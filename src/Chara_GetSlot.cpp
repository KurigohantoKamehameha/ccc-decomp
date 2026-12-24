struct Q {
    char b[5];
};
extern "C" struct Q g_CharaNames[1];

extern "C" struct Q *Chara_GetSlot(int i)
{
    if (i >= 0 && (unsigned)i < 256)
        return &g_CharaNames[i];
    return 0;
}

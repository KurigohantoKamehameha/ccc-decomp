struct Actor;
struct Q {
    char b[5];
};
extern "C" struct Q g_CharaNames[1];

extern "C" const Actor *Chara_GetSlot(int i)
{
    if (i >= 0 && (unsigned)i < 256)
        return (const Actor *)&g_CharaNames[i];
    return 0;
}

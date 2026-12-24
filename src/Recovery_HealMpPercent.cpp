struct Actor;
extern "C" int Chara_GetMaxMp(int);
extern "C" void Chara_AddMp(int, int);

extern "C" int Recovery_HealMpPercent(Actor *actor, Actor *actor2, int b, unsigned char arg3)
{
    int r = (int)((float)(Chara_GetMaxMp((int)actor2) * b) / 100.0f);
    if (r > 0)
        Chara_AddMp((int)actor2, r);
    return r;
}

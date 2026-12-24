struct Actor;
extern "C" int Chara_GetMaxHp(int);
extern "C" void Chara_AddHp(int, int);

extern "C" int Recovery_HealHpPercent(Actor *actor, Actor *actor2, int b, unsigned char arg3)
{
    int r = (int)((float)(Chara_GetMaxHp((int)actor2) * b) / 100.0f);
    if (r > 0)
        Chara_AddHp((int)actor2, r);
    return r;
}

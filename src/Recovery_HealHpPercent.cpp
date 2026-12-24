extern "C" int Chara_GetMaxHp(int);
extern "C" void Chara_AddHp(int, int);

extern "C" int Recovery_HealHpPercent(void *t, int actor, int b)
{
    int r = (int)((float)(Chara_GetMaxHp(actor) * b) / 100.0f);
    if (r > 0)
        Chara_AddHp(actor, r);
    return r;
}

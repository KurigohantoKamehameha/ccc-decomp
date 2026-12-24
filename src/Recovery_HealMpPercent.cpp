extern "C" int Chara_GetMaxMp(int);
extern "C" void Chara_AddMp(int, int);

extern "C" int Recovery_HealMpPercent(void *t, int actor, int b)
{
    int r = (int)((float)(Chara_GetMaxMp(actor) * b) / 100.0f);
    if (r > 0)
        Chara_AddMp(actor, r);
    return r;
}

extern "C" {
extern int Skill_GetMpCost(int, void *, void *);
extern int Chara_GetMp(void *);
extern void Chara_AddMp(void *, int);

int Skill_TryPayMp(int id, void *actor, unsigned char apply)
{
    int cost, result;
    if (id < 0 || id >= 0x212)
        return 0;
    cost = Skill_GetMpCost(id, actor, 0);
    result = Chara_GetMp(actor) - cost >= 0;
    if (result && apply)
        Chara_AddMp(actor, -cost);
    return result;
}
}

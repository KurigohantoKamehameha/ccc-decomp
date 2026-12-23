extern int func_088251EC(int, void *, void *);
extern int Chara_GetMp(void *);
extern void Chara_AddMp(void *, int);
int func_08825358(int id, void *actor, unsigned char apply)
{
    int cost, result;
    if (id < 0 || id >= 0x212)
        return 0;
    cost = func_088251EC(id, actor, 0);
    result = Chara_GetMp(actor) - cost >= 0;
    if (result && apply)
        Chara_AddMp(actor, -cost);
    return result;
}

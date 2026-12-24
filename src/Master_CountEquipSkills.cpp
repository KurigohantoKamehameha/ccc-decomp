struct Actor;
extern "C" {
int Master_GetEquipSkillAt(void *, int, int);

int Master_CountEquipSkills(Actor *actor, int kind)
{
    int r[4] = {-1, -1, -1, -1};
    int i, n = 0;
    for (i = 0; i < 4; i++) {
        r[i] = Master_GetEquipSkillAt(actor, i, kind);
        if (r[i] != -1)
            n++;
    }
    return n;
}
}

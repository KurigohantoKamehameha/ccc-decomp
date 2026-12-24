struct Actor;
extern "C" {
extern int Master_GetEquipSkillAt(int, int, int);

int Master_GetEquipSkill(Actor *actor, int n, int kind)
{
    int found[4] = {-1, -1, -1, -1};
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        found[i] = Master_GetEquipSkillAt((int)actor, i, kind);
        if (found[i] != -1) {
            if (n == seen)
                return found[i];
            seen++;
        }
    }
    return -1;
}
}

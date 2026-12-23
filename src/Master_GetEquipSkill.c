extern int Master_GetEquipSkillAt(int, int, int);
int Master_GetEquipSkill(int a, int n, int b)
{
    int found[4] = { -1, -1, -1, -1 };
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        found[i] = Master_GetEquipSkillAt(a, i, b);
        if (found[i] != -1) {
            if (n == seen)
                return found[i];
            seen++;
        }
    }
    return -1;
}

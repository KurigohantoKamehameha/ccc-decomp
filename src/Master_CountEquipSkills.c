int Master_GetEquipSkillAt(void *, int, int);
int Master_CountEquipSkills(void *p, int a)
{
    int r[4] = { -1, -1, -1, -1 };
    int i, n = 0;
    for (i = 0; i < 4; i++) {
        r[i] = Master_GetEquipSkillAt(p, i, a);
        if (r[i] != -1)
            n++;
    }
    return n;
}

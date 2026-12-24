struct O { char p[0x28]; int f28; };
int Skill_GetIcon(int);
void Equip_GetEffectIcons(struct O *o, int flag, int *a, int *b)
{
    if (!o) return;
    if (flag == 0) {
        int r = -1;
        if (o->f28 >= 0) r = Skill_GetIcon(o->f28);
        *a = r;
        *b = 0x1340048;
    } else if (flag == 1) {
        *a = 0x1340012;
        *b = -1;
    }
}

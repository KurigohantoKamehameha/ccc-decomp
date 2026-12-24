extern "C" int Mob_SetPartPriority(int, int, int, int);

extern "C" void LayoutScript_SetPartPriority(int p0, int p1, int p2)
{
    if (p1 < 0) {
        return;
    }
    Mob_SetPartPriority(p0, p1, p2, p2);
}

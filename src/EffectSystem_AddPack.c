int EffectPackPool_Contains(int p0);
extern int D_08AF0CE0;

int EffectSystem_AddPack(int p0, int p1, int p2) {
    if ((D_08AF0CE0 & 1) && (p0 != 0)) {
        if (EffectPackPool_Contains(p0) != 0) {
            return 1;
        }
        return EffectPackPool_Load(p0, p1, p2);
    }
    return 0;
}

struct E { int f0, id; int value; int fC, f10; };
extern "C" E D_089B47F8[36], D_089B4BC8[4];
extern "C" int DungeonIcon_FindByChara(int id, bool alt)
{
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            E *e = &D_089B4BC8[i];
            if (e->id == id)
                return e->value;
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            E *e = &D_089B47F8[i];
            if (e->id == id)
                return e->value;
        }
    }
    return 0;
}

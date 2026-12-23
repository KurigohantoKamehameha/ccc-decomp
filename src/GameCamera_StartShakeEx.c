typedef struct O { char pad[0x48]; unsigned int f48; char pad4C[0x514 - 0x4C]; float f514, f518, f51C, f520; } O;
void GameCamera_StartShake(O *, float, float);
void GameCamera_StartShakeEx(O *o, float a, float b, float c, float d, float e, float f)
{
    GameCamera_StartShake(o, a, b);
    o->f514 = e; o->f518 = f; o->f51C = c; o->f520 = d;
    o->f48 |= 0x20;
}

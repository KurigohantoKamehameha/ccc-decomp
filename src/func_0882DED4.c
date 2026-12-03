typedef struct O { char pad[0x48]; unsigned int f48; char pad4C[0x514 - 0x4C]; float f514, f518, f51C, f520; } O;
void func_0882DDF8(O *, float, float);
void func_0882DED4(O *o, float a, float b, float c, float d, float e, float f)
{
    func_0882DDF8(o, a, b);
    o->f514 = e; o->f518 = f; o->f51C = c; o->f520 = d;
    o->f48 |= 0x20;
}

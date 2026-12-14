struct O { char pad[0x80]; void *f80; char pad2[0x10C - 0x84]; float f10C; char pad3[0x145 - 0x110]; unsigned char f145; };
extern "C" float func_089078A0(void *);
extern "C" bool func_088FD444(O *o)
{
    if (o->f80 == 0) return 1;
    if (o->f145) return 1;
    return !(o->f10C < func_089078A0(o->f80));
}

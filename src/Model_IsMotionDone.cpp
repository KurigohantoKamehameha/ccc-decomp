struct O { char pad[0x80]; void *f80; char pad2[0x10C - 0x84]; float f10C; char pad3[0x145 - 0x110]; unsigned char f145; };
extern "C" float Motion_GetLength(void *);
extern "C" bool Model_IsMotionDone(O *o)
{
    if (o->f80 == 0) return 1;
    if (o->f145) return 1;
    return !(o->f10C < Motion_GetLength(o->f80));
}

typedef struct O { char p[0x1BE0]; unsigned short cool; } O;
extern void *Actor_FindByKind(int);
extern int func_088270A0(void *);
extern int func_08827128(void *);
int func_0881B9B0(O *o)
{
    void *a;
    if (o->cool <= 0 && (a = Actor_FindByKind(0)) != 0) {
        float x = (float)func_088270A0(a);
        if (x / (float)func_08827128(a) >= 0.5f) {
            o->cool = 300;
            return 1;
        }
    }
    return 0;
}

typedef struct { char *actor; char pad04[0x14]; int id; char pad1C[0x1154]; char data[4]; } State;
extern int func_08866618(State *, int);
extern void func_08843018(State *, int, int, void *, float, float, float);
extern int func_088665CC(int, int);
extern void func_088FCF98(void *, void *, void *);
int func_08867E90(State *s, int a, int b, int c, float x, float y, float z)
{
    int result = func_08866618(s, c);
    if (result) {
        func_08843018(s, a, b, 0, x, y, z);
        if (func_088665CC(a, s->id))
            func_088FCF98(s->actor + 0x3F0, 0, s->data);
    }
    return result;
}

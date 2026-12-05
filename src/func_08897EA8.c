typedef struct { char pad[0x2FC]; char sequence[0x10]; int mode; char gap[0x61C]; int handle; } State;
extern const char D_089B8AC0[1];
extern void func_08954C44(int);
extern int func_08956840(int);
extern void func_089A2B88(void *, int);
extern void func_089A2B48(void *, const char *, void *);
void func_08897EA8(State *s)
{
    switch (s->mode) {
    case 0:
        if (s->handle)
            func_08954C44(s->handle);
        func_089A2B88(s->sequence, 1);
        break;
    case 1:
        if (s->handle) {
            if (!func_08956840(s->handle)) {
                s->handle = 0;
                func_089A2B48(s->sequence, D_089B8AC0, 0);
            }
        } else {
            func_089A2B48(s->sequence, D_089B8AC0, 0);
        }
        break;
    }
}

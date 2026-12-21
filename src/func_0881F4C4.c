typedef struct { char p[0x1B7C]; int f1B7C, f1B80; } Actor;
typedef struct { int f0, f4; char p[0xC]; int f14, f18; } Arg;
extern Actor *Actor_FindByKind(int);
extern void func_088266A0(int *, int *, int *);
extern void func_08828D54(Actor *, Actor *, Arg *, int *);
void func_0881F4C4(Arg *arg)
{
    Actor *a = Actor_FindByKind(0);
    Actor *b = Actor_FindByKind(1);
    Actor *target[2];
    int x, y, i;
    target[0] = target[1] = 0;
    func_088266A0(&arg->f4, &x, &y);
    switch (y) {
    case 0:
        target[0] = a;
        break;
    case 1:
        target[0] = b;
        break;
    case 2:
        target[0] = a;
        target[1] = b;
        break;
    }
    for (i = 0; i < 2; i++) {
        if (target[i]) {
            int out = -1;
            func_08828D54(a, target[i], arg, &out);
            target[i]->f1B7C = arg->f14;
            target[i]->f1B80 = arg->f18;
        }
    }
}

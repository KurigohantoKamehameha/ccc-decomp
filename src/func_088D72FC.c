typedef struct Slot { int kind; int x; } Slot;
typedef struct M {
    char p0[0x2B90];
    Slot slot[10];
    char p2BE0[0x2CF0 - 0x2BE0];
    int count;
} M;
typedef struct Save { char p0[0xC]; int fC; char p10[0x28 - 0x10]; int f28; } Save;
extern Save g_Save;
int Var_Get(int);
int func_08823EF8(int);
void func_088147E8(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, unsigned char, int, int, unsigned char);
void func_088D72FC(M *m, int kind, int a2, int a3)
{
    int val;
    int id;
    int i;
    if (m->count >= 10) return;
    switch (kind) {
    case 0x98:
        val = Var_Get(0xD);
        break;
    case 0:
    case 1:
        val = g_Save.fC = Var_Get(0x12);
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        val = g_Save.f28 = Var_Get(0x13);
        break;
    case 2:
        val = Var_Get(0xE);
        break;
    case 3:
        val = Var_Get(0xF);
        break;
    case 4:
        val = Var_Get(0x10);
        break;
    case 11:
        val = Var_Get(0x11);
        break;
    default:
        val = -1;
        break;
    }
    id = m->count + 100;
    for (i = 0; i < 10; i++) {
        if (m->slot[i].kind < 0) {
            m->slot[i].kind = kind;
            m->slot[i].x = a3;
            break;
        }
    }
    func_088147E8(1, id, kind, 4, -1, func_08823EF8(kind), 1, 0, 1, 0, val, a2, -1, 0, 0, 1, 0, 0, 1);
    m->count++;
}

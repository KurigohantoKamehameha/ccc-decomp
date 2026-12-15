extern char D_FFFFFF[];
extern unsigned int D_089BB8A4;
typedef struct Vec { float x, y; } __attribute__((aligned(16))) Vec;
typedef struct Spr { Vec pos; char pad[0x10]; union { int color; struct { int c; } k; } u; int pad1; int f28; char pad2[8]; unsigned int flags; int f38; char pad3[0x14]; } Spr;
typedef struct Slot { int id; char pad[0xC]; Spr spr; int x; char pad1[0xC]; } Slot;
typedef struct O { char pad[0x2140]; Slot slots[10]; char pad2[0x2CDC - 0x2140 - 10 * 0x70]; int count; } O;
int TexBank_Load(char *path, int id, int mode);
void func_088D6E70(O *o, char *path, int x)
{
    if (o->count < 10) {
        int i, j = 0;
        int id;
        Spr *s;
        Vec v;
        for (i = 0; i < 10; i++) {
            if (o->slots[i].id < 0) break;
            j++;
        }
        id = o->count + 1000;
        o->slots[j].id = id;
        o->slots[j].x = x;
        s = &o->slots[j].spr;
        TexBank_Load(path, id, 0);
        v.x = 0.0f;
        v.y = 0.0f;
        s->pos = v;
        s->u.k.c = (int)D_FFFFFF;
        s->u.color = -1;
        s->f28 = 0;
        s->f38 = 1;
        s->flags |= D_089BB8A4;
        o->count++;
    }
}

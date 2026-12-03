extern "C" {
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern char D_089A7AE8[1], D_089A7AF0[1], D_089A7AF8[1];
extern void func_0880970C(void *);

typedef struct B { char p[0x210]; Vec3 pos; char p21C[0x400 - 0x21C]; Vec3 p400; char p40C[0xA20 - 0x40C]; Vec3 pA20; } B;
void func_0880952C(B *b, float x, float y, float z)
{
    Vec3 *v;
    b->pos.x = x;
    b->pos.y = y;
    b->pos.z = z;
    b->pA20.x = x;
    b->pA20.y = y;
    b->pA20.z = z;
    v = &b->pA20;
    if (v) {
        b->p400.x = v->x;
        b->p400.y = v->y;
        b->p400.z = v->z;
    }
    func_0880970C(b);
}

}

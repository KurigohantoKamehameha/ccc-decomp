typedef struct E { int flags; char pad[0xC]; char m[0x270]; char f280[0x6C0 - 0x280]; } E;
typedef struct M { int a; int b; E *e; } M;
int func_088FD574(void *, int);
void func_088E3D94(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void func_088E3C04(void *, int);
void func_088FDA80(void *, int);
void BgField_StartMaterialColor(M *m, int i, int id, int r, int g, int b, int a, float t)
{
    int k = func_088FD574(m->e[i].m, id);
    if (k == 0) return;
    func_088E3D94(m->e[i].f280, t, r, g, b, a);
    func_088E3C04(m->e[i].f280, k);
    func_088FDA80(m->e[i].m, 0x1000);
}

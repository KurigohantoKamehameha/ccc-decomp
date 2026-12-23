typedef struct S { short f0; short f2; } S;
extern "C" void ServantParam_SetLevel(int, int);
extern "C" int CharaParam_FindIndex(int);
struct H { S *p; int v; H(S *s) { v = -1; p = s; } };
extern "C" void MasterParam_CalcMaxMp(H *, int);
extern "C" void CharaParam_SetLevel(int a, int b, S *s)
{
    ServantParam_SetLevel(a, b);
    if (s) {
        s->f2 = a;
        H h(s);

        h.v = CharaParam_FindIndex(s->f0);
        MasterParam_CalcMaxMp(&h, 0);
    }
}

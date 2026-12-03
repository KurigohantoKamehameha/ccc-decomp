typedef struct GE { int a; int b; } GE;
typedef struct G { char p[0xC8]; GE e[1]; } G;
extern G D_08AF5E18;
extern int ItemParam_IndexOf(int, int);
void func_08804934(int a, int b, int v)
{
    int i = ItemParam_IndexOf(a, b);
    if (i != -1) D_08AF5E18.e[i].a = v;
}

typedef struct Y { char p[0x144]; unsigned char alpha; char q[3]; int tex; float t; } Y;
typedef struct X { unsigned char on; char p[3]; Y *y; } X;
int func_08996A84(void);
void sceGuSetAllStatus(int);
void func_0899699C(int);
void sceGuEnable(int);
void sceGuDepthMask(int);
void sceGuTexOffset(float, float);
void sceGuTexFilter(int, int);
int UvAnimData_GetMatrix(int, int, float *, float);
void Model_DrawLists(Y *);
void EffectModel_Draw(X *x)
{
    if (x->on) {
        Y *y = x->y;
        int st = func_08996A84();
        float m[16];
        if (y->alpha / 255.0f == 1.0f) {
            sceGuEnable(1);
            sceGuDepthMask(0);
        }
        func_0899699C(6);
        func_0899699C(7);
        sceGuEnable(10);
        if (y->tex) {
            if (UvAnimData_GetMatrix(y->tex, 0, m, y->t)) sceGuTexOffset(-m[12], m[13]);
            else sceGuTexOffset(0.0f, 0.0f);
        } else {
            sceGuTexOffset(0.0f, 0.0f);
        }
        sceGuTexFilter(1, 1);
        Model_DrawLists(y);
        func_0899699C(10);
        sceGuSetAllStatus(st);
        sceGuDepthMask(1);
    }
}

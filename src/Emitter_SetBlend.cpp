#ifdef __cplusplus
extern "C" {
#endif
struct Obj {
    char pad00[0x28];
    int f28;
    char pad2C[0x7C];
    int fA8;
};
extern int D_08AEFE70;
extern unsigned int D_08AEFE74;
void EffectRender_ResetColor(void);
int func_08956180(int);
void sceGuBlendFunc(int, int, int, int, int);
void EffectRender_ResetDepth(void);
void EffectRender_ResetTexCount(void);
void sceGuDepthMask(int);
void Emitter_SetBlend(struct Obj *a) {
    int one = 1;
    int c;
    if (D_08AEFE70 != a->fA8) {
        if (!a->fA8) {
            EffectRender_ResetColor();
        }
        D_08AEFE70 = a->fA8;
    }
    c = func_08956180(a->f28);
    if (c != D_08AEFE74) {
        if (c == 0) {
            sceGuBlendFunc(0, 2, 3, 0, 0);
        } else if (c == one) {
            sceGuBlendFunc(0, 2, 10, 0, -1);
        } else if (c == 2) {
            sceGuBlendFunc(2, 2, 10, 0, -1);
        } else if (c == 3) {
            sceGuBlendFunc(1, 2, 0, 0, 0);
        }
        D_08AEFE74 = c;
    }
    EffectRender_ResetDepth();
    EffectRender_ResetTexCount();
    sceGuDepthMask(1);
}
#ifdef __cplusplus
}
#endif

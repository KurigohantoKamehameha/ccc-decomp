typedef struct O { char p[0x1F8]; int fade; int white; } O;
extern void ScreenFx_StartFieldFade(unsigned int, unsigned int, int);
void FieldScene_StartFadeIn(O *o)
{
    int t = o->fade;
    if (t > 0) {
        if (!o->white) {
            ScreenFx_StartFieldFade(0xFF000000, 0, t);
            return;
            return;
        }
        ScreenFx_StartFieldFade(0xFFFFFFFF, 0xFFFFFF, t);
    }
}

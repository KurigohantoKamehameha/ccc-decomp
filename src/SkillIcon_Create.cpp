struct T;

struct P2 {
    int a, b;
};

extern "C" T *g_SkillIcon;
extern "C" P2 g_SkillIconText;
extern "C" void *Mem_New(unsigned);
extern "C" void SkillIcon_Ctor(T *);

extern "C" bool SkillIcon_Create(void)
{
    if (!g_SkillIcon) {
        T *r = 0;
        T *p = (T *)Mem_New(0xD0);
        if (p) {
            SkillIcon_Ctor(p);
            r = p;
        }
        g_SkillIcon = r;
        g_SkillIconText.a = 0;
        g_SkillIconText.b = 0;
    }
    return g_SkillIcon != 0;
}

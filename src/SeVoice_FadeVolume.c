struct S {
    char pad0[0x18];
    int f18;
    int f1C;
    float f20;
    float f24;
    char pad1[8];
    unsigned char f30;
    unsigned char f31;
    unsigned char f32;
};
extern int D_08A29A98;
int SeVoice_Find(int);
void func_0899B81C(int, int);
void func_0899B93C(int, int);
void SeVoice_FadeVolume(int p0, int p1, int p2) {
    int i = SeVoice_Find(p0);
    if (i == -1) return;
    i = i * 0x2C;
    if (p2 == 0) {
        struct S *p;
        func_0899B81C(*(int *)(D_08A29A98 + i + 0x18), p1);
        func_0899B93C(*(int *)(D_08A29A98 + i + 0x18), p1);
        p = (struct S *)(D_08A29A98 + i); p->f30 = p1; p->f31 = p1;
        return;
    }
    {
        struct S *p = (struct S *)(D_08A29A98 + i);
        float inv = 1.0f / (float)p2; p->f1C = p2 | 0x30000; p->f20 = 0.0f; p->f24 = inv; p->f31 = p1; p->f32 = p->f30;
    }
}

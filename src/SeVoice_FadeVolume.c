struct S {
    char pad0[0x18];
    int handle;
    int fade;
    float cur;
    float step;
    char pad1[8];
    unsigned char vol;
    unsigned char max;
    unsigned char min;
};
extern int g_SeVoices;
int SeVoice_Find(int);
void func_0899B81C(int, int);
void func_0899B93C(int, int);
void SeVoice_FadeVolume(int p0, int p1, int p2) {
    int i = SeVoice_Find(p0);
    if (i == -1) return;
    i = i * 0x2C;
    if (p2 == 0) {
        struct S *p;
        func_0899B81C(*(int *)(g_SeVoices + i + 0x18), p1);
        func_0899B93C(*(int *)(g_SeVoices + i + 0x18), p1);
        p = (struct S *)(g_SeVoices + i); p->vol = p1; p->max = p1;
        return;
    }
    {
        struct S *p = (struct S *)(g_SeVoices + i);
        float inv = 1.0f / (float)p2; p->fade = p2 | 0x30000; p->cur = 0.0f; p->step = inv; p->max = p1; p->min = p->vol;
    }
}

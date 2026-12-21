extern "C" {
struct S { int f0; char p[0x14]; int id; char q[0x1344]; unsigned char b1360; };
extern void *g_Sound;
extern const char D_089B099C[1], D_089B09B4[1];
void func_08840D88(S *);
int func_0880BBC8(int);
int Chara_GetSlot(int);
int sprintf(char *, const char *, ...);
void func_08893FE4(int);
int Pak_Request(const char *, int, int, int, int);
int Sound_PlayVoice(void *, int, int, unsigned char, int, int);
inline void PlayVoice(int id, int ch, unsigned char z, int x, int y) { Sound_PlayVoice(g_Sound, id, ch, z, x, y); }
inline int Slot(S *s) { return Chara_GetSlot(*(int *)((char *)s + 0x18)); }
void func_088408E4(S *s)
{
    char path[0x100];
    func_08840D88(s);
    int n = -1;
    if (s->f0)
        n = func_0880BBC8(s->f0);
    if (n < 0) {
        if (s->id == 0x2D)
            sprintf(path, D_089B099C, Chara_GetSlot(0x13), 1);
        else if (s->id == 0x21)
            sprintf(path, D_089B099C, Chara_GetSlot(0x12), 1);
        else {
            sprintf(path, D_089B09B4, Slot(s), n);
        }
    } else {
        sprintf(path, D_089B099C, Slot(s), n);
    }
    func_08893FE4(0);
    Pak_Request(path, 0x200, -1, 0, 0);
    s->b1360 = 0;
    if (s->id == 0x11)
        PlayVoice(0x33, 0, 0, 0, 0x7F);
    else if (s->id == 0x12 || s->id == 0x21)
        PlayVoice(0x32, 0, 0, 0, 0x7F);
    else if (s->id == 0x13 || s->id == 0x2D)
        PlayVoice(0x34, 0, 0, 0, 0x7F);
    else if (s->id == 0x14)
        PlayVoice(0x25, 0, 0, 0, 0x7F);
}
}

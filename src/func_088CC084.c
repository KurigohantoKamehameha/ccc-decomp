typedef struct {
    unsigned int f00;
    void *f04;
} Mob;
typedef struct {
    char pad00[0x48];
    int f48;
    Mob *f4C;
    char f50[0x60];
    int fB0;
    int fB4;
    int fB8;
} Obj;
typedef struct {
    char pad00[0x54];
    int f54;
    int f58;
    int f5C;
} Pad;
extern void *g_Sound;
extern Pad g_Pad;
extern void Mob_Play(Mob *, int, int, int);
extern void Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);
extern int func_088CBD48(Obj *);
extern void func_0895C238(int, unsigned int, int, int);
extern void func_08912C04(void *, int, int, int);
extern int func_0890E9E8(Pad *, int);
extern void func_088CBDF8(Obj *, int);
extern int func_0895C254(void);
extern void func_088CB924(Obj *);
extern void func_0890F1EC(Obj *, int);
extern void func_088056D4(int);
extern void func_0896A7FC(void);
extern void func_088E6D64(Mob *);
extern void func_0891FF2C(void *);
extern void func_088E48E4(void *, int, int, int);
extern void func_0888CE88(void *);
extern void func_088CC39C(Obj *);
static inline void play_se(int id, unsigned char bank) {
    Sound_PlaySeIndex(g_Sound, id, bank, 0, 0x7F, 0x40);
}
void func_088CC084(Obj *s) {
    switch (s->f48) {
    case 0:
        s->f4C->f00 &= ~1;
        Mob_Play(s->f4C, -1, 1, 0);
        s->f48 = 1;
        play_se(0, 0);
        break;
    case 1:
        if (s->f4C->f00 & 2) {
            s->f48 = 0xA;
        }
        break;
    case 0xA: {
        int moved = 0;
        if ((unsigned char)(g_Pad.f54 == 0)) {
            int r = func_088CBD48(s);
            if (s->fB0 != s->fB4 && r >= 0) {
                s->f48 = 0x14;
                func_0895C238(0, 0xFF000000U, 0x10, 0);
                func_08912C04(g_Sound, 0, 0x10, 0x2A);
                play_se(3, 0);
            } else {
                play_se(7, 1);
            }
        } else if ((unsigned char)(g_Pad.f5C == 0)) {
            play_se(5, 0);
            Mob_Play(s->f4C, -1, 2, 0);
            s->f48 = 0x1E;
        } else if (func_0890E9E8(&g_Pad, 2)) {
            s->fB8 = s->fB4;
            s->fB4--;
            moved = 1;
        } else if (func_0890E9E8(&g_Pad, 4)) {
            s->fB8 = s->fB4;
            s->fB4++;
            moved = 1;
        }
        if (moved) {
            play_se(2, 1);
            if (s->fB4 >= 5) {
                s->fB4 = 0;
            } else if (s->fB4 < 0) {
                s->fB4 = 4;
            }
            func_088CBDF8(s, 1);
        }
        break;
    }
    case 0x14:
        if (func_0895C254()) {
            func_088CB924(s);
            func_0890F1EC(s, 0);
        }
        break;
    case 0x1E:
        if (s->f4C->f00 & 2) {
            func_088056D4(0);
            func_0896A7FC();
            func_0890F1EC(s, 0);
        }
        break;
    }
    func_088E6D64(s->f4C);
    func_0891FF2C(s->f4C->f04);
    func_088E48E4(s->f4C->f04, 0, 0, 0);
    func_0888CE88(s->f50);
    func_088CC39C(s);
}

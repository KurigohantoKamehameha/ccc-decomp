#include "game/vec.h"
#include "game/mob_layout.h"
extern "C" {

typedef struct {
    int f00;
    char pad04[0x1DC];
} Part;

typedef struct {
    int f00;
    MobLayout *f04;
} Holder;
typedef struct {
    char pad00[0x48];
    Holder *f48;
    int f4C;
    char f50[0x60];
    int fB0;
    int fB4;
    int fB8;
    int fBC;
} Obj;
extern const char *D_08A29554[1];
extern char D_089BCD20[1];
extern int Mob_FindPart(MobLayout *, const char *);
extern void Mob_SetPartOffset(MobLayout *, int, Vec3A *);
extern void Choice_PositionCursor(Obj *);
extern void Task_SetEnabled(Obj *, int);
extern void MenuIndicator_Init(void *);
extern void func_088B8848(void *, int);
extern void func_088B81F8(void *, int);
void Choice_SetupParts(Obj *s0, int s1) {
    for (int zi = 0; zi < s0->fBC; zi++) {
        int idx = Mob_FindPart(s0->f48->f04, D_08A29554[zi]);
        if (idx >= 0) {
            ((Part *)s0->f48->f04->parts)[idx].f00 = ((Part *)s0->f48->f04->parts)[idx].f00 & ~4;
        }
    }
    for (int zi = s0->fBC; zi < 6; zi++) {
        int idx = Mob_FindPart(s0->f48->f04, D_08A29554[zi]);
        if (idx >= 0) {
            ((Part *)s0->f48->f04->parts)[idx].f00 |= 4;
        }
    }
    int root = Mob_FindPart(s0->f48->f04, D_089BCD20);
    for (int zi = 0; zi < s0->f48->f04->count; zi++) {
        if (root == zi) {
            continue;
        }
        Vec3A v;
        v.x = 0.0f;
        Vec3A *pk_v = &v;
        v.y = (float)(s0->fBC * -21 / 2);
        v.z = 0.0f;
        Mob_SetPartOffset(s0->f48->f04, zi, &v);
    }
    s0->fB8 = s1;
    Choice_PositionCursor(s0);
    s0->fB0 = 0;
    s0->fB4 &= ~1;
    Task_SetEnabled(s0, 1);
    MenuIndicator_Init(s0->f50);
    func_088B8848(s0->f50, 0xC);
    func_088B81F8(s0->f50, 0);
}

}

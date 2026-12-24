#include "game/vec_copy.h"
#include "game/mob.h"
#include "game/game_over.h"

struct Color {
    unsigned char b[4];

    Color() {}

    Color(int v) { *(int *)this = v; }
};

extern "C" {
extern char s_cgr_01[1], s_cgr_02[1], s_csr_00[1];
int Mob_FindPart(void *, const char *);
int Mob_GetPartColor(void *, int);
void Mob_SetPartColor(void *, int, int);
void Mob_Draw(void *, int, float, float);
void Mob_GetPartPos(void *, int, Vec3Copy *);
void PopupDialog_Draw(void *);

inline void GetPos(Mob *l, Vec3Copy *p, int part)
{
    Mob_GetPartPos(l->layout, part, p);
}

void GameOverMenu_Draw(GameOver *s)
{
    Color c;
    Vec3Copy p;
    int part = -1;
    switch (s->choice) {
    case 0:
        part = Mob_FindPart(s->mob->layout, s_cgr_01);
        break;
    case 1:
        part = Mob_FindPart(s->mob->layout, s_cgr_02);
        break;
    }
    if (part > -1) {
        c = Color(Mob_GetPartColor(s->mob->layout, part));
        c.b[0] = 0xD;
        c.b[1] = 0x30;
        c.b[2] = 0x48;
        Mob_SetPartColor(s->mob->layout, part, *(int *)&c);
    }
    Mob_Draw(s->mob->layout, 0, 0, 0);
    if (s->step == 10) {
        int id = Mob_FindPart(s->mob->layout, s_csr_00);
        p.x = 0;
        p.y = 0;
        p.z = 0;
        Vec3Copy *q = &p;
        if (id != -1)
            GetPos(s->mob, q, id);
        Mob_Draw(s->loadMob->layout, 0, p.x, p.y + s->choice * 20);
    }
    if (s->state >= 1 && s->state == 2)
        PopupDialog_Draw(&s->dialog);
}
}

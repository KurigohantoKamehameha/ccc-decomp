#include "game/actor.h"

extern "C" {
int rand(void);
struct Key { char p[24]; };
struct Set { char p[8]; Key *entries; };

extern const char D_089A8260[1];
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
void Model_SetMaterialTexture(void *, const char *, void *);
void Model_ResetMaterialTexture(void *, const char *);
void Actor_UpdateHiShape(Actor *, int);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline Key *Pick(Actor *a, int i) { return &((Set *)a->f8E0)->entries[i]; }
void Actor_BlinkTexture(Actor *a)
{
    int r = 0;
    if (a->settings->flags & 0x10) {
        switch (a->hiMode) {
        case 0:
            switch (a->hiStep) {
            case 0:
                r = 0;
                a->hiWait = Blink_GetRandomWait(a);
                a->hiStep++;
                break;
            case 3:
                r = 0;
                Rng g;
                int t = g.next() % 5 + 5;
                a->hiStep = 1;
                a->hiWait = t;
                break;
            case 1:
                r = 0;
                a->hiWait--;
                if (a->hiWait <= 0) {
                    a->hiWait = 2;
                    a->hiStep++;
                }
                break;
            case 2:
                r = 1;
                a->hiWait--;
                if (a->hiWait <= 0) {
                    if (Blink_ShouldRepeat(a)) {
                        a->hiStep = 3;
                        a->hiAgain = 1;
                    } else {
                        a->hiAgain = 0;
                        a->hiStep = 0;
                    }
                }
                break;
            }
            break;
        case 1:
            r = 1;
            break;
        case 2:
            r = 0;
            break;
        case 3:
            r = 1;
            break;
        case 4:
            r = 2;
            break;
        }
        if (r == 1 || r == 2) {
            Model_SetMaterialTexture(((char *)&a->resource), D_089A8260, Pick(a, r != 1));
            Actor_UpdateHiShape(a, 0);
        } else {
            if (a->f9A4.current >= 0 && a->f9A4.current < a->f9A4.count)
                Model_SetMaterialTexture(((char *)&a->resource), D_089A8260, &a->f9A4.current[((Key *)a->f9A4.textures)]);
            else
                Model_ResetMaterialTexture(((char *)&a->resource), D_089A8260);
            Actor_UpdateHiShape(a, 1);
        }
        a->hiShape = r;
    }
}
}

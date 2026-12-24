#include "game/actor.h"

extern "C" {
int rand(void);
struct Key { char p[24]; };
struct Set { char p[8]; Key *entries; };

extern const char s_eye[1];
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
void Model_ReplaceTexture(void *, const char *, void *);
void Model_RestoreTexture(void *, const char *);
void Actor_UpdateHiShape(Actor *, int);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline Key *Pick(Actor *a, int i) { return &((Set *)a->textureSet)->entries[i]; }
void Actor_BlinkTexture(Actor *actor)
{
    int r = 0;
    if (actor->settings->flags & 0x10) {
        switch (actor->hiMode) {
        case 0:
            switch (actor->hiStep) {
            case 0:
                r = 0;
                actor->hiWait = Blink_GetRandomWait(actor);
                actor->hiStep++;
                break;
            case 3:
                r = 0;
                Rng g;
                int t = g.next() % 5 + 5;
                actor->hiStep = 1;
                actor->hiWait = t;
                break;
            case 1:
                r = 0;
                actor->hiWait--;
                if (actor->hiWait <= 0) {
                    actor->hiWait = 2;
                    actor->hiStep++;
                }
                break;
            case 2:
                r = 1;
                actor->hiWait--;
                if (actor->hiWait <= 0) {
                    if (Blink_ShouldRepeat(actor)) {
                        actor->hiStep = 3;
                        actor->hiAgain = 1;
                    } else {
                        actor->hiAgain = 0;
                        actor->hiStep = 0;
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
            Model_ReplaceTexture(((char *)&actor->resource), s_eye, Pick(actor, r != 1));
            Actor_UpdateHiShape(actor, 0);
        } else {
            if (actor->eyeTextures.current >= 0 && actor->eyeTextures.current < actor->eyeTextures.count)
                Model_ReplaceTexture(((char *)&actor->resource), s_eye, &actor->eyeTextures.current[((Key *)actor->eyeTextures.textures)]);
            else
                Model_RestoreTexture(((char *)&actor->resource), s_eye);
            Actor_UpdateHiShape(actor, 1);
        }
        actor->hiShape = r;
    }
}
}

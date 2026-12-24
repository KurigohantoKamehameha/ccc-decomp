#include "game/actor.h"
#include "game/rng.h"
#include "game/tex_ref.h"

extern "C" {
extern const char s_eye[1];
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
void Model_ReplaceTexture(Model *, const char *, TexRef *);
void Model_RestoreTexture(Model *, const char *);
void Actor_UpdateHiShape(Actor *, int);

inline TexRef *GetBlinkTexture(Actor *actor, int index) { return &((TexRef *)((ActorTextures *)actor->textureSet)->textures)[index]; }

void Actor_BlinkTexture(Actor *actor)
{
    int shape = 0;
    if (actor->settings->flags & 0x10) {
        switch (actor->hiMode) {
        case 0:
            switch (actor->hiStep) {
            case 0:
                shape = 0;
                actor->hiWait = Blink_GetRandomWait(actor);
                actor->hiStep++;
                break;
            case 3:
                shape = 0;
                Rng rng;
                int wait = rng.Next() % 5 + 5;
                actor->hiStep = 1;
                actor->hiWait = wait;
                break;
            case 1:
                shape = 0;
                actor->hiWait--;
                if (actor->hiWait <= 0) {
                    actor->hiWait = 2;
                    actor->hiStep++;
                }
                break;
            case 2:
                shape = 1;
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
            shape = 1;
            break;
        case 2:
            shape = 0;
            break;
        case 3:
            shape = 1;
            break;
        case 4:
            shape = 2;
            break;
        }
        if (shape == 1 || shape == 2) {
            Model_ReplaceTexture(&actor->model, s_eye, GetBlinkTexture(actor, shape != 1));
            Actor_UpdateHiShape(actor, 0);
        } else {
            if (actor->eyeTextures.current >= 0 && actor->eyeTextures.current < actor->eyeTextures.count)
                Model_ReplaceTexture(&actor->model, s_eye, &((TexRef *)actor->eyeTextures.textures)[actor->eyeTextures.current]);
            else
                Model_RestoreTexture(&actor->model, s_eye);
            Actor_UpdateHiShape(actor, 1);
        }
        actor->hiShape = shape;
    }
}
}

#include "game/actor.h"
#include "game/tex_ref.h"

void Actor_UpdateHiShape(Actor *, int);
void Model_ReplaceTexture(Model *, const char *, TexRef *);
void Model_RestoreTexture(Model *, const char *);
extern const char s_eye[1];
extern const char D_089A8264[1];

void Actor_UpdateMouth(Actor *actor)
{
    int eye = actor->eyeTextures.current;
    Model *model = &actor->model;
    int mouth;

    if (eye >= 0 && eye < actor->eyeTextures.count) {
        int open;
        Model_ReplaceTexture(model, s_eye, (TexRef *)actor->eyeTextures.textures + eye);
        open = 1;
        if (eye != 0)
            open = 0;
        Actor_UpdateHiShape(actor, open);
    }
    mouth = actor->mouthTextures.current;
    if (mouth >= 0 && mouth < actor->mouthTextures.count) 
        Model_ReplaceTexture(model, D_089A8264, (TexRef *)actor->mouthTextures.textures + mouth);
    else
        Model_RestoreTexture(model, D_089A8264);
}

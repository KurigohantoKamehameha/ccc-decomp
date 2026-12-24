#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/model.h"
#include "game/game_flags.h"

struct ModelView : Model {
    void setPos(const float *p)
    {
        if (p) {
            position.x = p[0];
            position.y = p[1];
            position.z = p[2];
        }
    }

    void setRotY(float r) { rotation.y = r; }
};

extern "C" {

struct Holder {
    ModelView *mdl;
};

int sceGuGetAllStatus(void);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuSetStatus(int, int);
void sceGuDepthMask(int);
void sceGuTexFilter(int, int);
void sceGuTexOffset(float, float);
void sceGuTexWrap(int, int);
void ModelClip_UpdatePlanes(void);
BgPartEntry *BgField_PartsBegin(BgField *);
BgPartEntry *BgField_PartsEnd(BgField *);
void sceGuAmbient(unsigned int);
void Model_DrawLists(ModelView *);
void sceGuSetAllStatus(int);

static inline unsigned int MakeColor(unsigned char a)
{
    return ((unsigned int)a << 24) | 0x9B9B9B;
}

void BgField_DrawOpaquePartList(BgField *bgField, void *arg1)
{
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & 2)
        return;
    if (!bgField->map)
        return;
    int st = sceGuGetAllStatus();
    sceGuBlendFunc(0, 2, 10, 0, -1);
    sceGuSetStatus(5, 0);
    sceGuSetStatus(1, 1);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(7, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(1, 1);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuSetStatus(0x15, 1);
    ModelClip_UpdatePlanes();
    BgPartEntry *it = BgField_PartsBegin(bgField);
    BgPartEntry *end = BgField_PartsEnd(bgField);
    while (it != end) {
        if (it) {
            Holder *h = ((Holder *)it->model);
            if (h) {
                if ((it->flags & 0x2000) || (it->flags & 0x10000)) {
                    it++;
                    continue;
                }
                h->mdl->setPos(&it->position.x);
                h->mdl->setRotY(it->rotationY);
                if (it->alpha < 1.0f) {
                    it++;
                    continue;
                }
                sceGuAmbient(MakeColor((unsigned char)(it->alpha * 255.0f)));
                Model_DrawLists(h->mdl);
            }
        }
        it++;
    }
    sceGuSetAllStatus(st);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuDepthMask(0);
}
}

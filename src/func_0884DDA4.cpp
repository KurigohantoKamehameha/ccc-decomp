#include "game/battle.h"

namespace {

struct __attribute__((aligned(16))) CameraVector {
    float x;
    float y;
    float z;
    CameraVector() {}

    CameraVector(const CameraVector &other) : x(other.x), y(other.y), z(other.z) {}
};

typedef struct {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    CameraVector position;
    CameraVector focus;
    char pad350[0x160];
    CameraVector nextFocus;
    CameraVector nextPosition;
} Camera;



}

extern "C" {

extern Camera *D_08A27468;
extern void func_0884D960(Battle *, CameraVector *, CameraVector *);
extern void func_0882FE64(Camera *, int, int, CameraVector *, float, float, float);
extern void func_0882D65C(Camera *, CameraVector *, CameraVector *, const CameraVector *, float, float, float, float);

void func_0884DDA4(Battle *setup)
{
    Camera *camera = D_08A27468;
    CameraVector focus = camera->focus;
    CameraVector position = camera->position;
    CameraVector relative;
    CameraVector pivot;

    func_0884D960(setup, &pivot, &relative);
    func_0882FE64(D_08A27468, setup->f388, setup->f38C, &position,
                  setup->f390, setup->f394, setup->f398);
    func_0882D65C(D_08A27468, &focus, &position, &pivot,
                  setup->f39C, setup->f3A0, setup->f3A4, setup->f3A8);

    D_08A27468->nextFocus = focus;
    D_08A27468->flags |= 0x20;
    D_08A27468->nextPosition = position;
    D_08A27468->flags |= 0x20;
}

}

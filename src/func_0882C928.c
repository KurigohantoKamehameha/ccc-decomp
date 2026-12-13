#include "game/actor.h"
#include "game/save.h"

typedef struct {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x338];
    float facingAngle;
    char pad388[0x34];
    int targetKind;
} CameraController;

typedef struct {
    char pad00[0x10];
    float normalFov;
    char pad14[0x10];
    float specialFov;
} CameraParameters;

typedef struct CameraSystem CameraSystem;

extern const CameraParameters *D_08B64370;
extern CameraSystem *D_08A27468;
extern float func_08809580(Actor *);
extern void func_0882C544(CameraSystem *, float);

void func_0882C928(CameraController *controller)
{
    Actor *target = Actor_FindByKind(controller->targetKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->facingAngle = func_08809580(target) + 3.14159265f;
    }
    if (g_GameState.flags & 0x40) {
        func_0882C544(D_08A27468, D_08B64370->specialFov * degreesToRadians);
    } else {
        func_0882C544(D_08A27468, D_08B64370->normalFov * degreesToRadians);
    }
    controller->flags |= 0x22;
}

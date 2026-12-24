#include "game/vec.h"
#include "game/angle_funcs.h"

extern "C" {
typedef struct Vec3 Vec3;
extern struct Vec3 D_08B6C478;
extern char D_08A29A60[1];
extern void __record_needed_destruction(void *);

extern void Angle_InitGlobalAxis(void)
{
    float new_var;
    new_var = -1.0f;
    D_08B6C478.x = 0.0f;
    D_08B6C478.y = 0.0f;
    D_08B6C478.z = new_var;
    __record_needed_destruction(D_08A29A60);
}
}

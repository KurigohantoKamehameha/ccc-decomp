#include "game/funcs.h"
#include "game/protos.h"
struct Hud {
    char pad00[0x740];
    int state;
    char pad744[0xF4];
    unsigned char blocked;
};


extern "C" unsigned char func_08856D9C(Hud *hud)
{
    int status = hud->state;
    if (status == 0 || status == 1) {
        struct {
            Hud *hud;
            int ready;
        } volatile saved;
        saved.hud = hud;
        int initial = 0;
        saved.ready = initial;
        int complete = Layout_IsMotionStop(hud);
        hud = saved.hud;
        status = saved.ready;
        if (complete && !hud->blocked) {
            status = 1;
        }
        return (unsigned char)status;
    }
    return 1;
}

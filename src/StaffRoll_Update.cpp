#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/staff_roll_funcs.h"

extern "C" {
void StaffRoll_Update(int arg0)
{
    int new_var;
    StaffRoll_CallState((void *)(arg0 + 0x110), (void *)arg0);
    Layout_Update((Layout *)(arg0 + 0x50));
    new_var = 0x124;
    Layout_Update((Layout *)(arg0 + 0xB0));
    if ((*((unsigned char *)(((signed char *)(arg0 + new_var)) + 1))) == 1) {
        StaffRoll_Close();
    }
}
}

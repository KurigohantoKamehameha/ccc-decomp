#include "game/funcs.h"
#include "game/main_menu.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int MainMenuPacks_Request(void);
int SgPack_Request(void);
void MainMenu_RequestEquip(MainMenu *arg0) {
    if (arg0->equipRequested == 0) {
        MainMenuPacks_Request();
        SgPack_Request();
        Equip_RequestPack();
        arg0->equipRequested = 1U;
    }
}

#ifdef __cplusplus
}
#endif

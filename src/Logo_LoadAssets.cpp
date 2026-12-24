#include "game/logo_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/logo_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int s_interface_logo_0000_txb;

void Logo_LoadAssets(void)
{
    int temp_v0;
    int var_s1;

    if (g_Logo == 0) {
        TexBank_Load((char *)&s_interface_logo_0000_txb, 0x195, 0);
        var_s1 = 0;
        temp_v0 = (int)(Mem_New(0xC0));
        if (temp_v0 != 0) {
            Logo_Update((Logo *)temp_v0);
            var_s1 = temp_v0;
        }
        g_Logo = (Logo *)var_s1;
    }
}

#ifdef __cplusplus
}
#endif

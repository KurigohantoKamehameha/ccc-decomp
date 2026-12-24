#include "game/screen_state.h"
#include "game/file_ref_funcs.h"
#include "game/gallery_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/gallery_globals.h"

typedef struct Assets {
    void *a, *b;
} Assets;

extern char s_interface_gallery_gallery_data_dat[1], s_interface_gallery_gallery_mot_mob[1],
    s_interface_gallery_gallery_tex_txb[1], s_interface_gallery_msg_bin[1];
extern const ScreenStateFunc Gallery_Unload_method;
extern const ScreenStateFunc Gallery_UpdateOpen_method;

void Gallery_LoadAssets(char *s)
{
    Assets *a = ((Assets *)&g_GalleryText);
    ((Assets *)&g_GalleryText)->a = 0;
    a->b = 0;
    int loaded = LayoutRes_Load(s_interface_gallery_gallery_data_dat, 0x448, 1);
    void *task = s + 0x100;
    if (!loaded || !ResTable_Add(s_interface_gallery_gallery_mot_mob, 0x447) ||
        !TexBank_Load(s_interface_gallery_gallery_tex_txb, 0x2EE, 0))
        Gallery_SetState(task, Gallery_Unload_method, 0);
    if (!FileRef_Load(s_interface_gallery_msg_bin, &a->a, &a->b))
        Gallery_SetState(task, Gallery_Unload_method, 0);
    FileRef_Set(s + 0x1C4, ((Assets *)&g_GalleryText)->a, a->b);
    Gallery_SetState(task, Gallery_UpdateOpen_method, 0);
}

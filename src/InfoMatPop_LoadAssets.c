#include "game/funcs.h"
#include "game/protos.h"
typedef struct { void *left, *right; } Assets;
extern Assets g_InfoMatPopText;
extern const char D_089B7148[1], D_089B7168[1], D_089B7188[1], D_089B71A8[1];
extern void LayoutRes_CenterScripts(int);
unsigned char InfoMatPop_LoadAssets(void)
{
    Assets *assets = &g_InfoMatPopText;
    g_InfoMatPopText.left = 0;
    assets->right = 0;
    if (!LayoutRes_Load(D_089B7148, 0x412, 1))
        return 0;
    LayoutRes_CenterScripts(0x412);
    if (!ResTable_Add(D_089B7168, 0x412))
        return 0;
    if (!TexBank_Load(D_089B7188, 0x139, 0))
        return 0;
    int loaded = FileRef_Load(D_089B71A8, &assets->left, &assets->right);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}

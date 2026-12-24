#include "game/funcs.h"
typedef struct {void *a,*b;} Assets;
extern Assets g_GalleryText;
extern char D_089B6194[1],D_089B61B8[1],D_089B61DC[1],D_089B6200[1],Gallery_Unload_method[1],Gallery_UpdateOpen_method[1];
extern void Gallery_SetState(void *,char *,void *),FileRef_Set(void *,void *,void *);
void Gallery_LoadAssets(char *s)
{
    Assets *a=&g_GalleryText;
    g_GalleryText.a=0;a->b=0;
    int loaded=LayoutRes_Load(D_089B6194,0x448,1);
    void *task=s+0x100;
    if(!loaded || !ResTable_Add(D_089B61B8,0x447) || !TexBank_Load(D_089B61DC,0x2EE,0))
        Gallery_SetState(task,Gallery_Unload_method,0);
    if(!FileRef_Load(D_089B6200,&a->a,&a->b))
        Gallery_SetState(task,Gallery_Unload_method,0);
    FileRef_Set(s+0x1C4,g_GalleryText.a,a->b);
    Gallery_SetState(task,Gallery_UpdateOpen_method,0);
}

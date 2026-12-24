#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/file_buf_funcs.h"
#include "game/gallery_funcs.h"
#include "game/gallery_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char Gallery_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void Gallery_Dtor(GalleryScreen *screen, int f)
{
    if (screen) {
        screen->vtable = (void *)Gallery_vtable;
        FileBuf_Dtor((int)((char *)&screen->text), 2);
        Layout_Dtor(((char *)&screen->indicator), 2);
        GalleryState_Dtor(((char *)&screen->state), 2);
        Surface_Dtor(&screen->image, 2);
        Layout_Delete(&screen->layout, 2);
        Task_Dtor((Task *)screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}

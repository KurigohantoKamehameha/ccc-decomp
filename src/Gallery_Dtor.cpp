#include "game/layout.h"
#include "game/gallery_screen.h"
extern "C" char Gallery_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Surface_Dtor(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void GalleryState_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void Gallery_Dtor(struct GalleryScreen *screen, int f)
{
    if (screen) {
        screen->vtable = (void *)Gallery_vtable;
        FileBuf_Dtor(((char *)&screen->text), 2);
        Layout_Dtor(((char *)&screen->indicator), 2);
        GalleryState_Dtor(((char *)&screen->state), 2);
        Surface_Dtor(((char *)&screen->image), 2);
        Layout_Delete(((char *)&screen->layout), 2);
        Task_Dtor(screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}

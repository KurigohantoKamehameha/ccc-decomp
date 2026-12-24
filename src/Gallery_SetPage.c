#include "game/gallery.h"
#include "game/funcs.h"
#include "game/layout.h"

extern int g_GalleryPage01Part;
extern int Gallery_GetPageTable(Gallery *, int, GalleryPart **, int *);
extern int Layout_SetPartNamed(Layout *, int, int);
extern int Layout_SetPartImageNamed(Layout *, int, int);

void Gallery_SetPage(Gallery *gallery, int page)
{
    GalleryPart *parts = 0;
    int count = 0;
    if (!Gallery_GetPageTable(gallery, page, &parts, &count)) return;
    Layout *layout = &gallery->layout;
    int pageBase = 0x1340017;
    Layout_SetPartNamed(layout, g_GalleryPage01Part, page + pageBase);
    int i;
    for (i = 0; i < count; ++i) {
        GalleryPart *part = &parts[i];
        int name = part->name;
        int found = 0;
        int j;
        for (j = 0; j < part->count; ++j) {
            GalleryChoice *choice = &part->choices[j];
            int resource = choice->resource;
            if (choice->flag >= 0 && Flag_Get(choice->flag)) {
                Layout_SetPartImageNamed(layout, name, resource);
                found = 1;
                break;
            }
            if (resource == 0x2EE002B) {
                Layout_SetPartImageNamed(layout, name, resource);
                found = 1;
                break;
            }
        }
        if (!found) Layout_SetPartImageNamed(layout, name, 0x2EE0005);
    }
}

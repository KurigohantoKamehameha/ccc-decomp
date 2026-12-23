#include "game/gallery.h"
#include "game/funcs.h"
#include "game/layout.h"

extern int D_08A289A4;
extern int func_0887A0A0(Gallery *, int, GalleryPart **, int *);
extern int Layout_SetPartNamed(Layout *, int, int);
extern int Layout_SetPartImageNamed(Layout *, int, int);

void func_08879F28(Gallery *gallery, int page)
{
    GalleryPart *parts = 0;
    int count = 0;
    if (!func_0887A0A0(gallery, page, &parts, &count)) return;
    Layout *layout = &gallery->layout;
    int pageBase = 0x1340017;
    Layout_SetPartNamed(layout, D_08A289A4, page + pageBase);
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

#include "game/panel_surface.h"

typedef struct GalleryChoice {
    int flag;
    int resource;
    char pad08[12];
} GalleryChoice;

typedef struct GalleryPart {
    int name;
    int f4;
    GalleryChoice *choices;
    int count;
    int f10;
} GalleryPart;

#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/flag_funcs.h"
#include "game/gallery_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern int g_GalleryPage01Part;

void Gallery_SetPage(GalleryScreen *gallery, int page)
{
    GalleryPart *parts = 0;
    int count = 0;
    if (!Gallery_GetPageTable(gallery, page, &parts, &count))
        return;
    Layout *layout = &gallery->layout;
    int pageBase = 0x1340017;
    Layout_SetPartNamed(layout, (const char *)g_GalleryPage01Part, page + pageBase);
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
                Layout_SetPartImageNamed(layout, (const char *)name, resource);
                found = 1;
                break;
            }
            if (resource == 0x2EE002B) {
                Layout_SetPartImageNamed(layout, (const char *)name, resource);
                found = 1;
                break;
            }
        }
        if (!found)
            Layout_SetPartImageNamed(layout, (const char *)name, 0x2EE0005);
    }
}
}

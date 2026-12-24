#ifndef GAME_GALLERY_GLOBALS_H
#define GAME_GALLERY_GLOBALS_H

#include "game/asset_buffer.h"

typedef struct GalleryScreen GalleryScreen;

#ifdef __cplusplus
extern "C" {
#endif
extern GalleryScreen *g_Gallery;
extern AssetBuffer g_GalleryText;
extern char Gallery_vtable[];
#ifdef __cplusplus
}
#endif

#endif

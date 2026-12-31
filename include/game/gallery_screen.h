#ifndef GAME_GALLERY_SCREEN_H
#define GAME_GALLERY_SCREEN_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/gallery_tex_list.h"
#include "game/file_ref.h"

typedef struct GalleryScreenParams {
    int column;
    int row;
    int image;
    int motion;
    int option;
    int index;
    int voice;
    unsigned char active;
    ByteFlag variant;
#ifdef __cplusplus
    GalleryScreenParams() {}
    GalleryScreenParams(const GalleryScreenParams &o) : column(o.column), row(o.row), image(o.image), motion(o.motion), option(o.option), index(o.index), voice(o.voice), active(o.active), variant(o.variant) {}
    int Index() const { return column * 2 + row; }
#endif
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const GalleryScreenParams &o) const { return column == o.column && row == o.row && image == o.image && motion == o.motion && option == o.option && index == o.index && voice == o.voice && active == o.active && variant == o.variant; }
    bool operator!=(const GalleryScreenParams &o) const { return !(*this == o); }
#endif
} GalleryScreenParams;

typedef struct GalleryScreen {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Surface image;
    ScreenState state;
    GalleryScreenParams params;
    char pad134[0xC];
    Layout indicator;
    int f1A0;
    GalleryTexList textures;
    FileRef text;
    int voiceId;
    int delay;
    char pad1D8[0x8];
} GalleryScreen;

#endif

#ifndef GAME_GALLERY_H
#define GAME_GALLERY_H

#include "game/ref.h"
#include "game/gallery_tex_list.h"
#include "game/layout.h"
#include "game/panel_surface.h"

typedef struct GallerySelection {
    int first, second, image, motion, option, index, voice;
    unsigned char active, variant;
} GallerySelection;

typedef struct GallerySequence {
    char pad00[0x10];
    int phase;
    GallerySelection selection;
} GallerySequence;

typedef struct Gallery {
    char pad00[0x50];
    Layout layout;
    Surface surface;
    GallerySequence sequence;
    char pad134[0x70];
    GalleryTexList texList;
    char pad1C4[0xC];
    int voiceId;
    int delay;
} Gallery;

typedef struct GalleryChoice {
    int flag;
    int resource;
    char pad08[12];
} GalleryChoice;

typedef struct GalleryPart {
    int name;
    int f4;
    REF(GalleryChoice) choices;
    int count;
    int movie;
} GalleryPart;

#endif

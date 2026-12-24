extern "C" {
#include "game/layout_funcs.h"
}

struct GallerySelection {
    int first;
    int second;
    int image;
    int motion;
    int option;
    int index;
    int voice;
    unsigned char active;
    unsigned char variant;
};

struct Sequence {
    char pad00[0x10];
    int phase;
    GallerySelection selection;
};

struct StateHandler;

struct Gallery {
    char pad00[0x50];
    Layout layout;
    char padB0[0x50];
    Sequence sequence;
};

extern "C" {
extern const StateHandler Gallery_UpdateSelect_method;
extern int Layout_IsMotionStop(Layout *);
extern int Layout_GetFrame(Layout *);
extern void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
extern void Gallery_SetPage(Gallery *, int);
extern void Gallery_SetParam(Sequence *, const GallerySelection *);
extern void Gallery_SetPhase(Sequence *, int);
extern void Gallery_SetState(Sequence *, const StateHandler *, unsigned char);
}

namespace {

struct TransitionSelection {
    GallerySelection selection;

    explicit TransitionSelection(const GallerySelection &source)
    {
        selection.first = source.first;
        selection.second = source.second;
        selection.image = source.image;
        selection.motion = source.motion;
        selection.option = source.option;
        selection.index = source.index;
        selection.voice = source.voice;
        selection.variant = source.variant;
    }
};

} // namespace

extern "C" void Gallery_UpdatePrevPage(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0: {
        GallerySelection selection;
        selection.first = gallery->sequence.selection.first;
        selection.second = gallery->sequence.selection.second;
        selection.image = gallery->sequence.selection.image;
        selection.motion = gallery->sequence.selection.motion;
        selection.option = gallery->sequence.selection.option;
        selection.index = gallery->sequence.selection.index;
        selection.voice = gallery->sequence.selection.voice;
        selection.variant = gallery->sequence.selection.variant;
        selection.active = 0;
        Sequence *sequence = &gallery->sequence;
        Gallery_SetParam(sequence, &selection);
        Layout_PlayMotion(&gallery->layout, 5, 1, 0);
        Gallery_SetPhase(sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &gallery->layout;
        if (Layout_GetFrame(layout) == 4) {
            GallerySelection selection;
            selection.image = gallery->sequence.selection.image;
            selection.motion = gallery->sequence.selection.motion;
            selection.index = gallery->sequence.selection.index;
            selection.voice = gallery->sequence.selection.voice;
            selection.active = gallery->sequence.selection.active;
            selection.variant = gallery->sequence.selection.variant;
            selection.first = selection.image;
            selection.second = selection.motion;
            selection.option = selection.index;
            Gallery_SetPage(gallery, selection.index);
            Gallery_SetParam(&gallery->sequence, &selection);
        }
        if (Layout_IsMotionStop(layout)) {
            TransitionSelection next(gallery->sequence.selection);
            next.selection.active = 1;
            Sequence *sequence = &gallery->sequence;
            Gallery_SetParam(sequence, &next.selection);
            Layout_TryPlayMotion(layout, 1, 1, 0);
            Gallery_SetState(sequence, &Gallery_UpdateSelect_method, 0);
        }
        break;
    }
    }
}

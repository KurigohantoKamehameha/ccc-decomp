#ifndef GAME_PRIM_FILTER_H
#define GAME_PRIM_FILTER_H

// Which copy of the screen the next filter primitive samples; the first two last one frame.
enum PrimFilterFlag {
    PRIM_FILTER_BLUR_ONCE = 1,
    PRIM_FILTER_COPY_ONCE = 2,
    PRIM_FILTER_BLUR = 4
};

#endif

#ifndef GAME_VRAM_H
#define GAME_VRAM_H

// Offsets in video memory. The two frames take turns; WORK is the area the screen effects draw in.
enum VramOffset {
    VRAM_FRAME0 = 0,
    VRAM_FRAME1 = 0x44000,
    VRAM_DEPTH = 0x88000,
    VRAM_WORK = 0xCC000,
    VRAM_WORK_8888 = 0x154000
};

#endif

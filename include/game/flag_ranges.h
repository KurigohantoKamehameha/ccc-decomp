#ifndef GAME_FLAG_RANGES_H
#define GAME_FLAG_RANGES_H

// Where the flags of each kind start. Most kinds have a fixed number of flags per area (Area_GetSaveIndex).
enum FlagRange {
    FLAGS_RARE_TREASURE = 0x8E9,
    FLAGS_TREASURE = 0xA79,
    FLAGS_OBJECT_TAKEN = 0xE39,
    FLAGS_SHIELD_LV1 = 0x1019,
    FLAGS_SHIELD_LV2 = 0x107D,
    FLAGS_SHIELD_LV3 = 0x10E1,
    FLAGS_FLOOR_OBJECT = 0x1145,
    FLAGS_JINAKO_DOOR = 0x115D,
    FLAGS_SWITCH = 0x1240,
    FLAGS_SWITCH_AREA_110 = 0x12BF,
    FLAGS_DOOR = 0x12D6,
    FLAGS_DOOR_AREA_110 = 0x13EA,
    FLAGS_OBJECT = 0x14B7
};

#endif

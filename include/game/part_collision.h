#ifndef GAME_PART_COLLISION_H
#define GAME_PART_COLLISION_H


typedef struct PartCollision {
    int owner;
    void *data;
    void *collision;
} PartCollision;

#endif

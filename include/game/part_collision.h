#ifndef GAME_PART_COLLISION_H
#define GAME_PART_COLLISION_H

struct FieldObj;

typedef struct PartCollision {
    struct FieldObj *owner;
    void *data;
    void *collision;
} PartCollision;

#endif

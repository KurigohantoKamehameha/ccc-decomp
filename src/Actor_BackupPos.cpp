#include "game/actor.h"
Actor;

extern "C" void* Actor_BackupPos(Actor* p0){ p0->position.x = p0->pos.x; p0->position.y = p0->pos.y; p0->position.z = p0->pos.z; return (void*)((char*)p0 + 2592); }

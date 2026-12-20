#include "game/actor.h"
Actor;

extern "C" void* Actor_BackupPos(Actor* p0){ p0->target.x = p0->pos.x; p0->target.y = p0->pos.y; p0->target.z = p0->pos.z; return (void*)((char*)p0 + 2592); }

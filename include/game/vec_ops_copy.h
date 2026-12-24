#ifndef GAME_VEC_OPS_COPY_H
#define GAME_VEC_OPS_COPY_H

#include "game/vec_ops_macros.h"

// The original keeps the results of these in a Vec3Copy.
VEC3_COPY(Pos3W, Vec3Copy)
VEC3_COPY(Vec3WA, Vec3Copy)
VEC3_COPY(Vec3W, Vec3Copy)
VEC3_COPY(Vec3A, Vec3Copy)
VEC3_OPS_PLAIN(Pos3W, Vec3Copy)
VEC3_OPS_PLAIN(Vec3WA, Vec3Copy)
VEC3_OPS_PLAIN(Vec3W, Vec3Copy)

#endif

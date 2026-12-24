#ifndef GAME_VEC_OPS_A_H
#define GAME_VEC_OPS_A_H

#include "game/vec_ops_macros.h"

// The original keeps the results of these in a Vec3A.
VEC3_COPY(Pos3W, Vec3A)
VEC3_COPY(Vec3WA, Vec3A)
VEC3_COPY(Vec3W, Vec3A)
VEC3_COPY(Vec3Copy, Vec3A)
VEC3_OPS_PLAIN(Pos3W, Vec3A)
VEC3_OPS_PLAIN(Vec3WA, Vec3A)
VEC3_OPS_PLAIN(Vec3W, Vec3A)

#endif

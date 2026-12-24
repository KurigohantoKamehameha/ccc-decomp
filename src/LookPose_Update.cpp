#include "game/look_pose.h"
#include "game/libc_funcs.h"
#include "game/look_pose_funcs.h"

extern "C" {
extern int g_LookPoseIdsA[1];
extern int g_LookPoseIdsB[1];

bool LookPose_Update(LookPose *pose, Mat4 *a, Mat4 *b, Mat4 *c, int id, unsigned char force)
{
    if (id < 0)
        return 0;
    if (force) {
        int ok = 1;
        for (unsigned int i = 0; i < 6; i++)
            if (g_LookPoseIdsA[i] == id) {
                ok = 0;
                break;
            }
        for (unsigned int i = 0; i < 3; i++)
            if (g_LookPoseIdsB[i] == id) {
                ok = 0;
                break;
            }
        if (ok == 1) {
            memcpy(&pose->current[0], a, 0x40);
            memcpy(&pose->current[1], b, 0x40);
            memcpy(&pose->current[2], c, 0x40);
            memcpy(&pose->current[3], a, 0x40);
            memcpy(&pose->current[4], b, 0x40);
            memcpy(&pose->current[5], c, 0x40);
        }
    }
    int cur = pose->id;
    if (cur < 0) {
        int ok = 1;
        for (unsigned int i = 0; i < 6; i++)
            if (g_LookPoseIdsA[i] == id) {
                ok = 0;
                break;
            }
        for (unsigned int i = 0; i < 3; i++)
            if (g_LookPoseIdsB[i] == id) {
                ok = 0;
                break;
            }
        if (ok != 1)
            return 0;
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        memcpy(&pose->current[3], a, 0x40);
        memcpy(&pose->current[4], b, 0x40);
        memcpy(&pose->current[5], c, 0x40);
        pose->id = id;
        return 1;
    }
    int hit = 0, old = 0;
    for (unsigned int i = 0; i < 6; i++)
        if (id == g_LookPoseIdsA[i]) {
            hit = 1;
            break;
        }
    for (unsigned int i = 0; i < 6; i++)
        if (cur == g_LookPoseIdsA[i]) {
            old = 1;
            break;
        }
    if (hit == 1 && old == 0) {
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        pose->id = id;
        return 1;
    }
    if (hit == 0 && old == 1) {
        memcpy(&pose->current[0], &pose->current[3], 0x40);
        memcpy(&pose->current[1], &pose->current[4], 0x40);
        memcpy(&pose->current[2], &pose->current[5], 0x40);
        return 1;
    }
    int hit2 = 0, old2 = 0;
    for (unsigned int i = 0; i < 3; i++)
        if (id == g_LookPoseIdsB[i]) {
            hit2 = 1;
            break;
        }
    for (unsigned int i = 0; i < 3; i++)
        if (cur == g_LookPoseIdsB[i]) {
            old2 = 1;
            break;
        }
    if (hit2 == 1 && old2 == 0) {
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        pose->id = id;
        return 1;
    }
    if (hit2 == 0 && old2 == 1) {
        memcpy(&pose->current[0], &pose->current[3], 0x40);
        memcpy(&pose->current[1], &pose->current[4], 0x40);
        memcpy(&pose->current[2], &pose->current[5], 0x40);
        return 1;
    }
    return 0;
}
}

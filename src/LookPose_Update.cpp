extern "C" {
typedef struct { int m[16]; } Mat; typedef struct { Mat m[6]; int id; } Anim;
extern int g_LookPoseIdsA[1]; extern int g_LookPoseIdsB[1]; void *memcpy(void *, const void *, unsigned int);
bool LookPose_Update(Anim *o, Mat *a, Mat *b, Mat *c, int id, unsigned char force)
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
            memcpy(&o->m[0], a, 0x40);
            memcpy(&o->m[1], b, 0x40);
            memcpy(&o->m[2], c, 0x40);
            memcpy(&o->m[3], a, 0x40);
            memcpy(&o->m[4], b, 0x40);
            memcpy(&o->m[5], c, 0x40);
        }
    }
    int cur = o->id;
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
        memcpy(&o->m[0], a, 0x40);
        memcpy(&o->m[1], b, 0x40);
        memcpy(&o->m[2], c, 0x40);
        memcpy(&o->m[3], a, 0x40);
        memcpy(&o->m[4], b, 0x40);
        memcpy(&o->m[5], c, 0x40);
        o->id = id;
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
        memcpy(&o->m[0], a, 0x40);
        memcpy(&o->m[1], b, 0x40);
        memcpy(&o->m[2], c, 0x40);
        o->id = id;
        return 1;
    }
    if (hit == 0 && old == 1) {
        memcpy(&o->m[0], &o->m[3], 0x40);
        memcpy(&o->m[1], &o->m[4], 0x40);
        memcpy(&o->m[2], &o->m[5], 0x40);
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
        memcpy(&o->m[0], a, 0x40);
        memcpy(&o->m[1], b, 0x40);
        memcpy(&o->m[2], c, 0x40);
        o->id = id;
        return 1;
    }
    if (hit2 == 0 && old2 == 1) {
        memcpy(&o->m[0], &o->m[3], 0x40);
        memcpy(&o->m[1], &o->m[4], 0x40);
        memcpy(&o->m[2], &o->m[5], 0x40);
        return 1;
    }
    return 0;
}
}

#include "game/vec.h"

typedef struct Node { char pad[4]; void *bone; void *key; } Node;
typedef struct Joint { char pad[0x134]; Vec3 rot; } Joint;
typedef struct Cam { char pad[0xF8]; void *skel; } Cam;
Cam *func_08944184(void);
int func_089560C8(void *);
int func_089560D4(void *);
int func_089560B4(void *);
float func_08946C30(void);
void func_08940EEC(Mat4A *, float);
void func_08940EAC(Mat4A *, float *);
void func_08940FC4(Mat4A *, float *);
void func_08940F38(Mat4A *, float *);
void sceVfpuMatrix4Rot(Mat4A *, Mat4A *, Vec3 *);
void func_08946F6C(Mat4A *, Mat4A *, Mat4A *);
void func_08944084(Mat4A *, void *, int);
void func_08942378(Node *n, Mat4A *out, Joint *j, float *val, Mat4A *m)
{
    Cam *c = func_08944184();
    int id;
    switch (func_089560C8(n->key)) {
    case 0:
        func_08940EEC(out, func_08946C30() * *val);
        break;
    case 1:
        func_08940EEC(out, *val);
        break;
    case 2:
        func_08940EAC(out, val);
        break;
    case 3:
        func_08940FC4(out, val);
        break;
    case 4:
        func_08940F38(out, val);
        break;
    }
    if (func_089560D4(n->key)) {
        id = func_089560B4(n->bone);
        switch (id) {
        case 6:
            if (j) {
                sceVfpuMatrix4Rot(m, m, &j->rot);
                func_08946F6C(out, out, m);
            }
            break;
        case 0x15:
        case 0x16:
            if (c->skel)
                func_08946F6C(out, out, m);
            break;
        default:
            if ((unsigned int)id >= 0x1A && (unsigned int)id < 0x402 && c->skel) {
                Mat4A t;
                func_08944084(&t, c->skel, id - 0x1A);
                func_08946F6C(out, out, &t);
            }
            break;
        }
    }
    if (m)
        func_08946F6C(out, out, m);
}

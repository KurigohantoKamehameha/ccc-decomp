typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) M4 { float m[16]; } M4;
typedef struct Node { char pad[4]; void *bone; void *key; } Node;
typedef struct Joint { char pad[0x134]; V3 rot; } Joint;
typedef struct Cam { char pad[0xF8]; void *skel; } Cam;
Cam *func_08944184(void);
int func_089560C8(void *);
int func_089560D4(void *);
int func_089560B4(void *);
float func_08946C30(void);
void func_08940EEC(M4 *, float);
void func_08940EAC(M4 *, float *);
void func_08940FC4(M4 *, float *);
void func_08940F38(M4 *, float *);
void sceVfpuMatrix4Rot(M4 *, M4 *, V3 *);
void func_08946F6C(M4 *, M4 *, M4 *);
void func_08944084(M4 *, void *, int);
void func_08942378(Node *n, M4 *out, Joint *j, float *val, M4 *m)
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
                M4 t;
                func_08944084(&t, c->skel, id - 0x1A);
                func_08946F6C(out, out, &t);
            }
            break;
        }
    }
    if (m)
        func_08946F6C(out, out, m);
}

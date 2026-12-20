extern "C" {

typedef struct {
    float x, y, z;
} Vec3;
struct __attribute__((aligned(16))) Vec3A {
    float x, y, z;
};
typedef struct {
    char pad00[0xEC];
    int fEC;
    char padF0[0x80];
    Vec3A f170;
    char pad180[0x14];
    float f194;
} FieldObj;
struct Node {
    FieldObj *val;
    Node *next;
    Node *begin() { return next; }
    Node *end() { return this; }
};
typedef struct {
    char pad00[0x230];
    Node list;
} FieldList;
typedef struct {
    char pad00[0x108];
    Vec3 f108;
    Vec3 f114;
} Effect;
extern FieldList *g_FieldObjLists[4];
extern void *g_Sound;
extern int Field_HasFlag(int);
extern int func_088DF4D4(FieldObj *, FieldObj *);
extern Effect *func_089566C4(int, int);
extern void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *);
extern void Vfpu_Vec3Scale(Vec3A *, const Vec3A *, float);
extern void Vfpu_Vec3Add(Vec3A *, const Vec3A *, const Vec3A *);
extern void Sound_PlaySeIndex(void *, int, bool, int, int, int);
static inline Vec3A &Sub(Vec3A &o, const Vec3A &a, const Vec3A &b) {
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}
static inline Vec3A &Scale(Vec3A &o, const Vec3A &a, float s) {
    Vec3A r;
    Vfpu_Vec3Scale(&r, &a, s);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}
static inline Vec3A &Add(Vec3A &o, const Vec3A &a, const Vec3A &b) {
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}
void func_088DD20C(void) {
    if (Field_HasFlag(0x10000000) != 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        for (Node *it1 = g_FieldObjLists[i]->list.begin(); it1 != g_FieldObjLists[i]->list.end(); it1 = it1->next) {
            FieldObj *s3 = it1->val;
            if ((s3->fEC & 0x410200) || !(s3->fEC & 0x100)) {
                continue;
            }
            for (int j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                for (Node *it2 = g_FieldObjLists[j]->list.begin(); it2 != g_FieldObjLists[j]->list.end(); it2 = it2->next) {
                    FieldObj *s1 = it2->val;
                    if ((s1->fEC & 0x410200) || !(s1->fEC & 0x100)) {
                        continue;
                    }
                    if (func_088DF4D4(s3, s1)) {
                        Effect *s0 = func_089566C4(0x1008000, 1);
                        if (s0) {
                            Vec3A p, s, d;
                            Sub(d, s1->f170, s3->f170);
                            Scale(s, d, 0.5f);
                            Add(p, s3->f170, s);
                            Vec3 pos = *(Vec3 *)&p;
                            Vec3 *ppos = &pos;
                            pos.y -= 0.75f;
                            Vec3 rot;
                            Vec3 *prot = &rot;
                            rot.x = 0.0f;
                            rot.y = s3->f194;
                            rot.z = 0.0f;
                            s0->f108 = pos;
                            s0->f114 = rot;
                        }
                        bool b = false;
                        Sound_PlaySeIndex(g_Sound, 0x60, b, 0, 0x7F, 0x40);
                        s3->fEC |= 0x200;
                        s1->fEC |= 0x200;
                    }
                }
            }
        }
    }
}

}

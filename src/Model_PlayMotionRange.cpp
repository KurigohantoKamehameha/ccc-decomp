extern "C" {

typedef struct ObjFB {
    char pad0[0x114];
    float f114;
    float f118;
    float f11C;
    float f120;
} ObjFB;
int Model_PlayMotion(ObjFB *, int, int, unsigned char, unsigned char, float);
void Model_PlayMotionRange(ObjFB *o, int a1, int a2, unsigned char a3, unsigned char a4, float f0, float f1, float f2, float f3) {
    Model_PlayMotion(o, a1, a2, a3, a4, f0);
    o->f11C = f2;
    o->f114 = f0;
    o->f118 = f1;
    if (a4 != 0 && f3 >= 0.0f) {
        o->f120 = f3;
    }
}

}

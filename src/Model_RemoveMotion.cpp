struct S {
    int a8[0x20];
    int motion;
    int pad84;
    int motionCount;
    int motions[32];
};

extern "C" void Model_RemoveMotion(S *s, int v)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (s->motions[i] == v) {
            s->motions[i] = 0;
            if (s->motion == v)
                s->motion = 0;
            s->motionCount--;
            return;
        }
    }
}

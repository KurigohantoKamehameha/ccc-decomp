struct Motion;

struct Model {
    int a8[0x20];
    int motion;
    int pad84;
    int motionCount;
    int motions[32];
};

extern "C" void Model_RemoveMotion(Model *model, Motion *v)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (model->motions[i] == (int)v) {
            model->motions[i] = 0;
            if (model->motion == (int)v)
                model->motion = 0;
            model->motionCount--;
            return;
        }
    }
}

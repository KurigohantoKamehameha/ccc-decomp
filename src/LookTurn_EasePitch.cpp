struct AngleInterpolation {
    float originAngle;
    float value;
    int f8;
    float targetAngle;
    int limit;
    int frame;
    char pad18[0x10];
    int firstMode;
    int secondMode;
};

extern "C" float Angle_Diff(float, float);
extern "C" float LookTurn_Ease(AngleInterpolation *);

static inline int NextFrame(const int &current, const int &limit)
{
    int frame;
    if (current < limit) {
        frame = current + 1;
    } else {
        frame = limit;
    }
    return frame;
}

extern "C" void LookTurn_EasePitch(AngleInterpolation *object, int mode, unsigned char enabled)
{
    if (enabled && object->frame < object->limit) {
        float sample = Angle_Diff(object->targetAngle, object->originAngle);
        object->secondMode = mode;
        if (mode == 1) {
            float bound = LookTurn_Ease(object);
            object->value = bound;
            if (sample <= object->value) {
                object->value = sample;
            }
        } else if (mode == 0) {
            float bound = LookTurn_Ease(object);
            object->value = bound;
            if (!(sample < object->value)) {
                object->value = sample;
            }
        }
        object->frame = NextFrame(object->frame, object->limit);
    }
}

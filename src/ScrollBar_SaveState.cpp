struct Snapshot {
    int word00;
    int word04;
    int word08;
    int word0C;
    float value10;
    float value14;
    float value18;
    float value1C;
    float value20;
    float value24;
    int word28;
    int word2C;
    int word30;
    int word34;
    int word38;
    int word3C;
};

struct SnapshotState {
    Snapshot current;
    Snapshot saved;
    unsigned char active;
};

extern "C" void ScrollBar_SaveState(SnapshotState *state)
{
    state->saved = state->current;
    state->active = 1;
}

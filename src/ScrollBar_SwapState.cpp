extern "C" {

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

void ScrollBar_SwapState(SnapshotState *state)
{
    Snapshot previous = state->current;
    state->current = state->saved;
    state->saved = previous;
}

}

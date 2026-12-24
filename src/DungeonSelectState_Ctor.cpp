struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF current;
    struct PMF previous;
    int phase;
    int cursor;
    int choice;
    unsigned char finished;
};
extern "C" struct PMF D_089BCA00;

extern "C" struct O *DungeonSelectState_Ctor(struct O *s)
{
    s->current = D_089BCA00;
    s->previous = D_089BCA00;
    s->phase = 0;
    s->cursor = 0;
    s->choice = 0;
    s->finished = 0;
    return s;
}

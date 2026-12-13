extern "C" int rand(void);

namespace {

struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

}

struct Actor {
    char pad00[0x14];
    int soundGroup;
};
extern "C" int func_08815EF0(int, int, int, int, int);

extern "C" void func_0881AFD4(Actor *actor, int type)
{
    int cue = -1;
    switch (type) {
    case 0: {
        Random random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 16;
        } else if (roll < 66) {
            cue = 17;
        } else {
            cue = 18;
        }
        break;
    }
    case 1:
        cue = 19;
        break;
    case 2: {
        Random random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 13;
        } else if (roll < 66) {
            cue = 14;
        } else {
            cue = 15;
        }
        break;
    }
    }
    if (cue != -1) {
        func_08815EF0(actor->soundGroup, cue, 0, 0x7F, 0x40);
    }
}

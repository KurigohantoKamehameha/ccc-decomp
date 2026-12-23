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

extern "C" void Random_ShuffleInts(int *values, int count)
{
    Random random;
    int index = 0;
    if (index < count) {
        do {
            int j = random.Next() % count;
            int original = values[index];
            int other = values[j];
            values[j] = original;
            values[index] = other;
            ++index;
        } while (index < count);
    }
}

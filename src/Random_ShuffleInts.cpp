#include "game/rng.h"
extern "C" int rand(void);

namespace {


}

extern "C" void Random_ShuffleInts(int *values, int count)
{
    Rng random;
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

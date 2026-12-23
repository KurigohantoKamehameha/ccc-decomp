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

extern "C" int InfoRank_RollShownCount(int rank)
{
    Random random;
    int result;
    switch (rank) {
    case 0: result = 0; break;
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = random.Next() % 100 < 50 ? 2 : 3; break;
    case 4: result = 3; break;
    case 5: result = random.Next() % 100 < 50 ? 3 : 4; break;
    case 6: result = random.Next() % 100 < 50 ? 4 : 5; break;
    case 7: {
        int roll = random.Next() % 100;
        result = roll < 40 ? 4 : (roll < 80 ? 5 : 6);
        break;
    }
    case 8: {
        int roll = random.Next() % 100;
        result = roll < 20 ? 4 : (roll < 33 ? 5 : (roll < 66 ? 5 : 6));
        break;
    }
    default: result = 6; break;
    }
    return result;
}

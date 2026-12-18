extern "C" {

struct Counter;
struct Pairs {
    const char *secondTens, *secondOnes;
    const char *firstTens, *firstOnes;
};

struct Labels {
    char pad00[0x4C];
    Pairs pairs;
};

extern Labels D_08A285FC;
extern void func_08858AD0(Counter *, int, const char *, const char *);

static inline void Clamp(int &value, const int &low, const int &high)
{
    if (value < low) value = low;
    else if (high < value) value = high;
}

void func_08858A1C(Counter *counter, int first, int second)
{
    Clamp(first, 0, 99);
    Clamp(second, 0, 99);
    Pairs labels;
    labels.secondTens = D_08A285FC.pairs.secondTens;
    labels.secondOnes = D_08A285FC.pairs.secondOnes;
    labels.firstTens = D_08A285FC.pairs.firstTens;
    labels.firstOnes = D_08A285FC.pairs.firstOnes;
    func_08858AD0(counter, first, labels.firstTens, labels.firstOnes);
    func_08858AD0(counter, second, labels.secondTens, labels.secondOnes);
}

}

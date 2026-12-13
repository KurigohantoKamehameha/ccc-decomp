namespace {
struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
    DigitSize(float w, float h) : width(w), height(h) {}
};
struct Position {
    float x;
    float y;
};
}
extern "C" const int D_089B5004[10];
extern "C" void func_08894350(const int *, const DigitSize *, const Position *,
                             int, int, int, int, int, int, unsigned char, int);
extern "C" void func_08875B88(void *, const Position *position, int number, int layer)
{
    if (number >= 0) {
        static DigitSize size(12.0f, 16.0f);
        func_08894350(D_089B5004, &size, position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}

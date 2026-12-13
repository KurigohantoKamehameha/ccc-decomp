typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Counter { char pad[0x180]; Layout layout; };
extern "C" char D_1340038[];
extern "C" Color func_088B79C0(Layout *, const char *);
extern "C" void func_088B7A2C(Layout *, const char *, Color);
extern "C" void func_088B6F70(Layout *, const char *, const char *);
extern "C" void func_08858AD0(Counter *counter, int value, const char *tens, const char *ones)
{
    Layout *layout = &counter->layout;
    Color color = func_088B79C0(layout, ones);
    int high = value / 10;
    func_088B6F70(layout, tens, D_1340038 + high);
    Color highColor = color;
    if (high == 0) {
        highColor = func_088B79C0(layout, tens);
    }
    func_088B7A2C(layout, tens, highColor);
    int low = value % 10;
    func_088B6F70(layout, ones, D_1340038 + low);
    Color lowColor = color;
    if (low == 0) {
        lowColor = func_088B79C0(layout, ones);
    }
    func_088B7A2C(layout, ones, lowColor);
}

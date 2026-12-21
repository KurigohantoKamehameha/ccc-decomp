typedef struct {int id,count,remaining; unsigned char a,b;} Entry;
extern void func_088A3D24(Entry *);
extern const int *func_088A481C(int);
extern int Flag_Get(int);
extern unsigned char func_088A490C(int),func_088A40A0(int);
void func_088A3FB4(Entry *out,int id)
{
    int i = 0;
    Entry data;
    func_088A3D24(&data);
    const int *flags = func_088A481C(id);
    int value = (id * 2);
    int aqcount = 0;
    int aOffset = value + id;
    if (flags) {
        for (i = 0; i<3; ++flags) {
            if (Flag_Get(*flags))
                ++aqcount;
            ++i;
        }
    }
    if (data.id == 8)
        aOffset -= 3;
    else
        aOffset += aqcount;
    data.a = func_088A490C(id);
    data.b = func_088A40A0(id);
    data.id = id;
    data.count = aqcount;
    data.remaining -= aOffset;
    *out = data;
}

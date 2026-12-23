typedef struct {int id,count,remaining; unsigned char a,b;} Entry;
extern void SgEntry_Ctor(Entry *);
extern const int *SgEntry_GetLevelFlags(int);
extern int Flag_Get(int);
extern unsigned char SgEntry_IsUnlocked(int),SgEntry_IsCleared(int);
void SgEntry_Get(Entry *out,int id)
{
    int i = 0;
    Entry data;
    SgEntry_Ctor(&data);
    const int *flags = SgEntry_GetLevelFlags(id);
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
    data.a = SgEntry_IsUnlocked(id);
    data.b = SgEntry_IsCleared(id);
    data.id = id;
    data.count = aqcount;
    data.remaining -= aOffset;
    *out = data;
}

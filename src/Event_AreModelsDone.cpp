typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 EventModel_IsDone(s32);
s32 EventRes_GetCount(s32, M2C_UNK);
s32 *EventRes_GetModel(s32, s32);

s32 Event_AreModelsDone(void *arg0)
{
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;

    var_s3 = 0;
    var_s2 = 0;
    var_s1 = 0;
    do {
        if ((M2C_FIELD(EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1), s32 *, 4) != 0) &&
            (*EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1) >= 0) &&
            (EventModel_IsDone(M2C_FIELD(EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1), s32 *, 4)) != 0)) {
            var_s2 += 1;
        }
        var_s1 += 1;
    } while (var_s1 < 0xA);
    if (var_s2 == EventRes_GetCount(M2C_FIELD(arg0, s32 *, 0x1C0), 0xA)) {
        var_s3 = 1;
    }
    return var_s3;
}

#ifdef __cplusplus
}
#endif

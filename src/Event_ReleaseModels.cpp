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
M2C_UNK EventModel_Release(s32);
s32 *EventRes_GetModel(s32, s32);

void Event_ReleaseModels(void *arg0)
{
    s32 var_s1;

    var_s1 = 0;
    do {
        if ((M2C_FIELD(EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1), s32 *, 4) != 0) &&
            (*EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1) >= 0)) {
            EventModel_Release(M2C_FIELD(EventRes_GetModel(M2C_FIELD(arg0, s32 *, 0x1C0), var_s1), s32 *, 4));
        }
        var_s1 += 1;
    } while (var_s1 < 0xA);
}

#ifdef __cplusplus
}
#endif

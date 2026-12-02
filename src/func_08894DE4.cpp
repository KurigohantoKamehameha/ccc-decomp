typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)

#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_08894F84(void *);
M2C_UNK Layout_PlayMotion(void *, M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_088B6C88(void *);
s32 func_0890B2F0();
M2C_UNK func_0890B758(s32);
M2C_UNK func_089A264C(void *, M2C_UNK *, M2C_UNK);
M2C_UNK func_089A268C(void *, M2C_UNK);
extern M2C_UNK D_089B8650;
extern M2C_UNK D_08AF5E18;

void func_08894DE4(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x86C);
    switch (temp_a0) {
    case 0:
        Layout_PlayMotion(((void *)((s8 *)arg0 + 0x50)), 1, 1, 0);
        func_089A268C(((void *)((s8 *)arg0 + 0x85C)), 1);
        func_0890B758((M2C_FIELD(&D_08AF5E18, s32 *, 0x58) != 0) & 0xFF);
        break;
    case 1:
        if ((func_088B6C88(((void *)((s8 *)arg0 + 0x50))) != 0) && (func_0890B2F0() == 0)) {
            func_089A264C(((void *)((s8 *)arg0 + 0x85C)), &D_089B8650, 0);
        }
        break;
    }
    func_08894F84(arg0);
}

#ifdef __cplusplus
}
#endif

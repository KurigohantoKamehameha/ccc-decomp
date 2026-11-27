/* 0x08808844 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;



/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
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

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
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
void * func_08808670(void *);
void func_0880C298(void *);
void * func_0880F4A4(void *);
void * func_0881051C(void *);
void * func_08812FE8(void *);
void * func_088130A0(void *);
void * func_088E3B70(void *);
void func_088E418C(void *);
void * func_088FB184(void *);
void * func_0893A6CC(void *);
int func_08988594(int, int, int, int);
void * func_0899FCCC(void *);
extern M2C_UNK D_08A2C498;

void *func_08808844(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x1C04) = &D_08A2C498;
    M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
    M2C_FIELD(arg0, s32 *, 0xF0) = 0;
    M2C_FIELD(arg0, s32 *, 0xF4) = -1;
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    func_0893A6CC(((void *)((s8 *)arg0 + 0x100)));
    func_0893A6CC(((void *)((s8 *)arg0 + 0x260)));
    func_088FB184(((void *)((s8 *)arg0 + 0x3F0)));
    func_088130A0(((void *)((s8 *)arg0 + 0x620)));
    func_0881051C(((void *)((s8 *)arg0 + 0x630)));
    func_08812FE8(((void *)((s8 *)arg0 + 0x8C0)));
    func_0880F4A4(((void *)((s8 *)arg0 + 0x8D0)));
    M2C_FIELD(arg0, s32 *, 0x90C) = 0;
    func_08808670(((void *)((s8 *)arg0 + 0x9A4)));
    func_08808670(((void *)((s8 *)arg0 + 0x9C4)));
    func_08808670(((void *)((s8 *)arg0 + 0x9E8)));
    M2C_FIELD(arg0, s32 *, 0xA9C) = 1;
    M2C_FIELD(arg0, s32 *, 0xAA0) = -1;
    func_08988594((s32) (((void *)((s8 *)arg0 + 0xAE0))), 4, 0x420, (s32) func_088E3B70);
    M2C_FIELD(arg0, s32 *, 0x1B8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B94) = 0;
    M2C_FIELD(arg0, s8 *, 0x1B98) = 0;
    M2C_FIELD(arg0, s32 *, 0x1BC0) = 0;
    func_08988594((s32) (((void *)((s8 *)arg0 + 0x1BE4))), 8, 4, (s32) func_0899FCCC);
    func_088E418C(((void *)((s8 *)arg0 + 0x910)));
    M2C_FIELD(arg0, void **, 0x910) = arg0;
    func_088E418C(((void *)((s8 *)arg0 + 0x91C)));
    M2C_FIELD(arg0, void **, 0x91C) = arg0;
    func_0880C298(arg0);
    M2C_FIELD(arg0, s32 *, 0x9A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x90C) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x8E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B90) = -1;
    M2C_FIELD(arg0, s32 *, 0x1B94) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif


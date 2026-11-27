/* 0x088AFA60 — matches SNC 1.2.7503.0 -O2. */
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
M2C_UNK func_088B69F4(s32);                         /* extern */
M2C_UNK func_088E46E4(M2C_UNK);                     /* extern */
M2C_UNK func_088E5754(M2C_UNK);                     /* extern */
M2C_UNK func_088F06EC(M2C_UNK);                     /* extern */
M2C_UNK func_0890C958(s32);                         /* extern */
M2C_UNK func_08954C00(s32);                         /* extern */
s32 func_089564A4();                                /* extern */
M2C_UNK func_089564D0();                            /* extern */
M2C_UNK func_0895668C(s32);                         /* extern */
M2C_UNK func_089A3EB4(void *, M2C_UNK *, M2C_UNK);  /* extern */
extern M2C_UNK D_089BAB28;
extern s32 D_08B655B0;

void func_088AFA60(void *arg0) {
    s32 temp_a0;
    u32 var_s3;
    void *var_s2;

    func_088B69F4(((void *)((s8 *)arg0 + 0xB0)));
    func_088B69F4(((void *)((s8 *)arg0 + 0x50)));
    if (func_089564A4() != 0) {
        func_089564D0();
    }
    var_s3 = 0;
    var_s2 = arg0;
    do {
        temp_a0 = M2C_FIELD(var_s2, s32 *, 0x130);
        if (temp_a0 != 0) {
            func_08954C00(temp_a0);
            M2C_FIELD(var_s2, s32 *, 0x130) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((s8 *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (D_08B655B0 != 0) {
        func_0895668C(D_08B655B0);
        func_0890C958(D_08B655B0);
    }
    func_088F06EC(0x198);
    func_088F06EC(0x197);
    func_088F06EC(0x196);
    func_088E5754(0x445);
    func_088E46E4(0x449);
    func_088E46E4(0x446);
    func_089A3EB4(((void *)((s8 *)arg0 + 0x110)), &D_089BAB28, 0);
}

#ifdef __cplusplus
}
#endif


/* 0x088B0260 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
M2C_UNK func_088B11F8(s32);                         /* extern */
M2C_UNK func_088B1630(s32);                         /* extern */
M2C_UNK func_088B18F0(s32);                         /* extern */
M2C_UNK func_088B2488(s32);                         /* extern */
M2C_UNK func_088B3518(s32);                         /* extern */
M2C_UNK func_088B40AC(s32);                         /* extern */
M2C_UNK func_088B6B04(s32);                         /* extern */
s32 func_089A416C(s32, M2C_UNK *);                  /* extern */
extern M2C_UNK D_089BACC8;
extern M2C_UNK D_089BACD0;
extern M2C_UNK D_089BACD8;

void func_088B0260(s32 arg0) {
    s32 temp_s1;

    func_088B6B04(arg0 + 0x50);
    temp_s1 = arg0 + 0xF8C;
    if ((func_089A416C(temp_s1, &D_089BACD0) != 0) || (func_089A416C(temp_s1, &D_089BACC8) != 0) || (func_089A416C(temp_s1, &D_089BACD8) != 0)) {
        func_088B2488(arg0);
        func_088B3518(arg0);
        func_088B40AC(arg0);
        func_088B11F8(arg0 + 0xB0);
        func_088B1630(arg0 + 0x360);
        func_088B18F0(arg0 + 0xB10);
    }
}

#ifdef __cplusplus
}
#endif


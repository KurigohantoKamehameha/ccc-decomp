/* 0x088DCE14 — matches SNC 1.2.7503.0 -O2. */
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
void func_088DEEB0(void *);
void func_088DF14C(void *);
s32 func_088DEF0C(void *);                          /* extern */
extern s32 D_08B5D228;
extern s32 D_08B64958;

void func_088DCE14(void) {
    s32 *var_s5;
    s32 temp_a0_2;
    s32 var_s6;
    void *temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s6 = 0;
    var_s5 = &D_08B64958;
    do {
        temp_a0 = *var_s5 + 0x230;
        var_s4 = M2C_FIELD(temp_a0, void **, 4);
        if (var_s4 != temp_a0) {
            do {
                temp_s3 = M2C_FIELD(var_s4, void **, 0);
                temp_a0_2 = M2C_FIELD(temp_s3, s32 *, 0xEC);
                var_s4 = M2C_FIELD(var_s4, void **, 4);
                if (!(temp_a0_2 & 0x8000) && (!(temp_a0_2 & 0x100000) || (D_08B5D228 == 0)) && !(temp_a0_2 & 0x10000)) {
                    func_088DF14C(temp_s3);
                    if (func_088DEF0C(temp_s3) == 0) {
                        func_088DEEB0(temp_s3);
                    }
                }
            } while (var_s4 != (*var_s5 + 0x230));
        }
        var_s6 += 1;
        var_s5 += 1;
    } while (var_s6 < 4);
}

#ifdef __cplusplus
}
#endif


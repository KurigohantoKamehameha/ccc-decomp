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
M2C_UNK func_0880555C(M2C_UNK *);
M2C_UNK func_08872C90();
M2C_UNK func_0888CE4C(s32);
M2C_UNK func_088B11C8(s32);
M2C_UNK func_088B1600(s32);
M2C_UNK func_088B18E8(s32);
M2C_UNK Layout_Release(s32);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK func_088E5754(M2C_UNK);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK func_089A40B0(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BACF8;
extern M2C_UNK D_08B655B8;

void func_088B0B0C(s32 arg0) {
    func_08872C90();
    func_088B11C8(arg0 + 0xB0);
    func_088B1600(arg0 + 0x360);
    func_088B18E8(arg0 + 0xB10);
    func_0888CE4C(arg0 + 0xF20);
    Layout_Release(arg0 + 0x50);
    func_0880555C(&D_08B655B8);
    TexBank_Free(0x136);
    func_088E5754(0x407);
    LayoutRes_Unload(0x407);
    func_089A40B0(arg0 + 0xF8C, &D_089BACF8, 0);
}

#ifdef __cplusplus
}
#endif

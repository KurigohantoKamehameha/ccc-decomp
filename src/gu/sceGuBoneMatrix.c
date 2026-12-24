typedef struct GuCtx { unsigned int *start; unsigned int *stall; unsigned int *current; } GuCtx;
typedef struct GuState { char pad0[0x48]; GuCtx *ctx; } GuState;
extern GuState D_08AF2C84;

void sceGuBoneMatrix(unsigned int index, const void *matrix)
{
    GuCtx *ctx = D_08AF2C84.ctx;
    unsigned int offset = index * 12 | 0x2A000000;
    unsigned int *p;

    p = ctx->current;
    __asm__ volatile(
        ".set push\n.set noreorder\n"
        "sw %[e],0(%[p])\n"
        "sw %[k],4(%[p])\n"
        "lui $8,0x2B00\n"
        "lui $9,0x2B00\n"
        "lui $10,0x2B00\n"
        "lwr $8,1(%[m])\n"
        "lwr $9,5(%[m])\n"
        "lwr $10,9(%[m])\n"
        "sw $8,8(%[p])\n"
        "sw $9,12(%[p])\n"
        "sw $10,16(%[p])\n"
        "lwr $8,17(%[m])\n"
        "lwr $9,21(%[m])\n"
        "lwr $10,25(%[m])\n"
        "sw $8,20(%[p])\n"
        "sw $9,24(%[p])\n"
        "sw $10,28(%[p])\n"
        "lwr $8,33(%[m])\n"
        "lwr $9,37(%[m])\n"
        "lwr $10,41(%[m])\n"
        "sw $8,32(%[p])\n"
        "sw $9,36(%[p])\n"
        "sw $10,40(%[p])\n"
        "lwr $8,49(%[m])\n"
        "lwr $9,53(%[m])\n"
        "lwr $10,57(%[m])\n"
        "sw $8,44(%[p])\n"
        "sw $9,48(%[p])\n"
        "sw $10,52(%[p])\n"
        "addiu %[p],%[p],56\n"
        ".set pop\n" : [p] "+r"(p) : [m] "r"(matrix), [k] "r"(offset), [e] "r"(0xFF000000) : "$8", "$9", "$10", "memory");
    ctx->current = p;
}

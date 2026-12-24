typedef unsigned size_t;
struct _reent;
struct malloc_chunk { size_t prev_size; size_t size; struct malloc_chunk *fd; struct malloc_chunk *bk; };
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
extern int D_08A2C45C;
extern mbinptr D_08A2C040[];
extern size_t D_08A2C448, D_08A2C44C, D_08A2C454, D_08A2C458;
extern char *D_08A2C450;
void *func_08993290(struct _reent *, size_t);
void _free_r(struct _reent *, void *);
#define initial_top ((mchunkptr)((char *)&D_08A2C040[2] - 8))
#define top (initial_top->fd)
void malloc_extend_top(struct _reent *reent_ptr, size_t nb)
{
    char *brk;
    size_t front_misalign;
    size_t correction;
    char *new_brk;
    size_t top_size;
    mchunkptr old_top = top;
    size_t old_top_size = old_top->size & ~3;
    char *old_end = (char *)old_top + old_top_size;
    char *old_base = D_08A2C450;
    size_t sbrk_size = nb + D_08A2C44C + 16;
    unsigned long pagesz = 4096;
    if (D_08A2C450 != (char *)-1)
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
    brk = (char *)func_08993290(reent_ptr, sbrk_size);
    if (brk == (char *)-1 || (brk < old_end && old_top != initial_top))
        return;
    D_08A2C45C += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        top->size = top_size | 1;
    } else {
        if (D_08A2C450 == (char *)-1)
            D_08A2C450 = brk;
        else
            D_08A2C45C += brk - old_end;
        front_misalign = ((size_t)(brk + 8)) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else
            correction = 0;
        correction += pagesz - ((size_t)(brk + sbrk_size) & (pagesz - 1));
        new_brk = (char *)func_08993290(reent_ptr, correction);
        if (new_brk == (char *)-1) {
            correction -= pagesz - ((size_t)(brk + sbrk_size) & (pagesz - 1));
            D_08A2C45C -= brk - correction - old_end;
            func_08993290(reent_ptr, -sbrk_size);
            D_08A2C450 = old_base;
            return;
        }
        D_08A2C45C += correction;
        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        top->size = top_size | 1;
        if (old_top != initial_top) {
            if (old_top_size < 16) {
                top->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((mchunkptr)((char *)old_top + old_top_size))->size = 5;
            ((mchunkptr)((char *)old_top + (old_top_size + 4)))->size = 5;
            if (old_top_size >= 16)
                _free_r(reent_ptr, (char *)old_top + 8);
        }
    }
    if ((size_t)D_08A2C45C > D_08A2C454)
        D_08A2C454 = D_08A2C45C;
    if ((size_t)D_08A2C45C > D_08A2C458)
        D_08A2C458 = D_08A2C45C;
}

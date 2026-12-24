typedef unsigned int size_t;
struct _reent;
struct malloc_chunk { size_t prev_size; size_t size; struct malloc_chunk *fd; struct malloc_chunk *bk; };
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
extern mbinptr D_08A2C040[];
extern size_t D_08A2C448;
extern size_t D_08A2C44C;
extern void __malloc_lock(struct _reent *);
extern void __malloc_unlock(struct _reent *);
extern int _malloc_trim_r(struct _reent *, size_t);

#define bin_at(i) ((mbinptr)((char *)&D_08A2C040[2 * (i) + 2] - 2 * sizeof(size_t)))
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define top (bin_at(0)->fd)
#define last_remainder bin_at(1)
#define largebin_index(z) \
    (((z >> 9) == 0) ? (z >> 3) : \
     ((z >> 9) <= 4) ? (56 + (z >> 6)) : \
     ((z >> 9) <= 20) ? (91 + (z >> 9)) : \
     ((z >> 9) <= 84) ? (110 + (z >> 12)) : \
     ((z >> 9) <= 340) ? (119 + (z >> 15)) : \
     ((z >> 9) <= 1364) ? (124 + (z >> 18)) : 126)

void _free_r(struct _reent *reent_ptr, void *mem)
{
    mchunkptr p;
    size_t hd;
    size_t sz;
    int idx;
    mchunkptr next;
    size_t nextsz;
    size_t prevsz;
    mchunkptr bck;
    mchunkptr fwd;
    int islr;

    if (mem == 0)
        return;
    __malloc_lock(reent_ptr);
    p = chunk_at_offset(mem, -8);
    hd = p->size;
    sz = hd & ~1;
    next = chunk_at_offset(p, sz);
    nextsz = next->size & ~3;
    if (next == top) {
        sz += nextsz;
        if (!(hd & 1)) {
            prevsz = p->prev_size;
            p = chunk_at_offset(p, -prevsz);
            sz += prevsz;
            bck = p->bk;
            fwd = p->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
        p->size = sz | 1;
        top = p;
        if (sz >= D_08A2C448)
            _malloc_trim_r(reent_ptr, D_08A2C44C);
        __malloc_unlock(reent_ptr);
        return;
    }
    next->size = nextsz;
    islr = 0;
    if (!(hd & 1)) {
        prevsz = p->prev_size;
        p = chunk_at_offset(p, -prevsz);
        sz += prevsz;
        if (p->fd == last_remainder)
            islr = 1;
        else {
            bck = p->bk;
            fwd = p->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    if (!(chunk_at_offset(next, nextsz)->size & 1)) {
        sz += nextsz;
        if (!islr && next->fd == last_remainder) {
            islr = 1;
            last_remainder->fd = last_remainder->bk = p;
            p->fd = p->bk = last_remainder;
        } else {
            bck = next->bk;
            fwd = next->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    p->size = sz | 1;
    chunk_at_offset(p, sz)->prev_size = sz;
    if (!islr) {
        if (sz < 512) {
            idx = sz >> 3;
            bin_at(0)->size |= (size_t)1 << (idx / 4);
            bck = bin_at(idx);
            fwd = bck->fd;
            p->bk = bck;
            p->fd = fwd;
            fwd->bk = bck->fd = p;
        } else {
            idx = largebin_index(sz);
            bck = bin_at(idx);
            fwd = bck->fd;
            if (fwd == bck)
                bin_at(0)->size |= (size_t)1 << (idx / 4);
            else {
                while (fwd != bck && sz < (fwd->size & ~3))
                    fwd = fwd->fd;
                bck = fwd->bk;
            }
            p->bk = bck;
            p->fd = fwd;
            fwd->bk = bck->fd = p;
        }
    }
    __malloc_unlock(reent_ptr);
}

#include "game/ref.h"
#include "game/unsized.h"
struct Reader { char pad00[0xC]; int status; int f10, error, f18; unsigned crc; char pad20[0x34]; unsigned size; int f58, f5C; REF(unsigned char) data; char pad64[5]; char f69; };
extern const char D_08A23F74[UNSIZED];
extern void func_089848EC(int, const char *);
extern int func_0897D18C(struct Reader *);

static inline unsigned checksum(const unsigned char *data, unsigned size)
{
    unsigned sum = size;
    while (size-- != 0)
        sum = sum * 0x301 + *data++;
    return sum != 0 ? ~sum : 0xFFFFFFFE;
}

int func_0897CFF8(struct Reader *reader)
{
    if (checksum(reader->data, reader->size) != reader->crc) {
        func_089848EC(1, D_08A23F74);
        reader->status = 7;
        reader->error = 5;
        return 0;
    }
    if (reader->f69 != 0) {
        reader->status = 5;
    } else {
        reader->f58 = func_0897D18C(reader);
        reader->status = 6;
    }
    return 1;
}

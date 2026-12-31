#include "inflate.h"

#include <string.h>

#define MOST_BITS 15
#define FAST_BITS 9
#define LENGTH_CODES 288
#define DISTANCE_CODES 32
#define END_OF_BLOCK 256

// Codes of up to FAST_BITS bits are looked up, with the symbol times 16 and the number of bits. Longer ones are counted out.
typedef struct Codes {
    uint16_t fast[1 << FAST_BITS];
    uint16_t counts[MOST_BITS + 1];
    uint16_t symbols[LENGTH_CODES];
} Codes;

typedef struct Reader {
    const uint8_t *next, *end;
    uint32_t bits;
    int bitCount;
    int isDamaged;
} Reader;

// Zeros follow the end, because the last code may be shorter than what is looked at.
static void Fill(Reader *reader)
{
    while (reader->bitCount <= 24) {
        if (reader->next < reader->end)
            reader->bits |= (uint32_t)*reader->next << reader->bitCount;
        else if (reader->next >= reader->end + 4)
            reader->isDamaged = 1;
        reader->next++;
        reader->bitCount += 8;
    }
}

static uint32_t ReadBits(Reader *reader, int count)
{
    uint32_t value;
    if (!count)
        return 0;
    Fill(reader);
    value = reader->bits & ((1u << count) - 1);
    reader->bits >>= count;
    reader->bitCount -= count;
    return value;
}

static int MakeCodes(Codes *codes, const uint8_t *lengths, int count)
{
    uint16_t starts[MOST_BITS + 2] = {0};
    int code = 0, left = 1, index = 0;
    int i, length;
    memset(codes, 0, sizeof(*codes));
    for (i = 0; i < count; i++)
        codes->counts[lengths[i]]++;
    codes->counts[0] = 0;
    for (length = 1; length <= MOST_BITS; length++) {
        starts[length + 1] = (uint16_t)(starts[length] + codes->counts[length]);
        left = left * 2 - codes->counts[length];
        if (left < 0)
            return 0;
    }
    for (i = 0; i < count; i++) {
        if (lengths[i])
            codes->symbols[starts[lengths[i]]++] = (uint16_t)i;
    }
    for (length = 1; length <= FAST_BITS; length++, code <<= 1) {
        for (i = 0; i < codes->counts[length]; i++, code++, index++) {
            int turned = 0, bit;
            for (bit = 0; bit < length; bit++)
                turned |= (code >> bit & 1) << (length - 1 - bit);
            for (; turned < 1 << FAST_BITS; turned += 1 << length)
                codes->fast[turned] = (uint16_t)(codes->symbols[index] << 4 | length);
        }
    }
    return 1;
}

static int ReadSymbol(Reader *reader, const Codes *codes)
{
    int code = 0, first = 0, index = 0;
    int length, entry;
    Fill(reader);
    entry = codes->fast[reader->bits & ((1 << FAST_BITS) - 1)];
    if (entry) {
        reader->bits >>= entry & 15;
        reader->bitCount -= entry & 15;
        return entry >> 4;
    }
    for (length = 1; length <= MOST_BITS; length++) {
        const int count = codes->counts[length];
        code |= reader->bits >> (length - 1) & 1;
        if (code - count < first) {
            reader->bits >>= length;
            reader->bitCount -= length;
            return codes->symbols[index + code - first];
        }
        index += count;
        first = (first + count) << 1;
        code <<= 1;
    }
    reader->isDamaged = 1;
    return END_OF_BLOCK;
}

static int ReadCodes(Reader *reader, Codes *lengthCodes, Codes *distanceCodes)
{
    static const uint8_t order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    uint8_t lengths[LENGTH_CODES + DISTANCE_CODES] = {0};
    const int lengthCount = ReadBits(reader, 5) + 257;
    const int distanceCount = ReadBits(reader, 5) + 1;
    const int orderCount = ReadBits(reader, 4) + 4;
    int i;
    if (lengthCount > LENGTH_CODES)
        return 0;
    for (i = 0; i < orderCount; i++)
        lengths[order[i]] = (uint8_t)ReadBits(reader, 3);
    if (!MakeCodes(lengthCodes, lengths, 19))
        return 0;
    memset(lengths, 0, sizeof(lengths));
    for (i = 0; i < lengthCount + distanceCount;) {
        const int symbol = ReadSymbol(reader, lengthCodes);
        int count, value = 0;
        if (reader->isDamaged || symbol > 18)
            return 0;
        if (symbol < 16) {
            lengths[i++] = (uint8_t)symbol;
            continue;
        }
        if (symbol == 16) {
            if (!i)
                return 0;
            value = lengths[i - 1];
            count = 3 + ReadBits(reader, 2);
        } else {
            count = symbol == 17 ? 3 + ReadBits(reader, 3) : 11 + ReadBits(reader, 7);
        }
        if (i + count > lengthCount + distanceCount)
            return 0;
        memset(lengths + i, value, count);
        i += count;
    }
    return MakeCodes(lengthCodes, lengths, lengthCount) && MakeCodes(distanceCodes, lengths + lengthCount, distanceCount);
}

static int MakeFixedCodes(Codes *lengthCodes, Codes *distanceCodes)
{
    uint8_t lengths[LENGTH_CODES];
    memset(lengths, 8, sizeof(lengths));
    memset(lengths + 144, 9, 112);
    memset(lengths + 256, 7, 24);
    if (!MakeCodes(lengthCodes, lengths, LENGTH_CODES))
        return 0;
    memset(lengths, 5, DISTANCE_CODES);
    return MakeCodes(distanceCodes, lengths, DISTANCE_CODES);
}

// Returns the new end, or -1.
static int CopyStored(Reader *reader, uint8_t *out, int at, int room)
{
    int size;
    ReadBits(reader, reader->bitCount & 7);
    size = (int)ReadBits(reader, 16);
    if ((int)(ReadBits(reader, 16) ^ 0xFFFF) != size)
        return -1;
    // Whole bytes that were read ahead go back.
    reader->next -= reader->bitCount / 8;
    reader->bits = 0;
    reader->bitCount = 0;
    if (reader->next > reader->end || size > reader->end - reader->next || size > room - at)
        return -1;
    memcpy(out + at, reader->next, size);
    reader->next += size;
    return at + size;
}

static int UnpackBlock(Reader *reader, const Codes *lengthCodes, const Codes *distanceCodes, uint8_t *out, int at, int room)
{
    static const uint16_t lengthStarts[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131,
        163, 195, 227, 258};
    static const uint8_t lengthBits[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
    static const uint16_t distanceStarts[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537,
        2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
    for (;;) {
        int symbol = ReadSymbol(reader, lengthCodes);
        int length, distance;
        if (reader->isDamaged)
            return -1;
        if (symbol == END_OF_BLOCK)
            return at;
        if (symbol < END_OF_BLOCK) {
            if (at == room)
                return -1;
            out[at++] = (uint8_t)symbol;
            continue;
        }
        symbol -= END_OF_BLOCK + 1;
        if (symbol >= 29)
            return -1;
        length = lengthStarts[symbol] + ReadBits(reader, lengthBits[symbol]);
        symbol = ReadSymbol(reader, distanceCodes);
        if (reader->isDamaged || symbol >= 30)
            return -1;
        distance = distanceStarts[symbol] + ReadBits(reader, symbol < 4 ? 0 : symbol / 2 - 1);
        if (distance > at || length > room - at)
            return -1;
        // One by one, because the copy may read what it has just written.
        for (; length; length--, at++)
            out[at] = out[at - distance];
    }
}

int Inflate(const uint8_t *data, int size, uint8_t *out, int room)
{
    Reader reader = {data, data + size, 0, 0, 0};
    Codes lengthCodes, distanceCodes;
    int at = 0;
    int isLast = 0;
    while (!isLast && at >= 0) {
        int kind;
        isLast = ReadBits(&reader, 1);
        kind = ReadBits(&reader, 2);
        if (reader.isDamaged || kind == 3)
            return -1;
        if (kind == 0)
            at = CopyStored(&reader, out, at, room);
        else if (kind == 1 ? MakeFixedCodes(&lengthCodes, &distanceCodes) : ReadCodes(&reader, &lengthCodes, &distanceCodes))
            at = UnpackBlock(&reader, &lengthCodes, &distanceCodes, out, at, room);
        else
            return -1;
    }
    return at;
}

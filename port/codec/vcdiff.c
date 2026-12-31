#include "vcdiff.h"

#include <stdlib.h>
#include <string.h>

#define MARK "\xD6\xC3\xC4\0"
#define HAS_COMPRESSION 1
#define HAS_TABLE 2
#define HAS_NOTE 4
#define FROM_ORIGINAL 1
#define FROM_RESULT 2
#define HAS_SUM 4
#define LARGEST_RESULT (256 << 20)
#define NEAR 4
#define SAME 3
#define MODES (2 + NEAR + SAME)

typedef struct Reader {
    const uint8_t *at, *end;
    int hasFailed;
} Reader;

typedef enum Action { ACTION_NONE, ACTION_ADD, ACTION_RUN, ACTION_COPY } Action;

// Every code stands for one or two steps. A size of 0 is read from the patch.
typedef struct Step {
    uint8_t action, size, mode;
} Step;

typedef struct Places {
    uint32_t near[NEAR];
    uint32_t same[SAME * 256];
    int next;
} Places;

static uint8_t ReadByte(Reader *reader)
{
    if (reader->at < reader->end)
        return *reader->at++;
    reader->hasFailed = 1;
    return 0;
}

static uint32_t ReadNumber(Reader *reader)
{
    uint32_t value = 0;
    uint8_t byte;
    int count = 0;
    do {
        byte = ReadByte(reader);
        value = value << 7 | (byte & 127);
    } while (byte & 128 && ++count < 5);
    reader->hasFailed |= count == 5;
    return value;
}

// A part with a length of its own
static Reader Cut(Reader *reader, uint32_t size)
{
    Reader part = {reader->at, reader->at, 0};
    if (size > (uint32_t)(reader->end - reader->at)) {
        reader->hasFailed = 1;
        return part;
    }
    part.end = reader->at += size;
    return part;
}

// The table of the standard
static void MakeSteps(Step steps[256][2])
{
    int code = 0, size, mode, added;
    memset(steps, 0, 256 * sizeof(*steps));
    steps[code++][0].action = ACTION_RUN;
    for (size = 0; size <= 17; size++)
        steps[code++][0] = (Step){ACTION_ADD, (uint8_t)size, 0};
    for (mode = 0; mode < MODES; mode++) {
        steps[code++][0] = (Step){ACTION_COPY, 0, (uint8_t)mode};
        for (size = 4; size <= 18; size++)
            steps[code++][0] = (Step){ACTION_COPY, (uint8_t)size, (uint8_t)mode};
    }
    for (mode = 0; mode < MODES; mode++) {
        for (added = 1; added <= 4; added++) {
            for (size = 4; size <= (mode < 2 + NEAR ? 6 : 4); size++) {
                steps[code][0] = (Step){ACTION_ADD, (uint8_t)added, 0};
                steps[code++][1] = (Step){ACTION_COPY, (uint8_t)size, (uint8_t)mode};
            }
        }
    }
    for (mode = 0; mode < MODES; mode++) {
        steps[code][0] = (Step){ACTION_COPY, 4, (uint8_t)mode};
        steps[code++][1] = (Step){ACTION_ADD, 1, 0};
    }
}

static uint32_t ReadPlace(Reader *reader, Places *places, int mode, uint32_t here)
{
    uint32_t place;
    if (mode == 0)
        place = ReadNumber(reader);
    else if (mode == 1)
        place = here - ReadNumber(reader);
    else if (mode < 2 + NEAR)
        place = places->near[mode - 2] + ReadNumber(reader);
    else
        place = places->same[(mode - 2 - NEAR) * 256 + ReadByte(reader)];
    places->near[places->next] = place;
    places->next = (places->next + 1) % NEAR;
    places->same[place % (SAME * 256)] = place;
    return place;
}

static uint32_t MakeSum(const uint8_t *data, uint32_t size)
{
    uint32_t a = 1, b = 0;
    while (size--) {
        a = (a + *data++) % 65521;
        b = (b + a) % 65521;
    }
    return b << 16 | a;
}

// Fills one piece of the result. What it copies comes from the source part, or from the piece itself behind that.
static int FillWindow(const Step steps[256][2], Reader data, Reader codes, Reader addresses, const uint8_t *source, uint32_t sourceSize,
    uint8_t *to, uint32_t size)
{
    Places places;
    uint32_t at = 0;
    memset(&places, 0, sizeof(places));
    while (codes.at < codes.end) {
        const Step *step = steps[ReadByte(&codes)];
        int i;
        for (i = 0; i < 2 && step[i].action; i++) {
            uint32_t length = step[i].size ? step[i].size : ReadNumber(&codes);
            if (codes.hasFailed || length > size - at)
                return 0;
            if (step[i].action == ACTION_ADD) {
                const Reader part = Cut(&data, length);
                if (data.hasFailed)
                    return 0;
                memcpy(to + at, part.at, length);
                at += length;
            } else if (step[i].action == ACTION_RUN) {
                memset(to + at, ReadByte(&data), length);
                at += length;
            } else {
                uint32_t from = ReadPlace(&addresses, &places, step[i].mode, sourceSize + at);
                if (addresses.hasFailed || from >= sourceSize + at)
                    return 0;
                for (; length; length--, from++, at++)
                    to[at] = from < sourceSize ? source[from] : to[from - sourceSize];
            }
        }
    }
    return at == size && !data.hasFailed;
}

uint8_t *Vcdiff_Apply(const uint8_t *patch, int patchSize, const uint8_t *original, int size, int *newSize)
{
    Step steps[256][2];
    Reader reader = {patch + 5, patch + patchSize, 0};
    uint8_t *result = 0;
    uint32_t done = 0;
    if (patchSize < 5 || memcmp(patch, MARK, 4) || patch[4] & (HAS_COMPRESSION | HAS_TABLE))
        return 0;
    if (patch[4] & HAS_NOTE)
        Cut(&reader, ReadNumber(&reader));
    MakeSteps(steps);
    while (reader.at < reader.end && !reader.hasFailed) {
        const uint8_t flags = ReadByte(&reader);
        const uint32_t sourceSize = flags & (FROM_ORIGINAL | FROM_RESULT) ? ReadNumber(&reader) : 0;
        const uint32_t sourceAt = flags & (FROM_ORIGINAL | FROM_RESULT) ? ReadNumber(&reader) : 0;
        const uint32_t from = flags & FROM_RESULT ? done : (uint32_t)size;
        uint32_t length, dataSize, codeSize, addressSize, sum = 0;
        Reader data, codes, addresses;
        uint8_t *more;
        int i;
        ReadNumber(&reader);
        length = ReadNumber(&reader);
        reader.hasFailed |= ReadByte(&reader) != 0;
        dataSize = ReadNumber(&reader);
        codeSize = ReadNumber(&reader);
        addressSize = ReadNumber(&reader);
        for (i = 0; flags & HAS_SUM && i < 4; i++)
            sum = sum << 8 | ReadByte(&reader);
        data = Cut(&reader, dataSize);
        codes = Cut(&reader, codeSize);
        addresses = Cut(&reader, addressSize);
        if (reader.hasFailed || sourceSize > from || sourceAt > from - sourceSize || length > LARGEST_RESULT - done)
            break;
        more = realloc(result, (size_t)done + length + 1);
        if (!more)
            break;
        result = more;
        if (!FillWindow((const Step(*)[2])steps, data, codes, addresses, (flags & FROM_RESULT ? result : original) + sourceAt, sourceSize,
                result + done, length) ||
            (flags & HAS_SUM && MakeSum(result + done, length) != sum)) {
            reader.hasFailed = 1;
            break;
        }
        done += length;
    }
    if (reader.hasFailed || reader.at < reader.end) {
        free(result);
        return 0;
    }
    *newSize = (int)done;
    return result;
}

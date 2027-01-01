// Looks whether psp/turn*.c knows every byte of the game's files, which unpack_files.py writes.
//
//   cc -O2 -DTURN_CHECK -o check_turn port/tools/check_turn.c port/psp/turn*.c
//   find FILES -type f | ./check_turn
//
// Lists files with unknown bytes. In effects these are parts nothing leads to.
#include "../compat/turn.h"
#include "../psp/turn_kinds.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// What the tools that made the files left behind the last byte of a part, or up to the next 16
#define LARGEST_TAIL 64
#define BLOCK 16

static long s_Unknown;

void Turn_CheckPart(TurnFile *file)
{
    int at, end;
    for (end = file->size; end && !file->known[end - 1]; end--)
        ;
    if (end && file->size - end < LARGEST_TAIL)
        memset(file->known + end, TURN_BYTES, file->size - end);
    for (at = 0; at < file->size; at = end) {
        for (end = at + 1; end < file->size && !file->known[end] == !file->known[at]; end++)
            ;
        if (!file->known[at] && at % BLOCK && (end == file->size || end % BLOCK == 0) && end - at < BLOCK)
            memset(file->known + at, TURN_BYTES, end - at);
    }
}

void Turn_Check(const TurnFile *file)
{
    int unknown = 0;
    int first = 0;
    int i;
    for (i = file->size - 1; i >= 0; i--) {
        if (file->data[i] && !file->known[i]) {
            unknown++;
            first = i;
        }
    }
    s_Unknown += unknown;
    if (unknown)
        printf("%s: %d of %d bytes unknown, the first at 0x%X\n", file->name, unknown, file->size, first);
}

// The game names a file without the pack it is in.
static const char *InsidePack(const char *path)
{
    const char *pack;
    while ((pack = strstr(path, ".pak/")) != 0)
        path = pack + strlen(".pak/");
    return path;
}

int main(void)
{
    char path[1024];
    long total = 0;
    while (fgets(path, sizeof(path), stdin)) {
        FILE *file;
        char *data;
        long size;
        path[strcspn(path, "\n")] = 0;
        file = fopen(path, "rb");
        if (!file)
            continue;
        fseek(file, 0, SEEK_END);
        size = ftell(file);
        rewind(file);
        data = malloc(size + 1);
        if (data && fread(data, 1, size, file) == (size_t)size) {
            Turn_File(InsidePack(path), data, (int)size);
            total += size;
        }
        free(data);
        fclose(file);
    }
    printf("%ld of %ld bytes unknown\n", s_Unknown, total);
    return 0;
}

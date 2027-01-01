// The game's files have the lowest byte of a number first. Big-endian machines turn every file once,
// right after loading. From then on all numbers in memory are the machine's own.
#ifndef PORT_TURN_H
#define PORT_TURN_H

#ifdef __cplusplus
extern "C" {
#endif

void Turn_File(const char *name, void *data, int size);
// A number in front of bytes that stay as they are
unsigned int Turn_Read4(const void *data);

// A save in the game's buffer: to the order of its file, and back
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
void Turn_Save(void *data);
#else
#define Turn_Save(data) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif

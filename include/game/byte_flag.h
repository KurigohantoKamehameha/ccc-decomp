#ifndef GAME_BYTE_FLAG_H
#define GAME_BYTE_FLAG_H

#ifdef __cplusplus
struct ByteFlag {
    unsigned char v;
    ByteFlag() {}
    ByteFlag(const ByteFlag &o) { v = o.v; }
    void operator=(int x) { v = x; }
    operator unsigned char() const { return v; }
};
#else
typedef unsigned char ByteFlag;
#endif

#endif

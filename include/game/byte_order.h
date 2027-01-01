#ifndef GAME_BYTE_ORDER_H
#define GAME_BYTE_ORDER_H

// A colour is one number with red in its lowest byte, and the first flag is the lowest bit.
// Big-endian compilers put both at the other end.
#ifdef CCC_BIG_ENDIAN
#define RGBA_BYTES unsigned char a, b, g, r
#define BITS2(type, a, b) type b, a
#define BITS3(type, a, b, c) type c, b, a
#define BITS4(type, a, b, c, d) type d, c, b, a
#define BITS5(type, a, b, c, d, e) type e, d, c, b, a
#define BITS6(type, a, b, c, d, e, f) type f, e, d, c, b, a
#define BITS7(type, a, b, c, d, e, f, g) type g, f, e, d, c, b, a
#define BITS8(type, a, b, c, d, e, f, g, h) type h, g, f, e, d, c, b, a
#ifdef __cplusplus
struct ColorBytes {
    unsigned char bytes[4];

    unsigned char &operator[](int i) { return bytes[3 - i]; }

    const unsigned char &operator[](int i) const { return bytes[3 - i]; }
};

#define COLOR_BYTES(name) ColorBytes name
#endif
#else
#define RGBA_BYTES unsigned char r, g, b, a
#define BITS2(type, a, b) type a, b
#define BITS3(type, a, b, c) type a, b, c
#define BITS4(type, a, b, c, d) type a, b, c, d
#define BITS5(type, a, b, c, d, e) type a, b, c, d, e
#define BITS6(type, a, b, c, d, e, f) type a, b, c, d, e, f
#define BITS7(type, a, b, c, d, e, f, g) type a, b, c, d, e, f, g
#define BITS8(type, a, b, c, d, e, f, g, h) type a, b, c, d, e, f, g, h
#endif
#ifndef COLOR_BYTES
#define COLOR_BYTES(name) unsigned char name[4]
#endif

#endif

#ifndef GAME_GU_H
#define GAME_GU_H

// Names for the numbers the sceGu functions take, read from the GE commands src/gu sends for them.
enum GuState {
    GU_ALPHA_TEST,
    GU_DEPTH_TEST,
    GU_SCISSOR_TEST,
    GU_STENCIL_TEST,
    GU_BLEND,
    GU_CULL_FACE,
    GU_DITHER,
    GU_FOG,
    GU_CLIP_PLANES,
    GU_TEXTURE,
    GU_LIGHTING,
    GU_LIGHT0,
    GU_LIGHT1,
    GU_LIGHT2,
    GU_LIGHT3,
    GU_ANTIALIAS,
    GU_FRAGMENT_2X = 21
};

enum GuMatrix {
    GU_MATRIX_PROJECTION,
    GU_MATRIX_VIEW,
    GU_MATRIX_WORLD,
    GU_MATRIX_TEXTURE
};

enum GuPrimitive {
    GU_POINTS,
    GU_LINES,
    GU_LINE_STRIP,
    GU_TRIANGLES,
    GU_TRIANGLE_STRIP,
    GU_TRIANGLE_FAN,
    GU_SPRITES
};

enum GuBlendOp {
    GU_ADD,
    GU_SUBTRACT,
    GU_REVERSE_SUBTRACT
};

// OTHER_COLOR is the destination color for the source factor and the other way round.
enum GuBlendFactor {
    GU_OTHER_COLOR,
    GU_ONE_MINUS_OTHER_COLOR,
    GU_SRC_ALPHA,
    GU_ONE_MINUS_SRC_ALPHA,
    GU_DOUBLE_SRC_ALPHA = 6,
    GU_FIXED = 10
};

enum GuPixelFormat {
    GU_FORMAT_565,
    GU_FORMAT_5551,
    GU_FORMAT_4444,
    GU_FORMAT_8888,
    GU_FORMAT_CLUT4,
    GU_FORMAT_CLUT8,
    GU_FORMAT_CLUT16,
    GU_FORMAT_CLUT32
};

enum GuTexFilter {
    GU_NEAREST,
    GU_LINEAR,
    GU_LINEAR_MIPMAP_NEAREST = 5
};

enum GuTexWrap {
    GU_REPEAT,
    GU_CLAMP
};

enum GuTexFunc {
    GU_MODULATE
};

enum GuTexColor {
    GU_RGB,
    GU_RGBA
};

enum GuCompare {
    GU_NEVER,
    GU_ALWAYS,
    GU_EQUAL,
    GU_NOT_EQUAL,
    GU_LESS,
    GU_LESS_EQUAL,
    GU_GREATER,
    GU_GREATER_EQUAL
};

enum GuClearBit {
    GU_CLEAR_COLOR = 1,
    GU_CLEAR_STENCIL = 2,
    GU_CLEAR_DEPTH = 4,
    GU_CLEAR_FAST = 0x10
};

// The members a vertex has, in this order in memory; SCREEN vertices skip the matrices.
enum GuVertexType {
    GU_VERTEX_UV16 = 2,
    GU_VERTEX_UV = 3,
    GU_VERTEX_COLOR = 0x1C,
    GU_VERTEX_POS16 = 0x100,
    GU_VERTEX_POS = 0x180,
    GU_VERTEX_SCREEN = 0x800000,
    GU_VERTEX_TEXTURED = GU_VERTEX_UV | GU_VERTEX_COLOR | GU_VERTEX_POS,
    GU_VERTEX_TEXTURED_SCREEN = GU_VERTEX_TEXTURED | GU_VERTEX_SCREEN
};

#endif

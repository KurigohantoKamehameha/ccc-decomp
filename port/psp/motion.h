// Pictures between two steps of the game. The game makes 30 pictures per second and counts time in them, so it stays at that;
// this moves what it drew from where it was in one step to where it is in the next.
#ifndef PORT_MOTION_H
#define PORT_MOTION_H

#include "../compat/free_camera.h"
#include "../platform/graphics.h"
#include "ge.h"

typedef struct VertexList {
    GraphicsVertex *list;
    int count;
    int room;
} VertexList;

// A picture of another shape than the PSP's has a margin around it. What reaches the edges of the PSP's picture goes on there.
typedef enum EdgeKind {
    // Stays where it is
    EDGE_NONE,
    // Clears the picture or covers all of it
    EDGE_BY_PLACE,
    // Copies a picture of the screen, whose margin goes to the margin
    EDGE_BY_TEXTURE
} EdgeKind;

typedef enum BarKind {
    BAR_NONE,
    BAR_PLAIN,
    BAR_PICTURE,
    // With the filter for sharp pictures
    BAR_SHARP,
    // A title and the line below it. The last piece shows only the line, not quite to its end, and gets wider.
    BAR_TITLE
} BarKind;

typedef struct Edges {
    EdgeKind kind;
    // The margins of the target and of the picture it is drawn with, and what of either the PSP uses
    int x, y;
    // How much of the margin a shape takes that reaches both edges
    int reachX, reachY;
    int textureX, textureY;
    int width, height;
    int textureWidth, textureHeight;
    // How far a thing goes to its edge of the screen. One that spans the screen is pulled apart from its middle instead.
    int moveX, moveY;
    int isSpreadX, isSpreadY;
    // It is made larger by so much at each side, so that it covers the margin as well.
    int stretchX, stretchY;
    // The window of a dialogue: its left part goes by moveX to the left, its right part to the right, and the middle gets wider.
    int isWindow;
    // A bar behind words: only its ends reach further, by moveX. Its picture goes on there with its last column.
    BarKind bar;
    // In a menu the rest of the bar goes along with the words to the left by this.
    int barShift;
} Edges;

// How the renderer turns shapes into vertices of the graphics card.
typedef struct Shape {
    float depthStart, depthScale;
    int isSmooth;
    int isBlack;
    // An enlarged picture with sharp edges
    int isSharp;
    int hidesFace, shownFace;
    Edges edges;
} Shape;

// One draw command of the game. The batch is that before cutting, if it was kept.
typedef struct Part {
    int command;
    int firstVertex, vertexCount;
    int isKept;
    VertexBatch batch;
    int firstPoint;
    Shape shape;
    // Two marks by which it is found again: how it looks, and where its vertices are kept
    uint32_t kind;
    uint32_t place;
    // The middle on the screen, the distance, and where its first corner lies on the texture
    float x, y, w;
    float u, v;
    // The same part in the step before, or -1. While they are searched, the parts there get theirs as well.
    int partner;
    // For scenery that was cut: a part there that stands in the same place, or -1. It tells how the camera moved.
    int still;
} Part;

typedef struct ImageFill {
    int image;
    uint32_t *pixels;
    // Instead of pixels: a picture of a texture pack that may still be in the works
    struct PackPicture *picture;
    // The buttons in that picture, which are painted once it is there, with its size and the colours they need
    const struct SymbolPlace *symbols;
    int width, height, symbolScale;
    uint32_t *palette;
    // Where the picture of a movie is redrawn with twice the points, or 0
    int enlarged;
} ImageFill;

// Everything the game drew for one of its pictures.
typedef struct Step {
    GraphicsCommand *commands;
    int commandCount, commandRoom;
    VertexList vertices;
    Part *parts;
    int partCount, partRoom;
    ClipVertex *points;
    int pointCount, pointRoom;
    ImageFill *fills;
    int fillCount, fillRoom;
    // Images to give back once it is played
    int *old;
    int oldCount, oldRoom;
    int shown, width, height;
    int scale;
    int isMovie;
    // How bright the picture is, from 0 to 255
    int light;
    int isPlayed;
    // The camera of the scene, and how it brings places to the picture
    CameraView view;
    int hasView;
    float camera[16];
    // The camera of most things, now and in the step before. What was not found again moves with it.
    int hasMainCamera;
    float mainCamera[16], mainCameraBefore[16];
    // It builds on its own last picture and must not be drawn more than once.
    int isOnce;
} Step;

void *Motion_Grow(void *list, int count, int *room, int size);
void Motion_ClearStep(Step *step);
// Every draw command is a part. Motion_Keep is left out for what the port itself draws.
void Motion_BeginPart(Step *step);
void Motion_Keep(Step *step, const VertexBatch *batch, const ClipVertex *vertices, const Shape *shape, const GraphicsDraw *draw);
// For the part that was begun last
void Motion_SetEdges(Step *step, const Edges *edges);
// The same shape once more, for what lies on top of it in another texture
void Motion_RepeatPart(Step *step);
void Motion_EndPart(Step *step, int command, int firstVertex, int vertexCount);
// Finds every part again in the step before. Returns 0 when there is nothing to draw in between, such as after a cut.
int Motion_Match(Step *step, Step *before);
// Turns the scene between the steps further, in degrees around what the camera looks at. It stays until the next call.
void Motion_Turn(const Step *step, const Step *before, float along, float turn, float tilt);
// Returns 0 when the part does not move or was not found again; then it is drawn as it is.
int Motion_DrawBetween(const Step *step, const Step *before, const Part *part, float along);
void Motion_AddVertices(VertexList *to, const GraphicsVertex *from, int count);

#endif

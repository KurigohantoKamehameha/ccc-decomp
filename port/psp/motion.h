// Pictures between two steps of the game. The game makes 30 pictures per second and counts time in them, so it stays at that;
// this moves what it drew from where it was in one step to where it is in the next.
#ifndef PORT_MOTION_H
#define PORT_MOTION_H

#include "../platform/graphics.h"
#include "ge.h"

typedef struct VertexList {
    GraphicsVertex *list;
    int count;
    int room;
} VertexList;

// How the renderer turns shapes into vertices of the graphics card.
typedef struct Shape {
    float depthStart, depthScale;
    int isSmooth;
    int isBlack;
    int hidesFace, shownFace;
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
    int isMovie;
    int isPlayed;
    // It builds on its own last picture and must not be drawn more than once.
    int isOnce;
} Step;

void *Motion_Grow(void *list, int count, int *room, int size);
void Motion_ClearStep(Step *step);
// Every draw command is a part. Motion_Keep is left out for what the port itself draws.
void Motion_BeginPart(Step *step);
void Motion_Keep(Step *step, const VertexBatch *batch, const ClipVertex *vertices, const Shape *shape, const GraphicsDraw *draw);
void Motion_EndPart(Step *step, int command, int firstVertex, int vertexCount);
// Finds every part again in the step before. Returns 0 when there is nothing to draw in between, such as after a cut.
int Motion_Match(Step *step, Step *before);
// Returns 0 when the part does not move or was not found again; then it is drawn as it is.
int Motion_DrawBetween(const Step *step, const Step *before, const Part *part, float along);
void Motion_AddVertices(VertexList *to, const GraphicsVertex *from, int count);

#endif

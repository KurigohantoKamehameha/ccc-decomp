// The steps that redraw a movie with twice the points (shaders/movie.hlsl), the same for every graphics library.
#ifndef PORT_MOVIE_H
#define PORT_MOVIE_H

// The movie as it was, three images in between whose values can be above 1 and below 0, and the finished picture
typedef enum MovieImage {
    MOVIE_SOURCE,
    MOVIE_FIRST,
    MOVIE_SECOND,
    MOVIE_CLEAN,
    MOVIE_FINISHED,
    MOVIE_IMAGE_COUNT
} MovieImage;

#define MOVIE_STEP_COUNT 9
#define MOVIE_WEIGHT_COUNT 292

typedef struct MovieStep {
    MovieImage values, picture, target;
} MovieStep;

// What the shader calls Layer
typedef struct MovieLayer {
    float isEnlarging;
    float texelU, texelV;
    float addsPicture;
    float width, height;
    float pictureTexelU, pictureTexelV;
    float weights[MOVIE_WEIGHT_COUNT];
} MovieLayer;

extern const MovieStep g_MovieSteps[MOVIE_STEP_COUNT];

// The movie fills the upper left part of an image of another size, the images in between are as large as the movie.
void Movie_GetLayer(int step, int width, int height, int sourceWidth, int sourceHeight, MovieLayer *layer);

#endif

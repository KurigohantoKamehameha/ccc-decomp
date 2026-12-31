#include "movie.h"

#include "../../shaders/movie_weights.h"

#include <string.h>

const MovieStep g_MovieSteps[MOVIE_STEP_COUNT] = {
    {MOVIE_SOURCE, MOVIE_SOURCE, MOVIE_FIRST},
    {MOVIE_FIRST, MOVIE_SOURCE, MOVIE_SECOND},
    {MOVIE_SECOND, MOVIE_SOURCE, MOVIE_FIRST},
    {MOVIE_FIRST, MOVIE_SOURCE, MOVIE_CLEAN},
    {MOVIE_CLEAN, MOVIE_CLEAN, MOVIE_FIRST},
    {MOVIE_FIRST, MOVIE_CLEAN, MOVIE_SECOND},
    {MOVIE_SECOND, MOVIE_CLEAN, MOVIE_FIRST},
    {MOVIE_FIRST, MOVIE_CLEAN, MOVIE_SECOND},
    {MOVIE_SECOND, MOVIE_CLEAN, MOVIE_FINISHED},
};

_Static_assert(MOVIE_LAYERS == MOVIE_STEP_COUNT - 1 && MOVIE_WEIGHTS == MOVIE_WEIGHT_COUNT, "the steps do not fit the networks");

void Movie_GetLayer(int step, int width, int height, int sourceWidth, int sourceHeight, MovieLayer *layer)
{
    const MovieStep *images = &g_MovieSteps[step];
    memset(layer, 0, sizeof(*layer));
    layer->isEnlarging = step == MOVIE_STEP_COUNT - 1;
    layer->addsPicture = step == MOVIE_CLEANING_LAYERS - 1;
    layer->width = (float)width;
    layer->height = (float)height;
    layer->texelU = 1.0f / (images->values == MOVIE_SOURCE ? sourceWidth : width);
    layer->texelV = 1.0f / (images->values == MOVIE_SOURCE ? sourceHeight : height);
    layer->pictureTexelU = 1.0f / (images->picture == MOVIE_SOURCE ? sourceWidth : width);
    layer->pictureTexelV = 1.0f / (images->picture == MOVIE_SOURCE ? sourceHeight : height);
    if (!layer->isEnlarging)
        memcpy(layer->weights, s_MovieWeights[step], sizeof(layer->weights));
}

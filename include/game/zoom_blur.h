#ifndef GAME_ZOOM_BLUR_H
#define GAME_ZOOM_BLUR_H


typedef struct ZoomBlur {
    int count;
    int alphaStart;
    int alphaEnd;
    int red;
    int green;
    int blue;
    int alpha;
    float startScaleX;
    float startScaleY;
    float textureScale;
    float scaleX;
    float scaleY;
    float offsetX;
    float offsetY;
} ZoomBlur;

#endif

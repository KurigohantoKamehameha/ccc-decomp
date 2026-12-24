extern "C" int Field_GetScript();
extern "C" int RenderTask_DrawAll(int);
extern "C" int Event_DrawPictures(int);

extern "C" int Event_Draw(int p0)
{
    int r0 = Field_GetScript();
    if (!(r0 == 0)) {
        RenderTask_DrawAll(r0);
    }
    int r2 = Event_DrawPictures(p0);
    return r2;
}

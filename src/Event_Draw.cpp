extern "C" int func_0896852C();
extern "C" int RenderTask_DrawAll(int);
extern "C" int Event_DrawPictures(int);
extern "C" int Event_Draw(int p0){ int r0 = func_0896852C(); if (!(r0 == 0)) { RenderTask_DrawAll(r0); } int r2 = Event_DrawPictures(p0); return r2; }

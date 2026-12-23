extern "C" int Model_FindMaterialLike(void*);
extern "C" int Model_GetTexture(void*, int);
extern "C" int Model_FindTextureLike(void* o){ return Model_GetTexture(o, Model_FindMaterialLike(o)); }

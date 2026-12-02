struct _reent { int _errno; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" int *__errno(void){ return &D_08A2BCA4->_errno; }

extern "C" int DialogBox_SetTextLayer(int);

extern "C" int GameUi_SetDialogTextLayer(int a)
{
    return DialogBox_SetTextLayer(a);
}

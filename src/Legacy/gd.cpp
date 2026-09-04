#include <iostream>
#include <windows.h>
#include <conio.h>
#include <vector>

#define S_KEY 0x53
#define DEL_KEY 0x2E
#define LMB_KEY 0x01

bool clicked = false;

bool SKEY_clicked = false;
bool DEL_clicked = false;
bool LMB_clicked = false;

// std::vector<POINT> clicks = {
//     {1410,340},
//     {1807,924},
//     {510,454},
//     {1134,751},
//     {1753, 101},
//     {1107,664},
//     {1829,546}
// };

std::vector<POINT> clicks = {
    {1802, 217}
};



POINT mousepos;

bool recording = false;


bool ClickEvent(int key, bool &clicked){

    if (GetAsyncKeyState(key)){
        if(!clicked){
            clicked = true;
            std::cout << "button pressed" << std::endl;
            return true;
        }    
    } else {
        clicked = false;
    }
    return false;
}
void FlushKeys(){
    GetAsyncKeyState(S_KEY);
    GetAsyncKeyState(DEL_KEY);
    GetAsyncKeyState(LMB_KEY);
}

void Play(std::vector<POINT> clicks){
    FlushKeys();
    for(int i = 0; i<clicks.size(); i++){ 
        SetCursorPos(clicks[i].x, clicks[i].y);
        Sleep(4000);
        mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
        Sleep(100);
    }
}

int main(){
    bool play = false;
    FlushKeys();
    while(true){
        if(ClickEvent(DEL_KEY, DEL_clicked)){
            return EXIT_SUCCESS;
        }
        if(ClickEvent(S_KEY, SKEY_clicked)){
            play = true;
        };
        if(play){
            Play(clicks);
        }
    }
    return EXIT_SUCCESS;
}








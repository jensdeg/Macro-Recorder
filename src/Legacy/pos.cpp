#include <iostream>
#include <windows.h>
#include <vector>

#define LMB_KEY 0x01

bool LMB_clicked = false;


POINT mousepos;

std::vector<POINT> clicks;

void FlushKeys(){
    GetAsyncKeyState(LMB_KEY);
}
bool ClickEvent(int key, bool &clicked){

    if (GetAsyncKeyState(key)){
        if(!clicked){
            clicked = true;
            return true;
        }    
    } else {
        clicked = false;
    }
    return false;
}

void Record(){
    if(ClickEvent(LMB_KEY, LMB_clicked)){
        GetCursorPos(&mousepos);

        //std::cout << "mouse clicked at: x: " << mousepos.x << ", y: " << mousepos.y << std::endl;
        std::cout << mousepos.x << ", " << mousepos.y << std::endl;
        clicks.push_back(mousepos);
    }
}

int main(){   
    while(true){
        Record();
    }
}
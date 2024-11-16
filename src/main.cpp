#include <iostream>
#include <windows.h>
#include <conio.h>
#include <vector>
#include <fstream>
#include <filesystem>

#define S_KEY 0x53
#define P_KEY 0x50
#define DEL_KEY 0x2E
#define LMB_KEY 0x01

bool clicked = false;

bool S_clicked = false;
bool P_clicked = false;
bool DEL_clicked = false;
bool LMB_clicked = false;


POINT mousepos;
UINT button;

std::vector<POINT> clicks;

bool recording = false;


bool ClickEvent(int key, bool &clicked){

    if (GetAsyncKeyState(key)){
        if(!clicked){
            clicked = true;
            // std::cout << "button pressed" << std::endl;
            return true;
        }    
    } else {
        clicked = false;
    }
    return false;
}

void FlushKeys(){
    GetAsyncKeyState(S_KEY);
    GetAsyncKeyState(P_KEY);
    GetAsyncKeyState(DEL_KEY);
    GetAsyncKeyState(LMB_KEY);
}

void Play(std::vector<POINT> clicks){
    for(int i = 0; i<clicks.size(); i++){ 
        SetCursorPos(clicks[i].x, clicks[i].y);
        mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
    }
}

void Record(){
    if(ClickEvent(LMB_KEY, LMB_clicked)){
        GetCursorPos(&mousepos);

        std::cout << "mouse clicked at: x: " << mousepos.x << ", y: " << mousepos.y << std::endl;

        clicks.push_back(mousepos);
    }
}

void SaveRecording(std::vector<POINT> clicks, std::string recordingname){
    std::filesystem::create_directory("./recordings");
    std::ofstream RecordingFile("./recordings/" + recordingname + ".txt");

    for(int i = 0; i<clicks.size(); i++){ 
        RecordingFile << clicks[i].x << "," << clicks[i].y << std::endl;
    }
    
    RecordingFile.close();
}

void Start(){
    FlushKeys();
    std::cout << "Controls: " << std::endl;
    std::cout << "'S' : Start Recording" << std::endl; // 0x53
    std::cout << "'DELETE' : End Recording" << std::endl; // 0x2E
    std::cout << "'P' : Play a Recording" << std::endl; // 0x50

    bool started = true;

    while(started){
        FlushKeys();
        if(ClickEvent(S_KEY, S_clicked) && !recording){
            std::cout << "started recording" << std::endl;
            recording = true;  
        } 
        if(ClickEvent(P_KEY, P_clicked) && !recording){
            std::cout << "Select a recording" << std::endl;
            int i = 1;

            //iterating through recordings
            using recursive_directory_iterator = std::filesystem::recursive_directory_iterator;
            for (const auto& dirEntry : recursive_directory_iterator("./recordings/")){
                std::cout << i << ": "<< dirEntry << std::endl;
                i++; 
            }
        } 
        if(recording){
            Record();
            if(ClickEvent(DEL_KEY, DEL_clicked)){
                recording = false;
                std::string macroname;
                std::cout << "ended Recording" << std::endl;
                std::cout << "Give your macro a name: ";
                std::cin >> macroname;

                SaveRecording(clicks, macroname);
            }
        }
    }
} 


int main(){   
    Start();
    return EXIT_SUCCESS;
}









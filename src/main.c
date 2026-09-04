#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#define S_KEY   0x53
#define P_KEY   0x50
#define DEL_KEY 0x2E
#define LMB_KEY 0x01

bool S_clicked = false;
bool P_clicked = false;
bool DEL_clicked = false;
bool LMB_clicked = false;

POINT mousepos;

typedef struct{
    POINT *items;
    size_t count;
    size_t capacity;
} Clicks;

// Tsodings Dynamic array :)
#define da_append(array, item)                                \
    do {                                                      \
        if ((array).count >= (array).capacity) {              \
            if ((array).capacity == 0) (array).capacity = 16; \
            else (array).capacity *= 2;                       \
            (array).items = realloc(                          \
                (array).items,                                \
                (array).capacity * sizeof(*(array).items)     \
            );                                                \
        }                                                     \
        (array).items[(array).count++] = (item);              \
    } while (0)

bool KeyClicked(int key, bool *clicked);
void Record(Clicks *clicks);
void Play(Clicks clicks);

void PrintP(POINT point); 
void PrintC(Clicks clicks);

int main(){
    Clicks clicks = {0};
    bool recording = false;
    while (true)
    {
        if (KeyClicked(S_KEY, &S_clicked)){
            if (!recording) printf("Recording...\n");
            recording = true;
        }

        if (recording){
            if (KeyClicked(DEL_KEY, &DEL_clicked)){
                recording = false;
                Play(clicks);
            }
            Record(&clicks);
        }
    }
}

void Record(Clicks *clicks){
    if (KeyClicked(LMB_KEY, &LMB_clicked)){
        GetCursorPos(&mousepos);
        PrintP(mousepos);
        da_append(*clicks, mousepos);
    }
}

void Play(Clicks clicks){
    for (size_t i = 0; i < clicks.count; i++){ 
        SetCursorPos(clicks.items[i].x, clicks.items[i].y);
        mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
    }
}

bool KeyClicked(int key, bool *clicked){
    if (GetAsyncKeyState(key) < 0){
        if(!*clicked){
            *clicked = true;
            return true;
        }    
    } else {
        *clicked = false;
    }
    return false;
}

void PrintP(POINT point) {
    printf("x: %ld, y: %ld\n", point.x, point.y);
}

void PrintC(Clicks clicks){
    printf("\n\nRecorded Clicks:\n");
    for(size_t i = 0; i < clicks.count; i++){
        PrintP(clicks.items[i]);
    }
}
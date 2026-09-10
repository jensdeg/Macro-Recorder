#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

typedef struct{
    int code;
    bool clicked;
} Key;

Key S_Key   = { .code = 0x53 };
Key P_KEY   = { .code = 0x50 };
Key DEL_KEY = { .code = 0x2E };
Key LMB_KEY = { .code = 0x01 };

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

bool KeyClicked(Key *key);
void Record(Clicks *clicks);
void Play(Clicks clicks);

void PrintP(POINT point); 
void PrintC(Clicks clicks);

int main(){
    Clicks clicks = {0};
    bool recording = false;
    while (true)
    {
        if (KeyClicked(&S_Key)){
            if (!recording) printf("Recording...\n");
            recording = true;
        }

        if (recording){
            if (KeyClicked(&DEL_KEY)){
                recording = false;
                Play(clicks);
            }
            Record(&clicks);
        }
    }
}

void Record(Clicks *clicks){
    if (KeyClicked(&LMB_KEY)){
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

bool KeyClicked(Key *key){
    if (GetAsyncKeyState(key->code) < 0){
        if(!key->clicked){
            key->clicked = true;
            return true;
        }    
    } else {
        key->clicked = false;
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
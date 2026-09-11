#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#define DEBUGMODE true

typedef struct{
    int code;
    bool clicked;
} Key;

typedef enum {
    Left,
    Right,
    Middle,
} Button;

typedef struct{
    LONG x;
    LONG y;
    Button button;
} Click;

typedef struct{
    Click *items;
    size_t count;
    size_t capacity;
} Clicks;

Key S_Key   = { .code = 0x53 };
Key P_KEY   = { .code = 0x50 };
Key DEL_KEY = { .code = VK_DELETE };
Key LMB_KEY = { .code = VK_LBUTTON };
Key RMB_KEY = { .code = VK_RBUTTON };
Key MMB_KEY = { .code = VK_MBUTTON };

POINT mousepos;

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

void PrintC(Click click); 

int main(){
    Clicks clicks = {0};
    bool recording = false;
    while (true)
    {
        if (KeyClicked(&S_Key)){
            if (!recording) printf("Recording...\nPress 'DEL' to stop recording\n");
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
        Click click = {
            .button = Left,
            .x = mousepos.x,
            .y = mousepos.y
        };
        PrintC(click);

        da_append(*clicks, click);
    }
    else if (KeyClicked(&RMB_KEY)){
        GetCursorPos(&mousepos);
        Click click = {
            .button = Right,
            .x = mousepos.x,
            .y = mousepos.y
        };
        PrintC(click);

        da_append(*clicks, click);
    }
    else if (KeyClicked(&MMB_KEY)){
        GetCursorPos(&mousepos);
        Click click = {
            .button = Middle,
            .x = mousepos.x,
            .y = mousepos.y
        };
        PrintC(click);

        da_append(*clicks, click);
    }
}

void Play(Clicks clicks){
    for (size_t i = 0; i < clicks.count; i++){ 
        SetCursorPos(clicks.items[i].x, clicks.items[i].y);
        if(clicks.items[i].button == Left){
            mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
        }
        else if(clicks.items[i].button == Right){
            mouse_event(MOUSEEVENTF_RIGHTDOWN | MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
        }
        else if(clicks.items[i].button == Middle){
            mouse_event(MOUSEEVENTF_MIDDLEDOWN | MOUSEEVENTF_MIDDLEUP, 0, 0, 0, 0);
        }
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

void PrintC(Click click) {
    if(DEBUGMODE) {
        printf("x: %ld, y: %ld, b:%d\n", click.x, click.y, click.button);
    }
}
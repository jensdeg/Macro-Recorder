#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#include "clear.c"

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

Key S_Key   = { .code = 0x53        };
Key P_KEY   = { .code = 0x50        };
Key DEL_KEY = { .code = VK_DELETE   };
Key LMB_KEY = { .code = VK_LBUTTON  };
Key RMB_KEY = { .code = VK_RBUTTON  };
Key MMB_KEY = { .code = VK_MBUTTON  };
Key ESC_KEY = { .code = VK_ESCAPE   };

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

#define RecordClick(mousebutton, clicks) \
        GetCursorPos(&mousepos);    \
        Click click = {             \
            .button = mousebutton,\
            .x = mousepos.x,        \
            .y = mousepos.y         \
        };                          \
        PrintC(click);              \
        da_append(clicks, click);

bool KeyClicked(Key *key);
void Record(Clicks *clicks);
void Play(Clicks clicks);
void Save(Clicks *clicks, char* Path, char* name);
Clicks ParseFile(char* FullPath);
Click ParseLine(char line[]);

void PrintC(Click click); 

int main(){
    Clicks clicks = {0};
    bool recording = false;
    printf("Press 's' to start recording\n");

    while (true)
    {
        if(KeyClicked(&ESC_KEY)){
            exit(0);
        }

        if(KeyClicked(&P_KEY)){
            Play(ParseFile("../out/macro.txt"));
        }

        if (KeyClicked(&S_Key)){
            if (!recording){ 
                ClearScreen();
                printf("Recording...\nPress 'DEL' to stop recording\n");
            }
            recording = true;
        }

        if (recording){
            if (KeyClicked(&DEL_KEY)){
                ClearScreen();
                printf("Press 's' to start recording\n");
                recording = false;
                Save(&clicks, "../out/", "macro.txt");

                Clicks RecordedClicks;
                RecordedClicks = ParseFile("../out/macro.txt");
                Play(RecordedClicks);
            }
            Record(&clicks);
        }
    }
}

void Record(Clicks *clicks){
    if (KeyClicked(&LMB_KEY)){
        RecordClick(Left, *clicks);
    }
    else if (KeyClicked(&RMB_KEY)){
        RecordClick(Right, *clicks);
    }
    else if (KeyClicked(&MMB_KEY)){
        RecordClick(Middle, *clicks);
    }
}

void Play(Clicks clicks){
    for (size_t i = 0; i < clicks.count; i++){
        if(KeyClicked(&ESC_KEY)){
            exit(0);
        } 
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

void Save(Clicks *clicks, char* Path, char* name){
    char* fullpath;
    fullpath = malloc(strlen(Path) + strlen(name) + 1);
    strcpy(fullpath, Path);
    strcat(fullpath, name);

    FILE *file;

    file = fopen(fullpath, "w");
    if(file == NULL){
        // free/reset clicks and save to defaulth path??
        printf("errror reading file read file '%s'", fullpath);
        free(fullpath);
        return;
    }
    for (size_t i = 0; i < clicks->count; i++){
        fprintf(file, "%ld;%ld;%d;\n", clicks->items[i].x, clicks->items[i].y, clicks->items[i].button);
    }   

    fclose(file);
    free(fullpath);
    free(clicks->items);
    clicks->items = NULL;
    clicks->count = 0;
    clicks->capacity = 0;
}

Clicks ParseFile(char* FullPath){
    FILE *file;
    Clicks clicks = {0};

    file = fopen(FullPath, "r");
    if(file == NULL) return clicks;

    char line[32];
    while (fgets(line, sizeof(line), file))
    {
        Click click = ParseLine(line);
        da_append(clicks, click);
    }

    fclose(file);
    return clicks;
}

Click ParseLine(char line[]){
    Click click;
    char* token = strtok(line, " ; ");

    size_t index = 0;

    while (token != NULL)
    {
        switch (index) // this is ugly, probably refactor sometime...
        {
            case 0:
                click.x = atoi(token);
                break;
            case 1:
                click.y = atoi(token);
                break;
            case 2:
                click.button = atoi(token);
                break;
            default:
                break;
        }
        token = strtok(NULL, " ; ");
        index++;
    }

    return click;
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
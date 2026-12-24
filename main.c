#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <emscripten.h>
#include <emscripten/html5.h>

#define CELL_WIDTH 14
#define CELL_HEIGHT 20
#define MARGIN 24
int columns, rows;

typedef struct gameData
{
    int columns;
    int rows;
    int copies;
    int startOfPattern[5];
    int patternLength;
}gameData;

EM_JS(void, drawLetters, (const char *letters, int rows, int columns, int cellWidth, int cellHeight, int margin),
{
    const canvas = document.getElementById("canvas");
    canvas.width = canvas.clientWidth;
    canvas.height = canvas.clientHeight;
    const context = canvas.getContext("2d");
    context.font = "16px monospace";
    context.textBaseline = "top";
    context.fillStyle = "#ccc";
    for(let i = 0; i <rows; i++)
    {
        for(let p = 0; p < columns; p++)
        {
            const targetChar = String.fromCharCode(HEAPU8[letters + i * columns + p]);
            context.fillText(targetChar, margin + p * cellWidth, margin + i * cellHeight);
        }
    }
});

void createText(char* letters, int targetNumber)
{
    for(int i = 0; i < targetNumber; i++)
    {
        letters[i] = ((rand() % 94) + 33);
    }
}

int createPattern(char* pattern)
{
    int numberOfValues = (rand() % 10) + 5;
    int whichPattern = (rand() % 4 + 1);
    int randomStartingPoint = ((rand() % 94) + 33);
    if(whichPattern == 1)
    {
        for(int i = 0; i < numberOfValues; i++)
        {
            pattern[i] = randomStartingPoint + i;
        }
    }
    else if(whichPattern == 2)
    {
        numberOfValues = (rand() % 2) + 5;
        int increment = (rand() % 58) + 1;
        for(int i = 0; i < numberOfValues; i++)
        {
            pattern[i] = randomStartingPoint + (i * increment);
        }
    }
    else if(whichPattern == 3)
    {
        pattern[0] = 108;
        pattern[1] = 111;
        pattern[2] = 114;
        pattern[3] = 101;
        pattern[4] = 109;
        pattern[5] = 105;
        pattern[6] = 112;
        pattern[7] = 115;
        pattern[8] = 117;
        pattern[9] = 109;
        numberOfValues = 10;
    }
    else if(whichPattern == 4)
    {
        int ratio = (rand() % 2) + 2;
        int offset = (rand() % 93) + 1;
        if(offset == 47)
        {
            offset++;
        }
        for(int i = 0; i < numberOfValues; i++)
        {
            pattern[i] = offset + 38;
            offset = (offset * ratio) % 94;
        }
    }
    return(numberOfValues);
}

void insertPattern(char* letters, int targetNumber, char* pattern, gameData* data)
{
    data->copies = (rand() % 5) + 1;
    for(int i = 0; i < data->copies; i++)
    {
        int startIndex = rand() % (targetNumber - data->patternLength + 1);
        data->startOfPattern[i] = startIndex;
        for(int p = 0; p < data->patternLength; p++)
        {
            letters[startIndex + p] = pattern[p];
        }
    }
}

bool onClick(int eventType, const EmscriptenMouseEvent *event, void* userData)
{
    gameData *data = (gameData *)userData;
    int x = event->targetX - MARGIN;
    int y = event->targetY - MARGIN;
    if(x < 0 || y < 0)
    {
        return true;
    }
    int index = (y / CELL_HEIGHT) * data->columns + x / CELL_WIDTH;
    for(int i = 0; i < data->copies; i++)
    {
        if(index >= data->startOfPattern[i] && index < data->startOfPattern[i] + data->patternLength)
        {
            puts("correct");
            return true;
        }
    }
    puts("wrong");
    return true;
}   

int main(void)
{
    srand((unsigned int)time(NULL));
    double height, width;
    emscripten_get_element_css_size("#canvas", &width, &height);
    columns = (width - 2 * MARGIN) / CELL_WIDTH;
    rows = (height - 2 * MARGIN) / CELL_HEIGHT;
    int targetNumber = rows * columns;
    char* letters;
    letters = malloc(targetNumber);
    if(letters == NULL)
    {
        return 1;
    }
    createText(letters, targetNumber);
    char pattern[16];
    int patternLength = createPattern(pattern);
    static gameData data;
    data.columns = columns;
    data.rows = rows;
    data.patternLength = patternLength;
    insertPattern(letters, targetNumber, pattern, &data);
    emscripten_set_click_callback("#canvas", &data, false, onClick);
    drawLetters(letters, data.rows, data.columns, CELL_WIDTH, CELL_HEIGHT, MARGIN);
    return 0;
}
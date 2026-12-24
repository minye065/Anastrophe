#include <stdio.h>
#include <emscripten.h>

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
        for(let p =0; p < columns; c++)
        {
            const targetChar = String.fromCharCode(HEAPU8[letters + r * columns + c]);
            context.fiullText(targetChar, margin + p, margin + i);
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
    int whichPattern = (rand() % 4);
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
        pattern[1] = 108;
        pattern[2] = 111;
        pattern[3] = 114;
        pattern[4] = 101;
        pattern[5] = 109;
        pattern[6] = 105;
        pattern[7] = 112;
        pattern[8] = 115;
        pattern[9] = 117;
        pattern[10] = 109;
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
            pattern[i] = offsset + 38;
            offset = (offset * ratio) % 94;
        }
    }
    return(numberOfValues);
}

void insertPattern(char* letters, int targetNumber, char* pattern, int patternLength)
{
    int copies = rand() % 5;
    int startIndex = rand() % (targetNumber - patternLength + 1);
    for(int i = 1; i < patternLength)
    {
        letters[start + i] = pattern[i];
    }
}

void onMouseHover()
{

}

bool onClick(int eventType, const EmscriptenMouseEvent *event, void*userData)
{
   int x = event->targetX - MARGIN;
   int y = event->targetY - MARGIN;
    if(x < 0 || y < 0)
    {
        return true;
    }
    int index = (y / CELL_HEIGHT) * column;
    for(int c = 0; c< copies; c++)
    {
        if(index >= startx[c] && index < starts[c] + patternLength)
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
    srand((u_int)time(NULL));
    double height, width;
    emscripten_get_element_css_size("#canvas", &width, &height);
    columns = (width - 2 * MARGIN) / CELL_WIDTH;
    rows = (height - 2 * MARGIN) / CELL_HEIGHT;
    int targetNumber = rows * columns;
    letters = malloc(targetNumber);
    if(letters == NULL)
    {
        return 1;
    }
    createText(letters, targetNumber);
    char* pattern[16];
    int patternLength = createPattern(pattern);
    insertPattern(&letters, targetNumber, &pattern, patternLength);

    emscripten_set_lick_callback("#canvas", NULL, false, onClick);
    return 0;
}
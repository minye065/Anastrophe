#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <emscripten.h>
#include <emscripten/html5.h>

#define CELL_WIDTH 14
#define CELL_HEIGHT 20
#define MARGIN 24

typedef struct gameData
{
    int columns;
    int rows;
    int copies;
    int startOfPattern[5];
    bool found[5];
    int patternLength;
    int score;
    char* letters;
}gameData;

EM_JS(void, showEndScreen, (int score),
{
    document.getElementById("title").textContent = won ? "good job i suppose" : "how did you even get here there isnt a loss condition";
    document.getElementById("button").textContent = "replay";
    document.getElementById("screen").classList.remove("hidden");
});

EM_JS(void, hideScreen, (),
{
    document.getElementById("screen").classList.add("hidden");
});

EM_JS(void, popCounter, (int score, int startX, int startY),
{
    const casing = document.createElement("div");
    casing.className = "casing";
    casing.textContent = score;
    document.body.appendChild(casing);
    let x = startX;
    let y = startY;
    let speedX = 120 + Math.random() * 120;
    let speedY = -(300 + Math.random() * 150);
    const spin = 360 + Math.random() * 360;
    let angle = 0;
    let last = performance.now();
    function fall(now)
    {
        const step = Math.max(0, Math.min((now - last) / 1000, 0.05));
        last = now;
        speedY += 1400 * step;
        x += speedX * step;
        y += speedY * step;
        angle += spin * step;
        casing.style.transform = `translate(${x}px, ${y}px) translate(-50%, -50%) rotate(${angle}deg)`;
        if(y < window.innerHeight + 40)
        {
            requestAnimationFrame(fall);
        }
        else
        {
            casing.remove();
        }
    }
    fall(last);
});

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
    int wanted = (rand() % 5) + 1;
    data->copies = 0;
    for(int attempt = 0; attempt < 1000 && data->copies < wanted; attempt++)
    {
        int startIndex = rand() % (targetNumber - data->patternLength + 1);
        bool overlaps = false;
        for(int i = 0; i < data->copies; i++)
        {
            if(abs(startIndex - data->startOfPattern[i]) < data->patternLength)
            {
                overlaps = true;
            }
        }
        if(overlaps) continue;
        data->found[data->copies] = false;
        data->startOfPattern[data->copies++] = startIndex;
        for(int p = 0; p < data->patternLength; p++)
        {
            letters[startIndex + p] = pattern[p];
        }
    }   
}

void newRound(gameData *data)
{
    double height, width;
    emscripten_get_element_css_size("#canvas", &width, &height);
    data->columns = (width - 2 * MARGIN) / CELL_WIDTH;
    data->rows = (height - 2 * MARGIN) / CELL_HEIGHT;
    int targetNumber = data->rows * data->columns;
    char* letters = realloc(data->letters, targetNumber);
    if(letters == NULL)
    {
        return;
    }
    data->letters = letters;
    createText(letters, targetNumber);
    char pattern[16];
    data->patternLength = createPattern(pattern);
    insertPattern(letters, targetNumber, pattern, data);
    drawLetters(letters, data->rows, data->columns, CELL_WIDTH, CELL_HEIGHT, MARGIN);
}

bool onClick(int eventType, const EmscriptenMouseEvent *event, void* userData)
{
    gameData *data = (gameData *)userData;
    int x = event->targetX - MARGIN;
    int y = event->targetY - MARGIN;
    if(x < 0 || y < 0 || x >= data->columns * CELL_WIDTH || y >= data->rows * CELL_HEIGHT)
    {
        return true;
    }
    int index = (y / CELL_HEIGHT) * data->columns + x / CELL_WIDTH;
    for(int i = 0; i < data->copies; i++)
    {
        if(index >= data->startOfPattern[i] && index < data->startOfPattern[i] + data->patternLength)
        {
            if(!data->found[i])
            {
                data->found[i] = true;
                data->score++;
                popCounter(data->score, event->clientX, event->clientY);
                if(data->score == data->copies)
                {
                    showEndScreen(data->score);
                }
            }
            return true;
        }
    }
    return true;
}

bool onPlay(int eventType, const EmscriptenMouseEvent *event, void* userData)
{
    gameData *data = (gameData *)userData;
    data->score = 0;
    hideScreen();
    newRound(data);
    return true;
}

int main(void)
{
    srand((unsigned int)time(NULL));
    static gameData data;
    emscripten_set_click_callback("#canvas", &data, false, onClick);
    emscripten_set_click_callback("#button", &data, false, onPlay);
    return 0;
}
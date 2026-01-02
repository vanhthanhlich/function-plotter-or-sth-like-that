#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "tinyexpr.h"
#include "randomcolor.c"

#define WIDTH 800
#define HEIGHT 600
#define THICKNESS 2

#define GRAY 0x9c947e

double XaxisMax = 5;
double YaxisMax = 5;

double centerX = 0;
double centerY = 0;

typedef struct {
    double x;
    te_variable *var;
    te_expr *expr;
    Uint32 color;
} function;

void drawAtGridCoord(SDL_Surface *psurface, SDL_Rect rect, Uint32 color = 0xFFFFFF) {
    rect.x = WIDTH / 2 + rect.x;
    rect.y = HEIGHT / 2 - rect.y - rect.h;
    SDL_FillRect(psurface, &rect, color);
}

void drawGrid(SDL_Surface *psurface) {
   SDL_Rect Ox = {-WIDTH / 2, 0, WIDTH, 1};
   SDL_Rect Oy = {0, -HEIGHT / 2, 1, HEIGHT};

    int STEP = 20;

    drawAtGridCoord(psurface, Ox, GRAY);
    for(int i = -WIDTH / 2; i <= WIDTH / 2; i += 20) {
        SDL_Rect pivot_x = {i, -3, 1, 7};
        drawAtGridCoord(psurface, pivot_x, GRAY);
    }


   drawAtGridCoord(psurface, Oy, GRAY);
   for(int i = -HEIGHT / 2; i <= HEIGHT / 2; i += 20) {
       SDL_Rect pivot_y = {-3, i, 7, 1};
       drawAtGridCoord(psurface, pivot_y, GRAY);
   }
}



double getValGrid2Grid(double x, te_variable *var, te_expr *expr) {
    *((double*) var->address) = x * XaxisMax / (double)WIDTH - centerX;
    double y = te_eval(expr);
    return (y - centerY) * (double) HEIGHT / YaxisMax;
}

void plotGraph(SDL_Surface *psurface, function *functionList, int nFunction) {
    double scaleX = (double) XaxisMax / WIDTH;
    
    for(int i = -WIDTH / 2; i <= WIDTH / 2; i ++) {
        for(int t = 0; t < nFunction; t ++) {
           
            te_variable *var = functionList[t].var;
            te_expr *expr = functionList[t].expr;

            double y1 = getValGrid2Grid((double)i, var, expr);
            double y2 = getValGrid2Grid((double)i + 0.5, var, expr);
            double y3 = getValGrid2Grid((double)i + 1, var, expr);
            
            SDL_Rect rect;
            rect = {i, y1 < y2 ? (int)y1 : (int)y2, THICKNESS, (int)abs(y1 - y2)};
            drawAtGridCoord(psurface, rect, functionList[t].color);
            
            rect = {i + 1, y2 < y3 ? (int)y2 : (int)y3, THICKNESS, (int)abs(y2 - y3)};
            drawAtGridCoord(psurface, rect, functionList[t].color);

            rect = {i, (int)y1, THICKNESS, 1};
            drawAtGridCoord(psurface, rect, functionList[t].color);
        }        

    }

}

void clearSurface(SDL_Surface *psurface) {
    SDL_Rect rect = {0, 0, WIDTH, HEIGHT};
    SDL_FillRect(psurface, &rect, 0);
}

void initFunction(function *f, const char *expression) {
    f->var = (te_variable*) calloc(1, sizeof(te_variable));
    *(f->var) = {"x", &(f->x), TE_VARIABLE, NULL};
    f->expr = te_compile(expression, f->var, 1, 0);

    f->color = getRandomColor();
}

int main(int argc, char *argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
    
    if(argc < 2) {
        printf("Usage %s <expr1> <expr2> <expr3> ..", argv[0]);
        return 1;
    }

    function *functionList = (function*) calloc(argc - 1, sizeof(function));
    for(int i = 1; i < argc; i ++) {
        initFunction(&functionList[i - 1], argv[i]);
    }

    SDL_Window *pwindow = SDL_CreateWindow("plotter-noanim", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

    int running = 1;
    int isDragging = 0;

    while(running) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) {
                running = 0;
            }
            if(event.type == SDL_MOUSEWHEEL) {
                if(event.wheel.y > 0) {
                    XaxisMax *= 1.2, YaxisMax *= 1.2;
                }
                else if(event.wheel.y < 0) {
                    XaxisMax /= 1.2, YaxisMax /= 1.2;
                }
            } 
            if(event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) isDragging = 1;
            if(event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) isDragging = 0;
            if(event.type == SDL_MOUSEMOTION && isDragging) {
                centerX += 0.01 * event.motion.xrel;
                centerY += 0.01 * event.motion.yrel;
            }
        }
       
        clearSurface(psurface);  
        drawGrid(psurface);
        plotGraph(psurface, functionList, argc - 1);

        SDL_UpdateWindowSurface(pwindow);

    }
    
    for(int i = 0; i < argc - 1; i ++) {
        te_free(functionList[i].expr);
        free(functionList[i].var);
    }
    free(functionList);

    SDL_Quit();
    
    return 0;
}
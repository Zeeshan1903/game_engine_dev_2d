#include <SDL2/SDL.h>
#include <bits/stdc++.h>
using namespace std;

int main(){
    //first initialize the sdl lib
    SDL_Init(SDL_INIT_VIDEO);

    //nowmkae window 
    // SDL_Window* window = SDL_CreateWindow("GameEngine",700,700, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,SDL_WINDOW_SHOWN);
    SDL_Window* window = SDL_CreateWindow("GameEngine",
                                        SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED,
                                        700, 700,
                                        SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window,-1, SDL_RENDERER_ACCELERATED);
    SDL_Rect rect = {500,100,100,100};

    bool running = true;
    int x = 5;
    while(running){
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT)running = false;
            if(event.type == SDL_KEYDOWN){
                switch (event.key.keysym.sym)
                {
                case SDLK_LEFT:
                    rect.y -= x;
                    cout << "Left Key pressesd" << endl;
                    break;
                case SDLK_RIGHT:
                    rect.y += x;
                    cout << "Right Key pressesd" << endl;
                 
                    break;

                }
            }
        }

        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderClear(renderer);

        //now make here rect 
        SDL_SetRenderDrawColor(renderer,0,0,244,255);
        // SDL_RenderDrawRect(renderer,&rect);          //it will draw the rect
        SDL_RenderFillRect(renderer, &rect);

        //now we have to add some physics related part 


        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

}
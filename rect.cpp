#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <vector>
#include <string>

#define WIN_W 800
#define WIN_H 700


class Coin {
public:
    SDL_Rect rect;
    bool collected = false;
    SDL_Texture* texture;

    Coin(int x, int y, int size, SDL_Texture* tex) {
        rect = {x, y, size, size};
        texture = tex;
    }

    void update(SDL_Rect playerRect) {
        if (!collected &&
            SDL_HasIntersection(&rect, &playerRect)) {
            collected = true;
        }
    }

    void render(SDL_Renderer* renderer) {
        if (!collected)
            SDL_RenderCopy(renderer, texture, NULL, &rect);
    }
};

class Player {
public:
    SDL_Rect rect;
    int velX = 0, velY = 0;
    bool onGround = false;
    SDL_Texture* texture;

    Player(int x, int y, int w, int h, SDL_Texture* tex) {
        rect = {x, y, w, h};
        texture = tex;
    }

    void handleInput(const Uint8* keystate) {
        velX = 0;
        if (keystate[SDL_SCANCODE_LEFT]) velX = -5;
        if (keystate[SDL_SCANCODE_RIGHT]) velX = 5;
        if (keystate[SDL_SCANCODE_SPACE] ) {
            velY = -10;
            if(onGround)onGround = false;
        }
    }

    void update(std::vector<SDL_Rect>& platforms) {
        velY += 1; // gravity
        rect.x += velX;
        rect.y += velY;

        onGround = false;
        for (auto& plat : platforms) {
            if (SDL_HasIntersection(&rect, &plat)) {
                if (velY > 0) { // falling
                    rect.y = plat.y - rect.h;
                    velY = 0;
                    onGround = true;
                }
            }
        }

        // Wall collision
        if (rect.x < 0) rect.x = 0;
        if (rect.x + rect.w > WIN_W) rect.x = WIN_W - rect.w;
        if (rect.y + rect.h > WIN_H) {
            rect.y = WIN_H - rect.h;
            velY = 0;
            onGround = true;
        }
    }

    void render(SDL_Renderer* renderer) {
        SDL_RenderCopy(renderer, texture, NULL, &rect);
    }
};

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    SDL_Window* window = SDL_CreateWindow("2D Game Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_W, WIN_H, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Load background
    SDL_Surface* bgSurface = IMG_Load("background.png");
    SDL_Texture* bgTexture = SDL_CreateTextureFromSurface(renderer, bgSurface);
    SDL_FreeSurface(bgSurface);

    // Load player texture
    SDL_Surface* playerSurface = IMG_Load("player.png");
    SDL_Texture* playerTexture = SDL_CreateTextureFromSurface(renderer, playerSurface);
    SDL_FreeSurface(playerSurface);

    // Load coin texture
    SDL_Surface* coinSurface = IMG_Load("coin.jpg");
    SDL_Texture* coinTexture = SDL_CreateTextureFromSurface(renderer, coinSurface);
    SDL_FreeSurface(coinSurface);

    // Create platforms
    std::vector<SDL_Rect> platforms = {
        {0, 650, 800, 50},
        {200, 500, 200, 20},
        {500, 350, 200, 20}
    };

    // Create coins
    std::vector<Coin> coins;
    coins.emplace_back(250, 470, 30, coinTexture);
    coins.emplace_back(550, 320, 30, coinTexture);
    coins.emplace_back(400, 600, 30, coinTexture);

    // Create player
    Player player(50, 500, 50, 70, playerTexture);

    SDL_Event event;
    bool running = true;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }
        
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderClear(renderer);
        const Uint8* keystate = SDL_GetKeyboardState(NULL);
        player.handleInput(keystate);
        player.update(platforms);

        // Update coins
        for (auto& coin : coins) coin.update(player.rect);

        // Count collected coins
        int collectedCount = 0;
        for (auto& coin : coins)
            if (coin.collected) collectedCount++;

        // Win condition
        if (collectedCount == coins.size()) {
            SDL_SetWindowTitle(window, "YOU WIN!");
        }

        // Rendering
        SDL_RenderClear(renderer);
        // SDL_RenderCopy(renderer, bgTexture, NULL, NULL);

        // Platforms
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        for (auto& plat : platforms)
            SDL_RenderFillRect(renderer, &plat);

        // Coins
        for (auto& coin : coins)
            coin.render(renderer);

        // Player
        player.render(renderer);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    // Cleanup
    SDL_DestroyTexture(bgTexture);
    SDL_DestroyTexture(playerTexture);
    SDL_DestroyTexture(coinTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    IMG_Quit();
    return 0;
}

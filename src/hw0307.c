// #include <SDL2/SDL.h>
// #include <SDL2/SDL_image.h>
// #include <stdbool.h>

// #define WINDOW_WIDTH 640
// #define WINDOW_HEIGHT 480

// #define PLAYER_WIDTH 64
// #define PLAYER_HEIGHT 64
// #define SPEED 5

// #define GRAVITY 0.5f
// #define JUMP_VELOCITY -10.0f

// int main(int argc, char *argv[]) {
//     SDL_Init(SDL_INIT_VIDEO);
//     IMG_Init(IMG_INIT_PNG);

//     SDL_Window *window = SDL_CreateWindow("角色跳躍與重力",
//         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
//         WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

//     SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

//     // 載入角色圖片
//     SDL_Surface *image = IMG_Load("player.png");
//     if (!image) {
//         SDL_Log("無法載入圖片: %s", IMG_GetError());
//         return 1;
//     }
//     SDL_Texture *playerTexture = SDL_CreateTextureFromSurface(renderer, image);
//     SDL_FreeSurface(image);

//     // 角色位置與物理屬性
//     float x = WINDOW_WIDTH / 2.0f;
//     float y = WINDOW_HEIGHT - PLAYER_HEIGHT;
//     float velocityY = 0.0f;
//     bool onGround = true;

//     bool running = true;
//     SDL_Event event;

//     while (running) {
//         while (SDL_PollEvent(&event)) {
//             if (event.type == SDL_QUIT)
//                 running = false;
//         }

//         const Uint8 *keys = SDL_GetKeyboardState(NULL);

//         // 左右移動
//         if (keys[SDL_SCANCODE_A]) x -= SPEED;
//         if (keys[SDL_SCANCODE_D]) x += SPEED;

//         // 跳躍（按上鍵且在地板上）
//         if (keys[SDL_SCANCODE_W] && onGround) {
//             velocityY = JUMP_VELOCITY;
//             onGround = false;
//         }

//         // 模擬重力
//         velocityY += GRAVITY;
//         y += velocityY;

//         // 地板碰撞
//         if (y >= WINDOW_HEIGHT - PLAYER_HEIGHT) {
//             y = WINDOW_HEIGHT - PLAYER_HEIGHT;
//             velocityY = 0;
//             onGround = true;
//         }

//         // 邊界檢查
//         if (x < 0) x = 0;
//         if (x > WINDOW_WIDTH - PLAYER_WIDTH) x = WINDOW_WIDTH - PLAYER_WIDTH;

//         // 繪製畫面
//         SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255); // 天空藍背景
//         SDL_RenderClear(renderer);

//         SDL_Rect dstRect = { (int)x, (int)y, PLAYER_WIDTH, PLAYER_HEIGHT };
//         SDL_RenderCopy(renderer, playerTexture, NULL, &dstRect);

//         SDL_RenderPresent(renderer);

//         SDL_Delay(16); // 約 60 FPS
//     }

//     SDL_DestroyTexture(playerTexture);
//     SDL_DestroyRenderer(renderer);
//     SDL_DestroyWindow(window);
//     IMG_Quit();
//     SDL_Quit();
//     return 0;
// }

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

#define PLAYER_WIDTH 64
#define PLAYER_HEIGHT 64
#define SPEED 5

#define GRAVITY 0.5f
#define JUMP_VELOCITY -10.0f

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("角色跳躍與重力",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Surface *image = IMG_Load("player.png");
    if (!image) {
        SDL_Log("無法載入圖片: %s", IMG_GetError());
        return 1;
    }
    SDL_Texture *playerTexture = SDL_CreateTextureFromSurface(renderer, image);
    SDL_FreeSurface(image);

    float x = WINDOW_WIDTH / 2.0f;
    float y = WINDOW_HEIGHT - PLAYER_HEIGHT;
    float velocityY = 0.0f;
    bool onGround = true;
    float groundY = y;

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8 *keys = SDL_GetKeyboardState(NULL);

        // 左右移動
        if (keys[SDL_SCANCODE_A]) x -= SPEED;
        if (keys[SDL_SCANCODE_D]) x += SPEED;

        // 向上移動（非跳躍）
        if (keys[SDL_SCANCODE_W]) y -= SPEED;

        // 向下移動（非掉落）
        if (keys[SDL_SCANCODE_S]) y += SPEED;

        // 空白鍵跳躍（只能在地面跳）
        if (keys[SDL_SCANCODE_SPACE] && onGround) {
            velocityY = JUMP_VELOCITY;
            onGround = false;
            groundY = y;
        }

        // 模擬重力
        if (!onGround) {
            velocityY += GRAVITY;
            y += velocityY;

            // 落地判斷：回到原本起跳高度
            if (y >= groundY) {
                y = groundY;
                velocityY = 0;
                onGround = true;
            }
        }

        // 邊界檢查
        if (x < 0) x = 0;
        if (x > WINDOW_WIDTH - PLAYER_WIDTH) x = WINDOW_WIDTH - PLAYER_WIDTH;
        if (y < 0) y = 0;
        if (y > WINDOW_HEIGHT - PLAYER_HEIGHT) y = WINDOW_HEIGHT - PLAYER_HEIGHT;

        // 畫面繪製
        SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255); // 天空藍
        SDL_RenderClear(renderer);

        SDL_Rect dstRect = { (int)x, (int)y, PLAYER_WIDTH, PLAYER_HEIGHT };
        SDL_RenderCopy(renderer, playerTexture, NULL, &dstRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // 約 60 FPS
    }

    SDL_DestroyTexture(playerTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}

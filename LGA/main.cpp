#include <SDL.h>
#include <vector>
#include <ctime>
#include <iostream>
#include <string>

using namespace std;

const int GRID_SIZE = 100;
const int PIXEL_SIZE = 8;
const int WINDOW_SIZE = GRID_SIZE * PIXEL_SIZE;

struct cell {
    int in[4];   // up, right, bottom, left
    int out[4];
    int density;
    bool isWall;
};

vector<vector<cell>> grid(GRID_SIZE, vector<cell>(GRID_SIZE));
vector<vector<cell>> nextGrid(GRID_SIZE, vector<cell>(GRID_SIZE));

void initialize_grid() {
    srand(time(NULL));

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((j == 32 && (i < 40 || i > 60)) || i == 0 || i == GRID_SIZE-1 || j == 0 || j == GRID_SIZE-1) {
                grid[i][j].isWall = true;
            }else if (j < 33){
                for (int k = 0; k < 4; k++) {
                    grid[i][j].in[k] = (rand() % 100 < 80) ? 1 : 0;
                    grid[i][j].out[k] = 0;
                }
                grid[i][j].density = grid[i][j].in[0] + grid[i][j].in[1] + grid[i][j].in[2] + grid[i][j].in[3];
                grid[i][j].isWall = false;
            }else {
                for (int k = 0; k < 4; k++) {
                    grid[i][j].in[k] = 0;
                    grid[i][j].out[k] = 0;
                    grid[i][j].density = 0;
                    grid[i][j].isWall = false;
                }
            }
        }
    }
}

void kolizja() {
    for (int i = 1; i < GRID_SIZE-1; i++) {
        for (int j = 1; j < GRID_SIZE-1; j++) {
            if (j == 32 && (i < 40 || i > 60)) {
                continue;
            }else {
                string str;
                for (int k = 0; k < 4; k++) {
                    str += to_string(grid[i][j].in[k]);
                }
                if (str == "1010") {
                    grid[i][j].out[0] = 0;
                    grid[i][j].out[1] = 1;
                    grid[i][j].out[2] = 0;
                    grid[i][j].out[3] = 1;
                }else if (str == "0101") {
                    grid[i][j].out[0] = 1;
                    grid[i][j].out[1] = 0;
                    grid[i][j].out[2] = 1;
                    grid[i][j].out[3] = 0;
                }else {
                    grid[i][j].out[0] = grid[i][j].in[2];
                    grid[i][j].out[1] = grid[i][j].in[3];
                    grid[i][j].out[2] = grid[i][j].in[0];
                    grid[i][j].out[3] = grid[i][j].in[1];
                }
            }
        }
    }
}

void streaming() {
    // Inicjalizacja nextGrid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            for (int k = 0; k < 4; k++) {
                nextGrid[i][j].in[k] = 0;
            }
            nextGrid[i][j].isWall = grid[i][j].isWall;
        }
    }

    for (int i = 1; i < GRID_SIZE-1; i++) {
        for (int j = 1; j < GRID_SIZE-1; j++) {
            if (j == 32 && (i < 40 || i > 60)) continue;

            // Sprawdzamy czy sąsiednie komórki są ścianami
            bool wallUp = (i-1 <= 0) || grid[i-1][j].isWall;
            bool wallDown = (i+1 >= GRID_SIZE-1) || grid[i+1][j].isWall;
            bool wallRight = (j+1 >= GRID_SIZE-1) || grid[i][j+1].isWall;
            bool wallLeft = (j-1 <= 0) || grid[i][j-1].isWall;

            // out[0] = up, out[1] = right, out[2] = down, out[3] = left

            if (wallUp && grid[i][j].out[0] == 1) {
                nextGrid[i][j].in[0] = 1; // odbicie od górnej ściany
            } else if (grid[i][j].out[0] == 1) {
                nextGrid[i-1][j].in[2] = 1; // ruch do góry
            }

            if (wallRight && grid[i][j].out[1] == 1) {
                nextGrid[i][j].in[1] = 1; // odbicie od prawej ściany
            } else if (grid[i][j].out[1] == 1) {
                nextGrid[i][j+1].in[3] = 1; // ruch w prawo
            }

            if (wallDown && grid[i][j].out[2] == 1) {
                nextGrid[i][j].in[2] = 1; // odbicie od dolnej ściany
            } else if (grid[i][j].out[2] == 1) {
                nextGrid[i+1][j].in[0] = 1; // ruch w dół
            }

            if (wallLeft && grid[i][j].out[3] == 1) {
                nextGrid[i][j].in[3] = 1; // odbicie od lewej ściany
            } else if (grid[i][j].out[3] == 1) {
                nextGrid[i][j-1].in[1] = 1; // ruch w lewo
            }
        }
    }

    // Kopiowanie nextGrid do grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            for (int k = 0; k < 4; k++) {
                grid[i][j].in[k] = nextGrid[i][j].in[k];
            }
            grid[i][j].density = grid[i][j].in[0] + grid[i][j].in[1] + grid[i][j].in[2] + grid[i][j].in[3];
        }
    }
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << "SDL init error: " << SDL_GetError() << endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Grid Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_SIZE,
        WINDOW_SIZE,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        cout << "Window error: " << SDL_GetError() << endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    initialize_grid();

    bool running = true;
    SDL_Event e;

    while (running) {
        // obsługa zdarzeń
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = false;
        }

        // 1. KOLIZJA
        kolizja();

        // 2. STREAMING
        streaming();

        // 3. RYSOWANIE PO AKTUALIZACJI
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {

                SDL_Rect r;
                r.x = j * PIXEL_SIZE;
                r.y = i * PIXEL_SIZE;
                r.w = PIXEL_SIZE;
                r.h = PIXEL_SIZE;

                if (grid[i][j].isWall) {
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                } else {
                    int d = grid[i][j].density; // 0–4
                    int color = 255 - (d * (225 / 4));

                    if (color < 30) color = 30;

                    SDL_SetRenderDrawColor(renderer, color, color, color, 255);
                }

                SDL_RenderFillRect(renderer, &r);
            }
        }

        SDL_RenderPresent(renderer);

        // OPCJONALNE OPÓŹNIENIE – żeby animacja była widoczna
        SDL_Delay(10); // 30 ms ≈ 33 FPS
    }


    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
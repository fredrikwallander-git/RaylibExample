#include "raylib.h"
#include "GameManager.h"
#include "BulletPool.h"
#include "EnemyPool.h"
#include "GameState.h"

using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

int main(){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Design Patterns Demo - Space Shooter");
    SetTargetFPS(60);

    GameManager::Instance().Initialize();

    BulletPool bulletPool(100);
    EnemyPool enemyPool(50);

    StateManager stateManager;

    stateManager.RegisterState("Menu", new MenuState());
    stateManager.RegisterState("Playing", new PlayingState());
    stateManager.RegisterState("GameOver", new GameOverState());

    stateManager.ChangeState("Menu");

    while(!WindowShouldClose()){
        float deltaTime = GetFrameTime();

        stateManager.Update(deltaTime, &bulletPool, &enemyPool);

        BeginDrawing();
        ClearBackground(BLACK);

        stateManager.Draw(&bulletPool, &enemyPool);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
#pragma once

#include "raylib.h"
#include "GameManager.h"
#include "BulletPool.h"
#include "EnemyPool.h"
#include "EnemyFactory.h"
#include <iostream>
#include <string>
#include <map>

class BulletPool;
class EnemyPool;

class GameState{
public:
    virtual ~GameState(){}

    virtual void Enter(){}
    virtual void Exit(){}

    virtual std::string Update(float deltaTime, BulletPool * bulletPool, EnemyPool * enemyPool) = 0;

    virtual void Draw(BulletPool * bulletPool, EnemyPool * enemyPool) = 0;
    virtual const char * GetName() const = 0;
};

class MenuState : public GameState{
public:
    void Enter() override{
        std::cout << "[STATE] Entering Menu State" << std::endl;
    }

    void Exit() override{
        std::cout << "[STATE] Exiting Menu State" << std::endl;
    }

    std::string Update(float deltaTime, BulletPool * bulletPool, EnemyPool * enemyPool) override{
        if(IsKeyPressed(KEY_ENTER)){
            return "Playing";
        }

        return "";
    }

    void Draw(BulletPool * bulletPool, EnemyPool * enemyPool) override{
        DrawText("SPACE SHOOTER", 200, 150, 60, WHITE);
        DrawText("Design Patterns Demo", 270, 230, 25, GRAY);

        DrawText("Press ENTER to Start", 250, 350, 30, GREEN);

        DrawText("Controls:", 180, 420, 20, DARKGRAY);
        DrawText("A/D or Left/Right - Rotate Ship", 180, 445, 18, GRAY);
        DrawText("W/S or Up/Down - Move Forward/Backward", 180, 465, 18, GRAY);
        DrawText("SPACE - Shoot", 180, 485, 18, GRAY);
    }

    const char * GetName() const override{ return "Menu"; }
};

class PlayingState : public GameState{
private:
    Vector2 playerPos;
    float playerRotation;
    float playerSpeed;
    float rotationSpeed;
    float shootCooldown;
    float waveTimer;

    const float SHOOT_DELAY = 0.12f;
    const float WAVE_INTERVAL = 3.0f;
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;

public:
    PlayingState()
        : playerPos({400.0f, 300.0f})
        , playerRotation(0.0f)
        , playerSpeed(300.0f)
        , rotationSpeed(180.0f)
        , shootCooldown(0.0f)
        , waveTimer(0.0f){
    }

    void Enter() override{
        std::cout << "[STATE] Entering Playing State" << std::endl;
        GameManager::Instance().Reset();

        playerPos = {400.0f, 300.0f};
        playerRotation = 0.0f;
        shootCooldown = 0.0f;
        waveTimer = 0.0f;

        ScoreSystem::Initialize();
    }

    void Exit() override{
        std::cout << "[STATE] Exiting Playing State" << std::endl;
    }

    std::string Update(float deltaTime, BulletPool * bulletPool, EnemyPool * enemyPool) override{
        if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
            playerRotation -= rotationSpeed * deltaTime;
        if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
            playerRotation += rotationSpeed * deltaTime;

        if(playerRotation < 0) playerRotation += 360.0f;
        if(playerRotation >= 360.0f) playerRotation -= 360.0f;

        if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)){
            float radians = playerRotation * DEG2RAD;
            playerPos.x += sin(radians) * playerSpeed * deltaTime;
            playerPos.y -= cos(radians) * playerSpeed * deltaTime;
        }

        if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)){
            float radians = playerRotation * DEG2RAD;
            playerPos.x -= sin(radians) * playerSpeed * deltaTime;
            playerPos.y += cos(radians) * playerSpeed * deltaTime;
        }

        if(playerPos.x < 20) playerPos.x = 20;
        if(playerPos.x > 800 - 20) playerPos.x = 800 - 20;
        if(playerPos.y < 20) playerPos.y = 20;
        if(playerPos.y > 600 - 20) playerPos.y = 600 - 20;

        shootCooldown -= deltaTime;
        if(IsKeyDown(KEY_SPACE) && shootCooldown <= 0){
            float radians = playerRotation * DEG2RAD;
            float bulletSpeed = 500.0f;

            float velX = sin(radians) * bulletSpeed;
            float velY = -cos(radians) * bulletSpeed;

            bulletPool->Spawn(playerPos.x, playerPos.y, velX, velY);
            shootCooldown = SHOOT_DELAY;

            std::cout << "Bullet spawned at angle " << playerRotation
                << "°! Active: " << bulletPool->GetActiveCount() << std::endl;
        }

        waveTimer += deltaTime;
        if(waveTimer >= WAVE_INTERVAL){
            waveTimer = 0;

            int wave = GameManager::Instance().GetWave();
            EnemyType type = EnemyFactory::GetEnemyForWave(wave);

            Vector2 screenCenter = {SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f};
            float spawnRadiusX = 450.0f;
            float spawnRadiusY = 300.0f;
            int enemyCount = GetRandomValue(2,7);

            for(int i = 0; i < enemyCount; i++){
                float angle = (i / (float) enemyCount) * 2 * PI;

                float spawnX = screenCenter.x + cos(angle) * spawnRadiusX;
                float spawnY = screenCenter.y + sin(angle) * spawnRadiusY;

                Enemy * enemy = enemyPool->Spawn(type, spawnX, spawnY);

                if(enemy){
                    Vector2 toPlayer = {
                        playerPos.x - spawnX,
                        playerPos.y - spawnY
                    };

                    float length = sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
                    if(length > 0){
                        toPlayer.x /= length;
                        toPlayer.y /= length;
                    }

                    float randomAngleOffset = (GetRandomValue(-30, 30) * PI) / 180.0f;

                    float cosOffset = cos(randomAngleOffset);
                    float sinOffset = sin(randomAngleOffset);

                    float newX = toPlayer.x * cosOffset - toPlayer.y * sinOffset;
                    float newY = toPlayer.x * sinOffset + toPlayer.y * cosOffset;

                    toPlayer.x = newX;
                    toPlayer.y = newY;

                    float enemySpeed = EnemyFactory::GetConfig(type).speed;

                    enemy->velocity.x = toPlayer.x * enemySpeed;
                    enemy->velocity.y = toPlayer.y * enemySpeed;
                }
            }

            std::cout << "Wave " << wave << " spawned in CIRCLE! Type: "
                << EnemyFactory::GetEnemyName(type) << std::endl;

            GameManager::Instance().NextWave();
        }

        bulletPool->UpdateAll(deltaTime);
        enemyPool->UpdateAll(deltaTime);

        for(int i = 0; i < enemyPool->GetPoolSize(); i++){
            Enemy * enemy = enemyPool->GetEnemy(i);
            if(enemy && enemy->active){
                float dx = enemy->position.x - playerPos.x;
                float dy = enemy->position.y - playerPos.y;
                float distance = sqrt(dx * dx + dy * dy);

                if(distance < (enemy->radius + 20.0f))
                {
                    enemy->Deactivate();
                    GameManager::Instance().LoseLife();

                    bulletPool->SpawnParticleExplosion(playerPos.x, playerPos.y, RED, GetRandomValue(10, 18));

                    std::cout << "[COLLISION] Player hit by enemy! Lives: "
                        << GameManager::Instance().GetLives() << std::endl;
                }
            }
        }

        enemyPool->CheckCollisions(*bulletPool);

        if(GameManager::Instance().GetLives() <= 0){
            bulletPool->ResetPool();
            enemyPool->ResetPool();
            return "GameOver";
        }

        return "";
    }

    void Draw(BulletPool * bulletPool, EnemyPool * enemyPool) override{
        float radians = playerRotation * DEG2RAD;
        float shipSize = 20.0f;

        Vector2 nose = {
            playerPos.x + sin(radians) * shipSize,
            playerPos.y - cos(radians) * shipSize
        };

        Vector2 leftWing = {
            playerPos.x + sin(radians + 150.0f * DEG2RAD) * shipSize,
            playerPos.y - cos(radians + 150.0f * DEG2RAD) * shipSize
        };

        Vector2 rightWing = {
            playerPos.x + sin(radians - 150.0f * DEG2RAD) * shipSize,
            playerPos.y - cos(radians - 150.0f * DEG2RAD) * shipSize
        };

        DrawTriangle(nose, leftWing, rightWing, BLUE);
        DrawTriangle(nose, rightWing, leftWing, BLUE);

        DrawLineEx(nose, leftWing, 2, SKYBLUE);
        DrawLineEx(leftWing, rightWing, 2, SKYBLUE);
        DrawLineEx(rightWing, nose, 2, SKYBLUE);

        Vector2 directionEnd = {
            playerPos.x + sin(radians) * (shipSize + 10),
            playerPos.y - cos(radians) * (shipSize + 10)
        };

        DrawLineEx(playerPos, directionEnd, 1, YELLOW);

        bulletPool->DrawAll();

        enemyPool->DrawAll();

        DrawText(TextFormat("Score: %d", GameManager::Instance().GetScore()),
            10, 10, 20, WHITE);
        DrawText(TextFormat("Wave: %d", GameManager::Instance().GetWave()),
            10, 35, 20, WHITE);
        DrawText(TextFormat("Lives: %d", GameManager::Instance().GetLives()),
            10, 60, 20, WHITE);

        DrawText(TextFormat("Bullets: %d/%d", bulletPool->GetActiveCount(), 100),
            800 - 150, 10, 20, YELLOW);
        DrawText(TextFormat("Enemies: %d/%d", enemyPool->GetActiveCount(), 50),
            800 - 150, 35, 20, RED);
    }

    const char * GetName() const override{ return "Playing"; }
};

class GameOverState : public GameState{
public:
    void Enter() override{
        std::cout << "[STATE] Entering Game Over State" << std::endl;
        std::cout << "[STATE] Final Score: " << GameManager::Instance().GetScore() << std::endl;
    }

    void Exit() override{
        std::cout << "[STATE] Exiting Game Over State" << std::endl;
    }

    std::string Update(float deltaTime, BulletPool * bulletPool, EnemyPool * enemyPool) override{
        if(IsKeyPressed(KEY_ENTER)){
            return "Menu";
        }

        return "";
    }

    void Draw(BulletPool * bulletPool, EnemyPool * enemyPool) override{
        DrawText("GAME OVER", 250, 200, 60, RED);

        DrawText(TextFormat("Final Score: %d", GameManager::Instance().GetScore()),
            280, 300, 30, WHITE);
        DrawText(TextFormat("Wave Reached: %d", GameManager::Instance().GetWave()),
            280, 340, 25, GRAY);

        DrawText("Press ENTER to Return to Menu", 200, 420, 25, GREEN);
    }

    const char * GetName() const override{ return "GameOver"; }
};

class StateManager{
private:
    std::map<std::string, GameState *> states;
    GameState * currentState;

public:
    StateManager() : currentState(nullptr){}

    ~StateManager(){
        for(auto & pair : states){
            delete pair.second;
        }
    }

    void RegisterState(const std::string & name, GameState * state){
        states[name] = state;
        std::cout << "[STATE MANAGER] Registered state: " << name << std::endl;
    }

    void ChangeState(const std::string & stateName){
        auto it = states.find(stateName);
        if(it == states.end()){
            std::cout << "[STATE MANAGER] Error: State '" << stateName << "' not found!" << std::endl;
            return;
        }

        if(currentState){
            std::cout << "[STATE MANAGER] Changing from " << currentState->GetName()
                << " to " << stateName << std::endl;
            currentState->Exit();
        }

        currentState = it->second;
        currentState->Enter();
    }

    void Update(float deltaTime, BulletPool * bulletPool, EnemyPool * enemyPool){
        if(!currentState) return;

        std::string nextState = currentState->Update(deltaTime, bulletPool, enemyPool);

        if(!nextState.empty()){
            ChangeState(nextState);
        }
    }

    void Draw(BulletPool * bulletPool, EnemyPool * enemyPool){
        if(currentState){
            currentState->Draw(bulletPool, enemyPool);
        }
    }

    GameState * GetCurrentState() const{
        return currentState;
    }
};
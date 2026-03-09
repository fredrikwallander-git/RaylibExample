#pragma once

#include "raylib.h"
#include "EnemyFactory.h"
#include "BulletPool.h"
#include "GameEvents.h"
#include "GameManager.h"
#include <vector>
#include <iostream>

class Enemy{
public:
    Vector2 position;
    Vector2 velocity;
    int health;
    int maxHealth;
    int damage;
    int scoreValue;
    EnemyType type;
    Color color;
    float radius;
    bool active;

    Enemy()
        : position({0, 0})
        , velocity({0, 0})
        , health(0)
        , maxHealth(0)
        , damage(0)
        , scoreValue(0)
        , type(EnemyType::GRUNT)
        , color(GREEN)
        , radius(15.0f)
        , active(false){
    }

    void Activate(float x, float y, EnemyType enemyType){
        type = enemyType;
        EnemyFactory::EnemyConfig config = EnemyFactory::GetConfig(type);

        position = {x, y};
        health = config.health;
        maxHealth = config.health;
        damage = config.damage;
        scoreValue = config.scoreValue;
        color = config.color;
        radius = config.radius;
        active = true;
    }

    void Deactivate(){
        active = false;
    }

    void Update(float deltaTime){
        if(!active) return;

        position.x += velocity.x * deltaTime;
        position.y += velocity.y * deltaTime;

        if(position.x < -100 || position.x > 900 ||
            position.y < -100 || position.y > 700){
            Deactivate();
            GameManager::Instance().LoseLife();
        }
    }

    void Draw() const{
        if(!active) return;

        DrawCircleV(position, radius, color);
        DrawCircleLines(position.x, position.y, radius, ColorBrightness(color, -0.5f));

        if(health < maxHealth){
            float barWidth = radius * 2;
            float barHeight = 4;
            float barX = position.x - barWidth / 2;
            float barY = position.y - radius - 10;

            DrawRectangle(barX, barY, barWidth, barHeight, RED);

            float healthPercent = (float) health / (float) maxHealth;
            DrawRectangle(barX, barY, barWidth * healthPercent, barHeight, GREEN);

            DrawRectangleLines(barX, barY, barWidth, barHeight, BLACK);
        }
    }

    void TakeDamage(int amount){
        health -= amount;

        if(health <= 0){
            Die();
        }
    }

    void Die(){
        EnemyKilledEvent event;
        event.enemyType = type;
        event.scoreValue = scoreValue;
        event.position = position;

        GameEvents::Instance().OnEnemyKilled.Invoke(event);

        Deactivate();
    }

    Rectangle GetBounds() const{
        return {position.x - radius, position.y - radius, radius * 2, radius * 2};
    }
};

class EnemyPool{
private:
    std::vector<Enemy> pool;
    int poolSize;

public:
    EnemyPool(int size) : poolSize(size){
        pool.resize(size);
        std::cout << "[OBJECT POOL] EnemyPool created with " << size << " enemies" << std::endl;
    }

    Enemy * Spawn(EnemyType type, float x, float y){
        for(int i = 0; i < poolSize; i++){
            if(!pool[i].active){
                pool[i].Activate(x, y, type);
                std::cout << "[FACTORY] Spawned " << EnemyFactory::GetEnemyName(type)
                    << " at (" << x << ", " << y << ")" << std::endl;
                return &pool[i];
            }
        }

        std::cout << "[OBJECT POOL] Warning: Enemy pool exhausted!" << std::endl;
        return nullptr;
    }

    void UpdateAll(float deltaTime){
        for(int i = 0; i < poolSize; i++){
            pool[i].Update(deltaTime);
        }
    }

    void DrawAll() const{
        for(int i = 0; i < poolSize; i++){
            pool[i].Draw();
        }
    }

    void CheckCollisions(BulletPool & bulletPool){
        for(int i = 0; i < poolSize; i++){
            if(!pool[i].active) continue;

            Rectangle enemyBounds = pool[i].GetBounds();

            for(int j = 0; j < bulletPool.GetPoolSize(); j++){
                Bullet * bullet = bulletPool.GetBullet(j);
                if(!bullet || !bullet->active || bullet->isParticle) continue;

                Rectangle bulletBounds = bullet->GetBounds();

                if(CheckCollisionRecs(enemyBounds, bulletBounds)){
                    bool wasAlive = pool[i].health > 1;
                    pool[i].TakeDamage(10);
                    bullet->Deactivate();

                    if(wasAlive && pool[i].health <= 0){
                        bulletPool.SpawnParticleExplosion(
                            pool[i].position.x,
                            pool[i].position.y,
                            pool[i].color,
                            GetRandomValue(10, 15)
                        );
                    }

                    break;
                }
            }
        }
    }

    int GetActiveCount() const{
        int count = 0;
        for(int i = 0; i < poolSize; i++){
            if(pool[i].active) count++;
        }
        return count;
    }

    Enemy * GetEnemy(int index){
        if(index >= 0 && index < poolSize)
            return &pool[index];
        return nullptr;
    }

    void ResetPool(){
        for(int i = 0; i < poolSize; i++){
            pool[i].Deactivate();
        }
    }

    int GetPoolSize() const{ return poolSize; }
};
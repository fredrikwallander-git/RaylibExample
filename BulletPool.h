#pragma once

#include "raylib.h"
#include <vector>
#include <iostream>

class Bullet{
public:
    Vector2 position;
    Vector2 velocity;
    bool active;
    float radius;
    bool isParticle;
    float lifetime;
    Color color;

    Bullet()
        : position({0, 0})
        , velocity({0, 0})
        , active(false)
        , radius(5.0f)
        , isParticle(false)
        , lifetime(0.0f)
        , color(YELLOW){
    }

    void Activate(float x, float y, float velX, float velY){
        position = {x, y};
        velocity = {velX, velY};
        active = true;
        isParticle = false;
        color = YELLOW;
    }

    void ActivateParticle(float x, float y, float velX, float velY, Color particleColor, float life){
        position = {x, y};
        velocity = {velX, velY};
        active = true;
        isParticle = true;
        lifetime = life;
        color = particleColor;
        radius = GetRandomValue(2, 4);
    }

    void Deactivate(){
        active = false;
    }

    void Update(float deltaTime){
        if(!active) return;

        position.x += velocity.x * deltaTime;
        position.y += velocity.y * deltaTime;

        if(isParticle){
            lifetime -= deltaTime;

            if(lifetime <= 0){
                Deactivate();
            }

            velocity.y += 200.0f * deltaTime;
        } else{
            if(position.y < -10 || position.y > 610 ||
                position.x < -10 || position.x > 810){
                Deactivate();
            }
        }
    }

    void Draw() const{
        if(!active) return;

        if(isParticle){
            float alpha = lifetime;
            Color fadedColor = ColorAlpha(color, alpha);
            DrawCircleV(position, radius, fadedColor);
        } else{
            DrawCircleV(position, radius, YELLOW);
            DrawCircleLines(position.x, position.y, radius, ORANGE);
        }
    }

    Rectangle GetBounds() const{
        return {position.x - radius, position.y - radius, radius * 2, radius * 2};
    }
};

class BulletPool{
private:
    std::vector<Bullet> pool;
    int poolSize;

public:
    BulletPool(int size) : poolSize(size){
        pool.resize(size);
        std::cout << "[OBJECT POOL] BulletPool created with " << size << " bullets" << std::endl;
    }

    Bullet * Spawn(float x, float y, float velX, float velY){
        for(int i = 0; i < poolSize; i++){
            if(!pool[i].active){
                pool[i].Activate(x, y, velX, velY);
                return &pool[i];
            }
        }

        std::cout << "[OBJECT POOL] Warning: Bullet pool exhausted!" << std::endl;
        return nullptr;
    }

    void SpawnParticleExplosion(float x, float y, Color color, int count){
        for(int i = 0; i < count; i++){
            for(int j = 0; j < poolSize; j++){
                if(!pool[j].active){
                    float angle = (GetRandomValue(0, 360) * PI) / 180.0f;
                    float speed = GetRandomValue(50, 200);

                    float velX = cos(angle) * speed;
                    float velY = sin(angle) * speed;

                    float lifetime = GetRandomValue(5, 15) / 10.0f;

                    pool[j].ActivateParticle(x, y, velX, velY, color, lifetime);
                    break;
                }
            }
        }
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

    int GetActiveCount() const{
        int count = 0;
        for(int i = 0; i < poolSize; i++){
            if(pool[i].active) count++;
        }
        return count;
    }

    Bullet * GetBullet(int index){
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
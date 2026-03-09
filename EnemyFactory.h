#pragma once

#include "raylib.h"

enum class EnemyType{
    GRUNT,
    SCOUT,
    ELITE,
    BOSS
};

class EnemyFactory{
public:
    struct EnemyConfig{
        float speed;
        int health;
        int damage;
        int scoreValue;
        Color color;
        float radius;
    };

    static EnemyConfig GetConfig(EnemyType type){
        switch(type){
            case EnemyType::GRUNT:
                return {25.0f, 25, 10, 100, GREEN, 15.0f};

            case EnemyType::SCOUT:
                return {75.0f, 5, 5, 50, SKYBLUE, 10.0f};

            case EnemyType::ELITE:
                return {40.0f, 30, 20, 200, PURPLE, 18.0f};

            case EnemyType::BOSS:
                return {15.0f, 75, 50, 1000, RED, 30.0f};

            default:
                return {50.0f, 5, 10, 50, GRAY, 15.0f};
        }
    }

    static EnemyType GetEnemyForWave(int wave){
        if(wave < 3)
            return EnemyType::GRUNT;
        else if(wave < 5)
            return EnemyType::SCOUT;
        else if(wave < 10)
            return EnemyType::ELITE;
        else if(wave % 10 == 0)
            return EnemyType::BOSS;
        else
            return EnemyType::ELITE;
    }

    static const char * GetEnemyName(EnemyType type){
        switch(type){
            case EnemyType::GRUNT: return "Grunt";
            case EnemyType::SCOUT: return "Scout";
            case EnemyType::ELITE: return "Elite";
            case EnemyType::BOSS:  return "BOSS";
            default: return "Unknown";
        }
    }
};
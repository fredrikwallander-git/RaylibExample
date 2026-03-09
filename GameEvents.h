#pragma once

#include "raylib.h"
#include "EnemyFactory.h"
#include <functional>
#include <vector>
#include <iostream>

struct EnemyKilledEvent{
    EnemyType enemyType;
    int scoreValue;
    Vector2 position;
};

template<typename T>
class Event{
private:
    std::vector<std::function<void(const T &)>> listeners;

public:
    void Subscribe(std::function<void(const T &)> callback){
        listeners.push_back(callback);
        std::cout << "[OBSERVER] New listener subscribed. Total: " << listeners.size() << std::endl;
    }

    void Invoke(const T & data){
        for(auto & listener : listeners){
            listener(data);
        }
    }

    int GetListenerCount() const{
        return listeners.size();
    }
};

class GameEvents{
private:
    GameEvents(){
        std::cout << "[OBSERVER] GameEvents created" << std::endl;
    }

    GameEvents(const GameEvents &) = delete;
    GameEvents & operator=(const GameEvents &) = delete;

public:
    static GameEvents & Instance(){
        static GameEvents instance;
        return instance;
    }

    Event<EnemyKilledEvent> OnEnemyKilled;
};

class ScoreSystem{
public:
    static void Initialize(){
        GameEvents::Instance().OnEnemyKilled.Subscribe([](const EnemyKilledEvent & e){
            GameManager::Instance().AddScore(e.scoreValue);
            std::cout << "[OBSERVER -> ScoreSystem] Enemy killed! +" << e.scoreValue << " points" << std::endl;
        });
    }
};
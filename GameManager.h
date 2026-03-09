#pragma once

#include <iostream>

class GameManager{
private:
    GameManager()
        : score(0)
        , wave(1)
        , lives(3){
        std::cout << "[SINGLETON] GameManager created!" << std::endl;
    }

    GameManager(const GameManager &) = delete;
    GameManager & operator=(const GameManager &) = delete;

    int score;
    int wave;
    int lives;

public:
    static GameManager & Instance(){
        static GameManager instance;
        return instance;
    }

    void Initialize(){
        std::cout << "[SINGLETON] GameManager initialized" << std::endl;
    }

    void Reset(){
        score = 0;
        wave = 1;
        lives = 3;
        std::cout << "[SINGLETON] Game reset" << std::endl;
    }

    void AddScore(int points){
        score += points;
        std::cout << "[SINGLETON] Score: " << score << " (+" << points << ")" << std::endl;
    }

    int GetScore() const{ return score; }

    void NextWave(){ wave++; }
    int GetWave() const{ return wave; }

    void LoseLife(){
        lives--;
        std::cout << "[SINGLETON] Lives: " << lives << std::endl;
    }

    int GetLives() const{ return lives; }
    bool IsGameOver() const{ return lives <= 0; }
};
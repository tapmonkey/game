#ifndef LEVEL_H
#define LEVEL_H

#include <string>
#include <vector>
#include <memory>
#include "DifficultyStrategy.h"

// 敌人类
class Enemy {
private:
    int health;
    int attackPower;

public:
    Enemy(int h, int ap) : health(h), attackPower(ap) {}
    
    bool takeDamage(int damage) {
        health -= damage;
        return health <= 0;
    }
    
    int getAttackPower() const { return attackPower; }
    int getHealth() const { return health; }
    bool isAlive() const { return health > 0; }
};

// 玩家类
class Player {
private:
    int health;
    int maxHealth;
    int attackPower;

public:
    Player(int h, int ap) : health(h), maxHealth(h), attackPower(ap) {}
    
    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }
    
    int attack() const { return attackPower; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isAlive() const { return health > 0; }
    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
    }
};

// 关卡基类
class Level {
protected:
    std::string levelName;
    std::string description;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::unique_ptr<Player> player;
    std::unique_ptr<DifficultyStrategy> difficultyStrategy;
    int levelNumber;

public:
    Level(int num, const std::string& name, const std::string& desc)
        : levelNumber(num), levelName(name), description(desc) {}
    
    virtual ~Level() = default;
    
    virtual void initialize() = 0;
    
    const std::string& getLevelName() const { return levelName; }
    const std::string& getDescription() const { return description; }
    Player* getPlayer() { return player.get(); }
    std::vector<std::unique_ptr<Enemy>>& getEnemies() { return enemies; }
    int getLevelNumber() const { return levelNumber; }
    
    int getTotalEnemies() const { return enemies.size(); }
    int getDefeatedEnemies() const {
        int count = 0;
        for (const auto& enemy : enemies) {
            if (!enemy->isAlive()) count++;
        }
        return count;
    }
};

#endif // LEVEL_H

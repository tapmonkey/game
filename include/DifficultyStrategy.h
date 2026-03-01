#ifndef DIFFICULTY_STRATEGY_H
#define DIFFICULTY_STRATEGY_H

#include <iostream>

// 策略模式 - 难度策略接口
class DifficultyStrategy {
public:
    virtual ~DifficultyStrategy() = default;
    virtual int getEnemyCount() const = 0;
    virtual int getEnemyHealth() const = 0;
    virtual int getPlayerHealth() const = 0;
    virtual int getDamagePerHit() const = 0;
    virtual std::string getDescription() const = 0;
};

// 简单难度
class EasyStrategy : public DifficultyStrategy {
public:
    int getEnemyCount() const override { return 2; }
    int getEnemyHealth() const override { return 30; }
    int getPlayerHealth() const override { return 100; }
    int getDamagePerHit() const override { return 15; }
    std::string getDescription() const override { return "简单难度"; }
};

// 中等难度
class NormalStrategy : public DifficultyStrategy {
public:
    int getEnemyCount() const override { return 5; }
    int getEnemyHealth() const override { return 50; }
    int getPlayerHealth() const override { return 80; }
    int getDamagePerHit() const override { return 12; }
    std::string getDescription() const override { return "中等难度"; }
};

// 困难难度
class HardStrategy : public DifficultyStrategy {
public:
    int getEnemyCount() const override { return 8; }
    int getEnemyHealth() const override { return 80; }
    int getPlayerHealth() const override { return 60; }
    int getDamagePerHit() const override { return 10; }
    std::string getDescription() const override { return "困难难度"; }
};

#endif // DIFFICULTY_STRATEGY_H

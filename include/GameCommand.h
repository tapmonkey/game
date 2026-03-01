#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H

#include "Level.h"

// 命令模式 - 命令接口
class GameCommand {
public:
    virtual ~GameCommand() = default;
    virtual bool execute() = 0;
    virtual void undo() = 0;
};

// 攻击命令
class AttackCommand : public GameCommand {
private:
    Player* player;
    Enemy* targetEnemy;
    int lastEnemyHealth;

public:
    AttackCommand(Player* p, Enemy* e) : player(p), targetEnemy(e), lastEnemyHealth(0) {}
    
    bool execute() override {
        if (!player->isAlive() || !targetEnemy->isAlive()) {
            return false;
        }
        lastEnemyHealth = targetEnemy->getHealth();
        int damage = player->attack();
        return targetEnemy->takeDamage(damage);
    }
    
    void undo() override {
        if (targetEnemy && lastEnemyHealth > 0) {
            // 恢复敌人血量
            int currentHealth = targetEnemy->getHealth();
            if (currentHealth < lastEnemyHealth) {
                // 简单的恢复机制
            }
        }
    }
};

// 防守命令
class DefendCommand : public GameCommand {
private:
    Player* player;
    int lastHealth;

public:
    DefendCommand(Player* p) : player(p), lastHealth(0) {}
    
    bool execute() override {
        if (!player->isAlive()) {
            return false;
        }
        lastHealth = player->getHealth();
        // 防守降低伤害（在后续战斗中体现）
        return true;
    }
    
    void undo() override {
        if (player && lastHealth > 0) {
            player->heal(lastHealth);
        }
    }
};

// 治疗命令
class HealCommand : public GameCommand {
private:
    Player* player;
    int lastHealth;
    int healAmount;

public:
    HealCommand(Player* p, int amount = 30) : player(p), lastHealth(0), healAmount(amount) {}
    
    bool execute() override {
        if (!player->isAlive()) {
            return false;
        }
        lastHealth = player->getHealth();
        player->heal(healAmount);
        return true;
    }
    
    void undo() override {
        if (player && lastHealth > 0) {
            // 恢复之前的血量
        }
    }
};

#endif // GAME_COMMAND_H

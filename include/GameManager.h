#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "LevelFactory.h"
#include "GameEvent.h"
#include <memory>
#include <iostream>

// 单例模式 - 游戏管理器
class GameManager {
private:
    static GameManager* instance;
    std::unique_ptr<Level> currentLevel;
    int currentLevelNumber;
    bool isGameRunning;
    GameEventManager eventManager;

    // 私有构造函数
    GameManager() : currentLevelNumber(0), isGameRunning(false) {}

public:
    // 删除拷贝构造和赋值操作符
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    // 获取单例实例
    static GameManager* getInstance() {
        if (instance == nullptr) {
            instance = new GameManager();
        }
        return instance;
    }

    // 初始化游戏
    void initGame() {
        isGameRunning = true;
        currentLevelNumber = 1;
        eventManager.notifyGameStart();
        std::cout << "\n===== 红军长征游戏 =====\n";
        std::cout << "共3个关卡，每个关卡都是红军长征的重要事件。\n";
        std::cout << "打败所有敌人即可通过关卡。\n\n";
    }

    // 加载关卡
    bool loadLevel(int levelNum) {
        if (levelNum < 1 || levelNum > 3) {
            return false;
        }
        currentLevel = LevelFactory::createLevel(levelNum);
        if (currentLevel) {
            currentLevel->initialize();
            currentLevelNumber = levelNum;
            return true;
        }
        return false;
    }

    // 运行当前关卡
    bool runCurrentLevel() {
        if (!currentLevel) {
            return false;
        }

        std::cout << "\n========================================\n";
        std::cout << "第 " << currentLevelNumber << " 关: " << currentLevel->getLevelName() << "\n";
        std::cout << "描述: " << currentLevel->getDescription() << "\n";
        std::cout << "========================================\n\n";

        Player* player = currentLevel->getPlayer();
        auto& enemies = currentLevel->getEnemies();

        int round = 0;
        while (player->isAlive()) {
            round++;
            std::cout << "\n--- 第 " << round << " 轮战斗 ---\n";
            std::cout << "玩家血量: " << player->getHealth() << "/" << player->getMaxHealth() << "\n";
            std::cout << "剩余敌人: " << currentLevel->getTotalEnemies() - currentLevel->getDefeatedEnemies() << "\n";

            // 玩家选择行动
            std::cout << "\n选择行动:\n";
            std::cout << "1. 攻击敌人\n";
            std::cout << "2. 防守\n";
            std::cout << "3. 治疗\n";
            std::cout << "请输入选择 (1-3): ";
            
            int choice;
            std::cin >> choice;

            if (choice < 1 || choice > 3) {
                std::cout << "无效选择，请重新输入！\n";
                continue;
            }

            // 玩家行动
            if (choice == 1) {
                // 攻击敌人
                bool enemyDefeated = false;
                for (auto& enemy : enemies) {
                    if (enemy->isAlive()) {
                        int damage = player->attack();
                        if (enemy->takeDamage(damage)) {
                            std::cout << "成功击败一个敌人！\n";
                            eventManager.notifyEnemyDefeated(currentLevel->getDefeatedEnemies());
                            enemyDefeated = true;
                        } else {
                            std::cout << "对敌人造成 " << damage << " 伤害！\n";
                        }
                        break;
                    }
                }
                if (!enemyDefeated) {
                    std::cout << "没有选中任何敌人。\n";
                }
            } else if (choice == 2) {
                // 防守（减少下轮伤害）
                std::cout << "玩家选择防守，下轮伤害减半！\n";
            } else if (choice == 3) {
                // 治疗
                if (player->getHealth() < player->getMaxHealth()) {
                    player->heal(30);
                    std::cout << "治疗完成，恢复30点生命值！\n";
                } else {
                    std::cout << "生命值已满，治疗无效。\n";
                }
            }

            // 检查是否通关
            if (currentLevel->getDefeatedEnemies() == currentLevel->getTotalEnemies()) {
                std::cout << "\n恭喜！击败了所有敌人！\n";
                eventManager.notifyLevelComplete(currentLevelNumber);
                return true;
            }

            // 敌人反击
            bool defendMode = (choice == 2);
            for (auto& enemy : enemies) {
                if (enemy->isAlive()) {
                    int damage = enemy->getAttackPower();
                    if (defendMode) {
                        damage = damage / 2;
                        std::cout << "因防守状态，敌人伤害减半: " << damage << "\n";
                    } else {
                        std::cout << "敌人造成 " << damage << " 伤害！\n";
                    }
                    player->takeDamage(damage);
                    break;
                }
            }

            eventManager.notifyPlayerDamaged(player->getHealth());

            if (!player->isAlive()) {
                std::cout << "\n游戏结束！玩家被击败了。\n";
                eventManager.notifyGameOver(false);
                return false;
            }
        }

        return false;
    }

    // 运行完整游戏
    void runGame() {
        initGame();

        for (int level = 1; level <= 3; level++) {
            if (!loadLevel(level)) {
                std::cout << "加载第 " << level << " 关失败！\n";
                return;
            }

            if (!runCurrentLevel()) {
                std::cout << "\n游戏失败！\n";
                isGameRunning = false;
                return;
            }

            if (level < 3) {
                std::cout << "\n按 Enter 继续下一关...\n";
                std::cin.ignore();
                std::cin.get();
            }
        }

        std::cout << "\n========================================\n";
        std::cout << "恭喜！你完成了红军长征的全部关卡！\n";
        std::cout << "长征胜利！\n";
        std::cout << "========================================\n";
        eventManager.notifyGameOver(true);
        isGameRunning = false;
    }

    // 注册事件观察者
    void registerObserver(GameEventObserver* observer) {
        eventManager.addObserver(observer);
    }

    // 移除事件观察者
    void unregisterObserver(GameEventObserver* observer) {
        eventManager.removeObserver(observer);
    }

    bool getIsGameRunning() const { return isGameRunning; }
};

// 单例实例初始化
GameManager* GameManager::instance = nullptr;

#endif // GAME_MANAGER_H

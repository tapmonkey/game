#ifndef LEVEL_FACTORY_H
#define LEVEL_FACTORY_H

#include "Level.h"
#include "DifficultyStrategy.h"
#include <memory>

// 第一关 - 遵义会议
class Level1_Guizhou : public Level {
public:
    Level1_Guizhou()
        : Level(1, "遵义会议", "在贵州遵义，红军召开遵义会议，确立新的领导核心。") {}
    
    void initialize() override {
        difficultyStrategy = std::make_unique<EasyStrategy>();
        
        player = std::make_unique<Player>(
            difficultyStrategy->getPlayerHealth(),
            difficultyStrategy->getDamagePerHit()
        );
        
        int enemyCount = difficultyStrategy->getEnemyCount();
        for (int i = 0; i < enemyCount; i++) {
            enemies.push_back(std::make_unique<Enemy>(
                difficultyStrategy->getEnemyHealth(),
                5
            ));
        }
    }
};

// 第二关 - 四渡赤水
class Level2_RedRiver : public Level {
public:
    Level2_RedRiver()
        : Level(2, "四渡赤水", "红军在赤水河地区展开战略转移，四次渡过赤水。") {}
    
    void initialize() override {
        difficultyStrategy = std::make_unique<NormalStrategy>();
        
        player = std::make_unique<Player>(
            difficultyStrategy->getPlayerHealth(),
            difficultyStrategy->getDamagePerHit()
        );
        
        int enemyCount = difficultyStrategy->getEnemyCount();
        for (int i = 0; i < enemyCount; i++) {
            enemies.push_back(std::make_unique<Enemy>(
                difficultyStrategy->getEnemyHealth(),
                7
            ));
        }
    }
};

// 第三关 - 翻越雪山
class Level3_SnowMountain : public Level {
public:
    Level3_SnowMountain()
        : Level(3, "翻越雪山", "红军翻越终年积雪的高山，克服恶劣环境继续前进。") {}
    
    void initialize() override {
        difficultyStrategy = std::make_unique<HardStrategy>();
        
        player = std::make_unique<Player>(
            difficultyStrategy->getPlayerHealth(),
            difficultyStrategy->getDamagePerHit()
        );
        
        int enemyCount = difficultyStrategy->getEnemyCount();
        for (int i = 0; i < enemyCount; i++) {
            enemies.push_back(std::make_unique<Enemy>(
                difficultyStrategy->getEnemyHealth(),
                10
            ));
        }
    }
};

// 工厂模式 - 关卡工厂
class LevelFactory {
public:
    static std::unique_ptr<Level> createLevel(int levelNumber) {
        switch (levelNumber) {
            case 1:
                return std::make_unique<Level1_Guizhou>();
            case 2:
                return std::make_unique<Level2_RedRiver>();
            case 3:
                return std::make_unique<Level3_SnowMountain>();
            default:
                return nullptr;
        }
    }
};

#endif // LEVEL_FACTORY_H

#include <iostream>
#include "../include/GameManager.h"
#include "../include/GameEvent.h"
// 在 Windows 控制台中正确显示 UTF-8 中文
#ifdef _WIN32
#include <windows.h>
#endif

// 日志观察者 - 实现观察者模式
class GameLogger : public GameEventObserver {
public:
    void onGameStart() override {
        std::cout << "[日志] 游戏启动\n";
    }

    void onLevelComplete(int level) override {
        std::cout << "[日志] 第 " << level << " 关完成\n";
    }

    void onGameOver(bool victory) override {
        if (victory) {
            std::cout << "[日志] 游戏胜利\n";
        } else {
            std::cout << "[日志] 游戏失败\n";
        }
    }

    void onEnemyDefeated(int enemyCount) override {
        std::cout << "[日志] 敌人被击败，已击败 " << enemyCount << " 个敌人\n";
    }

    void onPlayerDamaged(int health) override {
        std::cout << "[日志] 玩家受伤，当前血量: " << health << "\n";
    }
};

int main() {
    // 在 Windows 下切换控制台到 UTF-8，以避免中文输出乱码
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    // 单例模式 - 获取游戏管理器实例
    GameManager* gameManager = GameManager::getInstance();
    
    // 观察者模式 - 创建日志观察者并注册
    GameLogger logger;
    gameManager->registerObserver(&logger);

    // 运行游戏
    gameManager->runGame();

    return 0;
}

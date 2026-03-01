#ifndef GAME_EVENT_H
#define GAME_EVENT_H

#include <vector>
#include <iostream>
#include <string>
#include <algorithm>

// 观察者模式 - 事件观察者接口
class GameEventObserver {
public:
    virtual ~GameEventObserver() = default;
    virtual void onGameStart() {}
    virtual void onLevelComplete(int level) {}
    virtual void onGameOver(bool victory) {}
    virtual void onEnemyDefeated(int enemyCount) {}
    virtual void onPlayerDamaged(int health) {}
};

// 观察者模式 - 事件发布者
class GameEventManager {
private:
    std::vector<GameEventObserver*> observers;

public:
    void addObserver(GameEventObserver* observer) {
        observers.push_back(observer);
    }

    void removeObserver(GameEventObserver* observer) {
        auto it = std::find(observers.begin(), observers.end(), observer);
        if (it != observers.end()) {
            observers.erase(it);
        }
    }

    void notifyGameStart() {
        for (auto obs : observers) {
            obs->onGameStart();
        }
    }

    void notifyLevelComplete(int level) {
        for (auto obs : observers) {
            obs->onLevelComplete(level);
        }
    }

    void notifyGameOver(bool victory) {
        for (auto obs : observers) {
            obs->onGameOver(victory);
        }
    }

    void notifyEnemyDefeated(int count) {
        for (auto obs : observers) {
            obs->onEnemyDefeated(count);
        }
    }

    void notifyPlayerDamaged(int health) {
        for (auto obs : observers) {
            obs->onPlayerDamaged(health);
        }
    }
};

#endif // GAME_EVENT_H

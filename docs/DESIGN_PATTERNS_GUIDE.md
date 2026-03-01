# 红军长征游戏 - 设计模式详细说明

## 项目概述

此项目是一款基于C++的红军长征主题游戏，展示了如何在实际项目中应用设计模式。游戏包含3个难度递增的关卡，每个关卡都对应红军长征历史上的重要事件。

## 5大设计模式详解

### 1️⃣ 单例模式 (Singleton Pattern)

**定义**：确保一个类只有一个实例，并提供全局访问点。

**实现文件**：`include/GameManager.h`

**核心代码**：
```cpp
class GameManager {
private:
    static GameManager* instance;
    GameManager() {}  // 私有构造函数
    
public:
    static GameManager* getInstance() {
        if (instance == nullptr) {
            instance = new GameManager();
        }
        return instance;
    }
};
```

**在游戏中的体现**：
- `GameManager` 是游戏的全局管理器，控制游戏流程、关卡切换、事件管理等
- 通过 `getInstance()` 获取唯一实例

**优势**：
- ✅ 避免游戏管理器被多次创建，浪费资源
- ✅ 提供全局访问点，便于其他模块获取游戏状态
- ✅ 确保游戏逻辑的统一性

**代码示例**：
```cpp
int main() {
    GameManager* gameManager = GameManager::getInstance();  // 获取唯一实例
    gameManager->runGame();
}
```

---

### 2️⃣ 策略模式 (Strategy Pattern)

**定义**：定义一系列算法，将它们都封装起来，并使它们可以互相替换。

**实现文件**：`include/DifficultyStrategy.h`

**核心代码**：
```cpp
// 策略接口
class DifficultyStrategy {
public:
    virtual int getEnemyCount() const = 0;
    virtual int getEnemyHealth() const = 0;
    virtual int getPlayerHealth() const = 0;
    virtual int getDamagePerHit() const = 0;
};

// 具体策略
class EasyStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 2; }
    int getEnemyHealth() const override { return 30; }
    int getPlayerHealth() const override { return 100; }
    int getDamagePerHit() const override { return 15; }
};

class NormalStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 5; }
    int getEnemyHealth() const override { return 50; }
    int getPlayerHealth() const override { return 80; }
    int getDamagePerHit() const override { return 12; }
};

class HardStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 8; }
    int getEnemyHealth() const override { return 80; }
    int getPlayerHealth() const override { return 60; }
    int getDamagePerHit() const override { return 10; }
};
```

**在游戏中的体现**：

| 关卡 | 策略类 | 敌人数量 | 敌人血量 | 玩家血量 | 伤害值 |
|-----|-------|--------|--------|---------|-------|
| 第1关 | EasyStrategy | 2 | 30 | 100 | 15 |
| 第2关 | NormalStrategy | 5 | 50 | 80 | 12 |
| 第3关 | HardStrategy | 8 | 80 | 60 | 10 |

**优势**：
- ✅ 方便添加新的难度策略，无需修改现有代码
- ✅ 减少 if-else 语句的使用
- ✅ 便于测试不同难度的平衡性

**代码示例**：
```cpp
// 关卡初始化时选择策略
void Level1_Guizhou::initialize() {
    difficultyStrategy = std::make_unique<EasyStrategy>();
    player = std::make_unique<Player>(
        difficultyStrategy->getPlayerHealth(),
        difficultyStrategy->getDamagePerHit()
    );
}
```

---

### 3️⃣ 工厂模式 (Factory Pattern)

**定义**：定义一个创建对象的接口，让子类决定实例化哪个类。

**实现文件**：`include/LevelFactory.h`

**核心代码**：
```cpp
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
```

**关卡类定义**：
```cpp
class Level1_Guizhou : public Level {
    // 遵义会议关卡 - 简单难度
};

class Level2_RedRiver : public Level {
    // 四渡赤水关卡 - 中等难度
};

class Level3_SnowMountain : public Level {
    // 翻越雪山关卡 - 困难难度
};
```

**在游戏中的体现**：
- 游戏加载关卡时调用工厂方法，根据关卡号创建相应的关卡对象
- 隐藏了每个关卡的具体创建细节

**优势**：
- ✅ 集中关卡创建逻辑，便于维护
- ✅ 添加新关卡时只需在工厂中添加 case，不需修改客户端代码
- ✅ 提高代码的可维护性和可扩展性

**代码示例**：
```cpp
bool GameManager::loadLevel(int levelNum) {
    currentLevel = LevelFactory::createLevel(levelNum);  // 使用工厂创建关卡
    if (currentLevel) {
        currentLevel->initialize();
        return true;
    }
    return false;
}
```

---

### 4️⃣ 观察者模式 (Observer Pattern)

**定义**：定义对象间的一种一对多的依赖关系，当一个对象的状态发生改变时，所有依赖于它的对象都得到通知。

**实现文件**：`include/GameEvent.h` 和 `src/main.cpp`

**核心代码**：
```cpp
// 观察者接口
class GameEventObserver {
public:
    virtual void onGameStart() {}
    virtual void onLevelComplete(int level) {}
    virtual void onGameOver(bool victory) {}
    virtual void onEnemyDefeated(int enemyCount) {}
    virtual void onPlayerDamaged(int health) {}
};

// 事件发布者
class GameEventManager {
private:
    std::vector<GameEventObserver*> observers;
public:
    void addObserver(GameEventObserver* observer) { ... }
    void notifyGameStart() {
        for (auto obs : observers) {
            obs->onGameStart();
        }
    }
    // 其他通知方法...
};

// 具体观察者
class GameLogger : public GameEventObserver {
public:
    void onGameStart() override {
        std::cout << "[日志] 游戏启动\n";
    }
    void onLevelComplete(int level) override {
        std::cout << "[日志] 第 " << level << " 关完成\n";
    }
    void onEnemyDefeated(int enemyCount) override {
        std::cout << "[日志] 敌人被击败，已击败 " << enemyCount << " 个敌人\n";
    }
};
```

**在游戏中的体现**：
- 当游戏启动、关卡完成、敌人被击败、玩家受伤等重要事件发生时，`GameEventManager` 发送通知
- 所有注册的观察者（如 `GameLogger`）都会收到通知并做出相应反应

**事件流程**：
```
游戏事件发生
    ↓
GameEventManager 触发通知方法
    ↓
所有观察者的相应方法被调用
    ↓
观察者执行自己的处理逻辑（如日志输出）
```

**优势**：
- ✅ 事件发生者和处理者解耦
- ✅ 支持多个观察者，易于扩展（如添加声音、统计、UI更新等）
- ✅ 动态添加/移除观察者，不需要修改事件发布者代码

**代码示例**：
```cpp
int main() {
    GameManager* gameManager = GameManager::getInstance();
    GameLogger logger;
    gameManager->registerObserver(&logger);  // 注册观察者
    gameManager->runGame();  // 游戏中会自动通知观察者
}
```

**可扩展性示例**：
```cpp
// 未来可以添加更多观察者
class SoundObserver : public GameEventObserver {
    void onEnemyDefeated(int count) override {
        playSound("victory.wav");  // 播放胜利音效
    }
};

class StatisticsObserver : public GameEventObserver {
    void onEnemyDefeated(int count) override {
        incrementStatistic("enemies_defeated", count);
    }
};
```

---

### 5️⃣ 命令模式 (Command Pattern)

**定义**：将一个请求封装为一个对象，使得可以参数化客户端的请求、对请求排队和记录请求日志，以及支持可撤销的操作。

**实现文件**：`include/GameCommand.h`

**核心代码**：
```cpp
// 命令接口
class GameCommand {
public:
    virtual bool execute() = 0;
    virtual void undo() = 0;
};

// 具体命令 - 攻击
class AttackCommand : public GameCommand {
private:
    Player* player;
    Enemy* targetEnemy;
    int lastEnemyHealth;
public:
    AttackCommand(Player* p, Enemy* e) : player(p), targetEnemy(e) {}
    
    bool execute() override {
        int damage = player->attack();
        return targetEnemy->takeDamage(damage);
    }
    
    void undo() override {
        // 恢复敌人血量
    }
};

// 具体命令 - 防守
class DefendCommand : public GameCommand {
    bool execute() override {
        // 执行防守逻辑
        return true;
    }
    void undo() override { /* ... */ }
};

// 具体命令 - 治疗
class HealCommand : public GameCommand {
    bool execute() override {
        player->heal(30);
        return true;
    }
    void undo() override { /* ... */ }
};
```

**在游戏中的体现**：

游戏战斗循环中，玩家选择行动时执行相应的命令：
```cpp
if (choice == 1) {
    AttackCommand cmd(player, enemy);
    bool enemyDefeated = cmd.execute();
} else if (choice == 2) {
    DefendCommand cmd(player);
    cmd.execute();
} else if (choice == 3) {
    HealCommand cmd(player, 30);
    cmd.execute();
}
```

**优势**：
- ✅ 命令可以被参数化，便于传递
- ✅ 支持命令的撤销和重做
- ✅ 便于实现命令队列、命令日志等高级功能
- ✅ 易于添加新的游戏命令

**扩展示例**：
```cpp
// 命令队列 - 记录玩家的所有操作
std::vector<std::unique_ptr<GameCommand>> commandHistory;

// 执行命令并记录
void executeAndRecord(std::unique_ptr<GameCommand> cmd) {
    cmd->execute();
    commandHistory.push_back(std::move(cmd));
}

// 撤销上一步
void undoLastCommand() {
    if (!commandHistory.empty()) {
        commandHistory.back()->undo();
        commandHistory.pop_back();
    }
}
```

---

## 设计模式应用总结

| 模式 | 解决的问题 | 在游戏中的应用 | 核心文件 |
|-----|---------|------------|--------|
| **单例** | 防止重复创建全局对象 | 唯一的游戏管理器 | GameManager.h |
| **策略** | 支持不同的算法变体 | 三种难度策略 | DifficultyStrategy.h |
| **工厂** | 隐藏对象创建细节 | 创建不同的关卡 | LevelFactory.h |
| **观察者** | 实现松耦合的事件通知 | 游戏事件发布-订阅 | GameEvent.h |
| **命令** | 将操作封装为对象 | 游戏命令执行 | GameCommand.h |

---

## 编译和运行指南

### Windows 用户

1. 安装 MinGW 或 Visual Studio
2. 打开 PowerShell 进入项目目录
3. 运行编译脚本：
   ```powershell
   .\compile.bat
   ```
4. 运行游戏：
   ```powershell
   .\game.exe
   ```

### Linux/Mac 用户

1. 安装 G++ 编译器：
   ```bash
   # Ubuntu/Debian
   sudo apt-get install g++
   # macOS
   brew install gcc
   ```

2. 编译游戏：
   ```bash
   cd /path/to/game
   g++ -std=c++17 -I./include src/main.cpp -o game
   ```

3. 运行游戏：
   ```bash
   ./game
   ```

---

## 项目结构

```
game/
├── include/                    # 头文件目录
│   ├── GameEvent.h            # 观察者模式实现
│   ├── DifficultyStrategy.h   # 策略模式实现
│   ├── Level.h                # 关卡基类和实体类
│   ├── LevelFactory.h         # 工厂模式实现
│   ├── GameCommand.h          # 命令模式实现
│   └── GameManager.h          # 单例模式实现（游戏核心）
├── src/                        # 源文件目录
│   └── main.cpp               # 程序入口点
├── docs/                       # 文档目录
│   └── DESIGN_DOCUMENT.md     # 本文档
├── README.md                   # 项目说明
├── compile.bat                 # Windows 编译脚本
└── Makefile                    # Linux/Mac 编译脚本
```

---

## 游戏规则

### 基本规则
- 玩家和敌人轮流行动
- 玩家血量降至0则失败
- 击败所有敌人则通关

### 行动选项

| 行动 | 效果 | 特点 |
|-----|------|------|
| 攻击 | 对敌人造成伤害 | 直接伤害，可能击败敌人 |
| 防守 | 下轮伤害减半 | 防御性行动，可保护自己 |
| 治疗 | 恢复30血量 | 回复性行动，不能超过最大血量 |

---

## 关卡难度对比

### 第一关：遵义会议（EasyStrategy）
- 敌人数量：2
- 敌人血量：30
- 玩家血量：100
- 玩家伤害：15
- **难度**：⭐ 入门

### 第二关：四渡赤水（NormalStrategy）
- 敌人数量：5
- 敌人血量：50
- 玩家血量：80
- 玩家伤害：12
- **难度**：⭐⭐⭐ 中等

### 第三关：翻越雪山（HardStrategy）
- 敌人数量：8
- 敌人血量：80
- 玩家血量：60
- 玩家伤害：10
- **难度**：⭐⭐⭐⭐⭐ 困难

---

## 设计思路总结

这个项目展示了如何使用设计模式来构建一个灵活、可扩展的游戏系统：

1. **单例模式**确保游戏只有一个管理器
2. **策略模式**让不同难度的关卡参数灵活配置
3. **工厂模式**集中管理关卡的创建
4. **观察者模式**让游戏事件和处理逻辑解耦
5. **命令模式**将玩家的操作封装为可执行的对象

这些模式共同作用，使得代码更加：
- **可维护** - 逻辑清晰，易于定位问题
- **可扩展** - 添加新功能时改动最小
- **可重用** - 代码模块化，可用于其他项目
- **易测试** - 各模块独立，便于单元测试

---

**祝你游戏愉快！** 🎮✨

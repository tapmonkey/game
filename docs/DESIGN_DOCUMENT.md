# 红军长征游戏 - 设计文档

## 项目概述

**红军长征游戏**是一款基于历史背景的通关模式游戏，包含3个不同的关卡，每个关卡代表红军长征过程中的重要历史事件。该项目使用C++开发，并运用了多种经典的设计模式来实现软件架构。

## 游戏关卡设计

### 第一关：遵义会议（简单难度）
- **历史背景**：1935年1月，中共中央在贵州遵义召开会议，确立了新的领导核心。
- **难度参数**：敌人数量：2 | 敌人血量：30 | 玩家血量：100
- **游戏目标**：击败所有敌人

### 第二关：四渡赤水（中等难度）
- **历史背景**：红军在赤水河地区展开战略转移，四次渡过赤水，以少胜多。
- **难度参数**：敌人数量：5 | 敌人血量：50 | 玩家血量：80
- **游戏目标**：在敌人众多的情况下坚持到底

### 第三关：翻越雪山（困难难度）
- **历史背景**：红军翻越终年积雪的高山，克服了恶劣的自然环境。
- **难度参数**：敌人数量：8 | 敌人血量：80 | 玩家血量：60
- **游戏目标**：面对最强的挑战，完成长征

## 应用的设计模式

### 1. **单例模式（Singleton Pattern）** ✓
**位置**：`include/GameManager.h`

**目的**：确保游戏全局只有一个管理器实例。

**实现方式**：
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

**好处**：
- 全局访问点，便于管理游戏全局状态
- 确保游戏资源不重复初始化
- 便于游戏流程控制

---

### 2. **策略模式（Strategy Pattern）** ✓
**位置**：`include/DifficultyStrategy.h`

**目的**：根据难度动态改变游戏参数（敌人数量、血量、伤害等）。

**实现方式**：
```cpp
class DifficultyStrategy {
public:
    virtual int getEnemyCount() const = 0;
    virtual int getEnemyHealth() const = 0;
    virtual int getPlayerHealth() const = 0;
    virtual int getDamagePerHit() const = 0;
};

// 三种具体策略
class EasyStrategy : public DifficultyStrategy { ... };    // 简单
class NormalStrategy : public DifficultyStrategy { ... };  // 中等
class HardStrategy : public DifficultyStrategy { ... };    // 困难
```

**应用场景**：
```cpp
void Level1_Guizhou::initialize() {
    difficultyStrategy = std::make_unique<EasyStrategy>();
    // 使用策略中定义的参数初始化关卡
}
```

**好处**：
- 灵活切换游戏难度
- 易于添加新的难度策略
- 避免使用大量的 if-else 语句

---

### 3. **工厂模式（Factory Pattern）** ✓
**位置**：`include/LevelFactory.h`

**目的**：负责创建不同的关卡对象，解耦关卡创建逻辑。

**实现方式**：
```cpp
class LevelFactory {
public:
    static std::unique_ptr<Level> createLevel(int levelNumber) {
        switch (levelNumber) {
            case 1: return std::make_unique<Level1_Guizhou>();
            case 2: return std::make_unique<Level2_RedRiver>();
            case 3: return std::make_unique<Level3_SnowMountain>();
            default: return nullptr;
        }
    }
};
```

**应用场景**：
```cpp
bool GameManager::loadLevel(int levelNum) {
    currentLevel = LevelFactory::createLevel(levelNum);
    if (currentLevel) {
        currentLevel->initialize();
        return true;
    }
    return false;
}
```

**好处**：
- 集中关卡创建逻辑
- 便于添加新关卡而无需修改客户端代码
- 提高代码的可维护性

---

### 4. **观察者模式（Observer Pattern）** ✓
**位置**：`include/GameEvent.h` 和 `src/main.cpp`

**目的**：实现游戏事件的发布-订阅机制，对游戏中的关键事件进行监听和响应。

**实现方式**：
```cpp
class GameEventObserver {
public:
    virtual void onGameStart() {}
    virtual void onLevelComplete(int level) {}
    virtual void onGameOver(bool victory) {}
    virtual void onEnemyDefeated(int enemyCount) {}
    virtual void onPlayerDamaged(int health) {}
};

class GameEventManager {
private:
    std::vector<GameEventObserver*> observers;
public:
    void addObserver(GameEventObserver* observer) { ... }
    void notifyGameStart() { 
        for (auto obs : observers) obs->onGameStart(); 
    }
    // 其他通知方法...
};
```

**具体观察者实现**：
```cpp
class GameLogger : public GameEventObserver {
public:
    void onGameStart() override {
        std::cout << "[日志] 游戏启动\n";
    }
    // 其他事件处理...
};
```

**应用场景**：
```cpp
int main() {
    GameManager* gameManager = GameManager::getInstance();
    GameLogger logger;
    gameManager->registerObserver(&logger);  // 注册观察者
    gameManager->runGame();
}
```

**好处**：
- 事件和处理逻辑解耦
- 易于添加新的观察者（如声音、统计等）
- 支持多个观察者同时监听事件

---

### 5. **命令模式（Command Pattern）** ✓
**位置**：`include/GameCommand.h`

**目的**：将游戏命令（攻击、防守、治疗）封装为对象，支持命令的执行和撤销。

**实现方式**：
```cpp
class GameCommand {
public:
    virtual bool execute() = 0;
    virtual void undo() = 0;
};

class AttackCommand : public GameCommand {
    bool execute() override { /* 执行攻击 */ }
    void undo() override { /* 撤销攻击 */ }
};

class DefendCommand : public GameCommand {
    bool execute() override { /* 执行防守 */ }
    void undo() override { /* 撤销防守 */ }
};

class HealCommand : public GameCommand {
    bool execute() override { /* 执行治疗 */ }
    void undo() override { /* 撤销治疗 */ }
};
```

**应用场景**：
```cpp
bool GameManager::runCurrentLevel() {
    // 根据玩家选择执行命令
    if (choice == 1) {
        AttackCommand cmd(player, enemy);
        bool enemyDefeated = cmd.execute();
    }
    // ...
}
```

**好处**：
- 命令可以被参数化、队列化和日志化
- 支持命令的撤销和重做
- 便于扩展新的游戏命令

---

## 项目文件结构

```
d:\game\
├── include\
│   ├── GameEvent.h          # 观察者模式 - 事件管理
│   ├── DifficultyStrategy.h # 策略模式 - 难度策略
│   ├── Level.h              # 关卡基类和实体类
│   ├── LevelFactory.h       # 工厂模式 - 关卡工厂
│   ├── GameCommand.h        # 命令模式 - 游戏命令
│   └── GameManager.h        # 单例模式 - 游戏管理器
├── src\
│   └── main.cpp             # 主程序入口
├── compile.bat              # 编译脚本
└── docs\
    └── DESIGN_DOCUMENT.md   # 本文档
```

## 编译和运行

### 编译步骤（Windows）：

1. **安装 G++**（如未安装）
   - 下载 MinGW 或使用 Visual Studio C++ 工具

2. **编译游戏**
   ```bash
   cd d:\game
   compile.bat
   ```
   或手动执行：
   ```bash
   g++ -std=c++17 -I./include src/main.cpp -o game.exe
   ```

3. **运行游戏**
   ```bash
   game.exe
   ```

### 编译步骤（Linux/Mac）：

```bash
cd /path/to/game
g++ -std=c++17 -I./include src/main.cpp -o game
./game
```

## 游戏流程

```
开始游戏
  ↓
初始化游戏管理器（单例）
  ↓
注册事件观察者
  ↓
第一关：遵义会议（简单难度）
  ├─ 加载关卡（工厂模式）
  ├─ 初始化难度策略（策略模式）
  ├─ 战斗循环
  │  ├─ 玩家选择行动
  │  ├─ 执行命令（命令模式）
  │  ├─ 发送事件通知（观察者模式）
  │  └─ 敌人反击
  └─ 通关或失败
  ↓
第二关：四渡赤水（中等难度）
  └─ 重复第一关流程...
  ↓
第三关：翻越雪山（困难难度）
  └─ 重复第一关流程...
  ↓
游戏结束
```

## 设计模式总结表

| 模式名称 | 实现位置 | 核心目的 | 主要类 |
|---------|--------|--------|------|
| **单例** | GameManager.h | 全局唯一实例 | GameManager |
| **策略** | DifficultyStrategy.h | 灵活切换难度 | EasyStrategy, NormalStrategy, HardStrategy |
| **工厂** | LevelFactory.h | 解耦关卡创建 | LevelFactory, Level1/2/3 |
| **观察者** | GameEvent.h | 事件发布-订阅 | GameEventManager, GameLogger |
| **命令** | GameCommand.h | 封装游戏操作 | AttackCommand, DefendCommand, HealCommand |

## 扩展建议

1. **添加新难度**：在 `DifficultyStrategy.h` 中创建新的策略类
2. **添加新关卡**：创建继承自 `Level` 的新类，并在工厂中注册
3. **添加新观察者**：继承 `GameEventObserver`，实现新的事件处理逻辑
4. **添加新命令**：继承 `GameCommand`，实现新的游戏操作
5. **持久化保存**：在 `GameManager` 中添加保存/加载游戏状态的功能

## 总结

这个游戏项目通过应用5种经典设计模式，展示了如何使用面向对象设计原则来构建可扩展、可维护的软件系统。每个设计模式都在特定的场景中发挥了重要作用，使得代码更加灵活、易于扩展和维护。

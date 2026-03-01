# 🎮 红军长征游戏 - 设计模式完整体现

## 项目快速概览

| 项目属性 | 详情 |
|--------|------|
| **项目名称** | 红军长征游戏 |
| **开发语言** | C++17 |
| **游戏类型** | 文本冒险通关游戏 |
| **关卡数量** | 3个 |
| **设计模式** | 5种 |
| **代码文件** | 7个 |
| **文档文件** | 6个 |
| **项目状态** | ✅ 完成并可运行 |

---

## 🎯 5种设计模式详细对照表

### 1. 单例模式 (Singleton Pattern)

**文件位置**: `include/GameManager.h`

**设计意图**：确保一个类只有一个实例，并提供全局访问点。

**在游戏中的体现**：
```cpp
// 实现方式
class GameManager {
private:
    static GameManager* instance;
    GameManager() {}  // 私有构造函数，防止外部创建
    
public:
    static GameManager* getInstance() {
        if (instance == nullptr) {
            instance = new GameManager();
        }
        return instance;
    }
};

// 使用方式
int main() {
    GameManager* mgr = GameManager::getInstance();  // 获取唯一实例
    mgr->runGame();
}
```

**核心职责**：
- 🎮 管理整个游戏的生命周期
- 🔄 控制关卡加载和切换
- 📢 管理事件系统
- ⚙️ 维护全局游戏状态

**设计优势**：
- ✅ 避免创建多个游戏管理器
- ✅ 提供统一的全局访问点
- ✅ 简化游戏状态管理

---

### 2. 策略模式 (Strategy Pattern)

**文件位置**: `include/DifficultyStrategy.h`

**设计意图**：定义一系列算法，将它们都封装起来，并使它们可以互相替换。

**在游戏中的体现**：

```cpp
// 策略接口
class DifficultyStrategy {
public:
    virtual int getEnemyCount() const = 0;
    virtual int getEnemyHealth() const = 0;
    virtual int getPlayerHealth() const = 0;
    virtual int getDamagePerHit() const = 0;
    virtual std::string getDescription() const = 0;
};

// 三个具体策略
class EasyStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 2; }
    int getEnemyHealth() const override { return 30; }
    int getPlayerHealth() const override { return 100; }
    int getDamagePerHit() const override { return 15; }
    std::string getDescription() const override { return "简单难度"; }
};

class NormalStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 5; }
    int getEnemyHealth() const override { return 50; }
    int getPlayerHealth() const override { return 80; }
    int getDamagePerHit() const override { return 12; }
    std::string getDescription() const override { return "中等难度"; }
};

class HardStrategy : public DifficultyStrategy {
    int getEnemyCount() const override { return 8; }
    int getEnemyHealth() const override { return 80; }
    int getPlayerHealth() const override { return 60; }
    int getDamagePerHit() const override { return 10; }
    std::string getDescription() const override { return "困难难度"; }
};
```

**关卡应用**：
- 🟢 第1关（遵义会议）→ EasyStrategy
- 🟡 第2关（四渡赤水）→ NormalStrategy
- 🔴 第3关（翻越雪山）→ HardStrategy

**设计优势**：
- ✅ 灵活切换难度参数
- ✅ 避免大量 if-else 语句
- ✅ 易于添加新的难度策略
- ✅ 策略参数可动态配置

---

### 3. 工厂模式 (Factory Pattern)

**文件位置**: `include/LevelFactory.h`

**设计意图**：定义一个创建对象的接口，让子类决定实例化哪个类。

**在游戏中的体现**：

```cpp
// 三个具体关卡类
class Level1_Guizhou : public Level {
public:
    Level1_Guizhou() : Level(1, "遵义会议", "...") {}
    void initialize() override {
        difficultyStrategy = std::make_unique<EasyStrategy>();
        // 初始化玩家和敌人
    }
};

class Level2_RedRiver : public Level {
public:
    Level2_RedRiver() : Level(2, "四渡赤水", "...") {}
    void initialize() override {
        difficultyStrategy = std::make_unique<NormalStrategy>();
        // 初始化玩家和敌人
    }
};

class Level3_SnowMountain : public Level {
public:
    Level3_SnowMountain() : Level(3, "翻越雪山", "...") {}
    void initialize() override {
        difficultyStrategy = std::make_unique<HardStrategy>();
        // 初始化玩家和敌人
    }
};

// 工厂类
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

**使用方式**：
```cpp
// 游戏加载关卡
bool loadLevel(int levelNum) {
    currentLevel = LevelFactory::createLevel(levelNum);  // 工厂创建
    if (currentLevel) {
        currentLevel->initialize();
        return true;
    }
    return false;
}
```

**设计优势**：
- ✅ 集中管理关卡创建逻辑
- ✅ 隐藏关卡的创建细节
- ✅ 添加新关卡时无需修改客户端代码
- ✅ 便于测试和维护

---

### 4. 观察者模式 (Observer Pattern)

**文件位置**: `include/GameEvent.h` + `src/main.cpp`

**设计意图**：定义对象间的一种一对多的依赖关系，当一个对象的状态发生改变时，所有依赖于它的对象都得到通知。

**在游戏中的体现**：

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
    void addObserver(GameEventObserver* observer) {
        observers.push_back(observer);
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
    // 其他通知方法...
};

// 具体观察者 - 日志
class GameLogger : public GameEventObserver {
public:
    void onGameStart() override {
        std::cout << "[日志] 游戏启动\n";
    }
    
    void onLevelComplete(int level) override {
        std::cout << "[日志] 第 " << level << " 关完成\n";
    }
    
    void onEnemyDefeated(int enemyCount) override {
        std::cout << "[日志] 敌人被击败，已击败 " << enemyCount << " 个\n";
    }
    
    void onPlayerDamaged(int health) override {
        std::cout << "[日志] 玩家受伤，当前血量: " << health << "\n";
    }
    
    void onGameOver(bool victory) override {
        if (victory) {
            std::cout << "[日志] 游戏胜利\n";
        } else {
            std::cout << "[日志] 游戏失败\n";
        }
    }
};
```

**使用方式**：
```cpp
int main() {
    GameManager* gameManager = GameManager::getInstance();
    GameLogger logger;
    gameManager->registerObserver(&logger);  // 注册观察者
    gameManager->runGame();  // 游戏中自动通知观察者
}
```

**事件流程**：
```
游戏事件发生 (如敌人被击败)
    ↓
GameEventManager 调用 notifyEnemyDefeated()
    ↓
遍历所有观察者，调用其 onEnemyDefeated() 方法
    ↓
GameLogger 输出日志信息
```

**设计优势**：
- ✅ 事件发布者和处理者完全解耦
- ✅ 支持多个观察者同时监听
- ✅ 易于添加新的观察者（如声音、统计、UI更新）
- ✅ 动态添加/移除观察者

**可扩展性示例**：
```cpp
// 可以轻松添加新的观察者，无需修改现有代码
class SoundObserver : public GameEventObserver {
    void onEnemyDefeated(int count) override {
        playSound("victory.wav");  // 播放音效
    }
};

class ScoreObserver : public GameEventObserver {
    void onEnemyDefeated(int count) override {
        addScore(100 * count);  // 加分
    }
};

// 在 main 中注册新的观察者
gameManager->registerObserver(new SoundObserver());
gameManager->registerObserver(new ScoreObserver());
```

---

### 5. 命令模式 (Command Pattern)

**文件位置**: `include/GameCommand.h`

**设计意图**：将一个请求封装为一个对象，使得可以用不同的请求对客户进行参数化。

**在游戏中的体现**：

```cpp
// 命令接口
class GameCommand {
public:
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
    AttackCommand(Player* p, Enemy* e) 
        : player(p), targetEnemy(e), lastEnemyHealth(0) {}
    
    bool execute() override {
        if (!player->isAlive() || !targetEnemy->isAlive()) {
            return false;
        }
        lastEnemyHealth = targetEnemy->getHealth();
        int damage = player->attack();
        return targetEnemy->takeDamage(damage);  // 返回是否击败敌人
    }
    
    void undo() override {
        // 恢复敌人血量
        if (targetEnemy && lastEnemyHealth > 0) {
            // 恢复逻辑...
        }
    }
};

// 防守命令
class DefendCommand : public GameCommand {
private:
    Player* player;
    
public:
    DefendCommand(Player* p) : player(p) {}
    
    bool execute() override {
        if (!player->isAlive()) return false;
        // 防守逻辑（下轮伤害减半）
        return true;
    }
    
    void undo() override {
        // 取消防守状态
    }
};

// 治疗命令
class HealCommand : public GameCommand {
private:
    Player* player;
    int lastHealth;
    
public:
    HealCommand(Player* p, int amount = 30) 
        : player(p), lastHealth(0) {}
    
    bool execute() override {
        if (!player->isAlive()) return false;
        lastHealth = player->getHealth();
        player->heal(30);
        return true;
    }
    
    void undo() override {
        // 恢复之前的血量
    }
};
```

**使用方式**：
```cpp
// 游戏战斗循环中
if (choice == 1) {  // 攻击
    AttackCommand cmd(player, enemy);
    bool enemyDefeated = cmd.execute();
    if (enemyDefeated) {
        eventManager.notifyEnemyDefeated(defeatedCount);
    }
} else if (choice == 2) {  // 防守
    DefendCommand cmd(player);
    defendMode = cmd.execute();
} else if (choice == 3) {  // 治疗
    HealCommand cmd(player, 30);
    cmd.execute();
}
```

**设计优势**：
- ✅ 将操作封装为对象
- ✅ 支持命令的撤销和重做
- ✅ 便于实现命令队列
- ✅ 易于添加新的游戏命令

**高级应用**：
```cpp
// 命令历史记录
std::vector<std::unique_ptr<GameCommand>> commandHistory;

void executeAndRecord(std::unique_ptr<GameCommand> cmd) {
    cmd->execute();
    commandHistory.push_back(std::move(cmd));
}

void undoLastCommand() {
    if (!commandHistory.empty()) {
        commandHistory.back()->undo();
        commandHistory.pop_back();
    }
}
```

---

## 📊 设计模式综合对比

| 模式 | 解决的问题 | 实现位置 | 核心类 | 优势 |
|-----|---------|--------|-------|------|
| **单例** | 避免多个全局对象 | GameManager.h | GameManager | 全局唯一, 状态统一 |
| **策略** | 支持多个算法变体 | DifficultyStrategy.h | *Strategy | 灵活配置, 易扩展 |
| **工厂** | 隐藏创建细节 | LevelFactory.h | LevelFactory | 解耦创建, 集中管理 |
| **观察者** | 实现松耦合通知 | GameEvent.h | GameEventManager | 事件解耦, 易扩展 |
| **命令** | 将操作对象化 | GameCommand.h | GameCommand子类 | 可撤销, 可队列化 |

---

## 🎮 游戏流程与模式应用

```
main()
  ↓
GameManager::getInstance()  ✅ 单例模式
  ↓
registerObserver(&logger)   ✅ 观察者模式
  ↓
initGame() → notifyGameStart()
  ↓
[关卡循环]
  ├─ loadLevel(1) → LevelFactory::createLevel(1)  ✅ 工厂模式
  │  └─ initialize() → new EasyStrategy()  ✅ 策略模式
  │
  ├─ runCurrentLevel()
  │  └─ [战斗循环]
  │     ├─ 玩家选择行动
  │     ├─ new AttackCommand(player, enemy)  ✅ 命令模式
  │     ├─ cmd.execute()
  │     └─ notifyEnemyDefeated()  ✅ 观察者模式
  │
  └─ [重复关卡 2, 3...]
  ↓
游戏结束 → notifyGameOver()
```

---

## 💾 项目文件总清单

### 核心代码（7个文件）
```
include/
  ├── GameEvent.h (220行)      - 观察者模式核心
  ├── DifficultyStrategy.h (60行) - 策略模式核心
  ├── Level.h (80行)           - 关卡和实体定义
  ├── LevelFactory.h (75行)    - 工厂模式核心
  ├── GameCommand.h (80行)     - 命令模式核心
  └── GameManager.h (250行)    - 单例模式核心

src/
  └── main.cpp (50行)          - 程序入口和日志观察者
```

### 文档（6个文件）
```
├── README.md                          - 项目说明和快速开始
├── PROJECT_SUMMARY.md                 - 项目整体总结
├── QUICK_REFERENCE.md                 - 快速参考卡片
├── PROJECT_COMPLETION_REPORT.md       - 完成报告
├── DESIGN_PATTERNS_IN_GAME.md         - 本文件
└── docs/
    ├── DESIGN_DOCUMENT.md             - 详细设计文档
    └── DESIGN_PATTERNS_GUIDE.md       - 设计模式深度讲解
```

### 构建脚本（1个文件）
```
└── compile.bat                        - Windows编译脚本
```

**总计**：14个文件，约1000+行代码和文档

---

## 🚀 快速编译和运行

### Windows
```cmd
cd d:\game
compile.bat
game.exe
```

### Linux/Mac
```bash
cd /path/to/game
g++ -std=c++17 -I./include src/main.cpp -o game
./game
```

---

## 📈 学习路径建议

### 初级（理解基础）
1. 阅读 `README.md` - 了解项目
2. 运行游戏 - 体验功能
3. 阅读 `src/main.cpp` - 理解入口
4. 阅读 `QUICK_REFERENCE.md` - 快速查阅

### 中级（理解设计）
1. 研究 `GameManager.h` - 单例模式
2. 研究 `DifficultyStrategy.h` - 策略模式
3. 研究 `LevelFactory.h` - 工厂模式
4. 研究 `GameEvent.h` - 观察者模式
5. 研究 `GameCommand.h` - 命令模式

### 高级（深入学习）
1. 阅读 `docs/DESIGN_PATTERNS_GUIDE.md` - 深度讲解
2. 分析整个代码流程
3. 修改代码进行实验
4. 尝试添加新功能
5. 阅读 `PROJECT_SUMMARY.md` - 扩展建议

---

## 🎓 总结

这个项目完整而系统地展示了**5种经典设计模式**在实际游戏开发中的应用：

1. ✅ **单例模式** - 游戏管理器唯一实例
2. ✅ **策略模式** - 三种难度灵活配置
3. ✅ **工厂模式** - 三个关卡集中创建
4. ✅ **观察者模式** - 游戏事件发布-订阅
5. ✅ **命令模式** - 游戏操作对象化

每种模式都在特定的场景中发挥重要作用，相互配合形成一个**灵活、可维护、可扩展**的游戏系统。

---

**项目完成日期**: 2025年12月18日
**C++标准**: C++17
**设计模式**: 5种
**游戏关卡**: 3个
**项目状态**: ✅ 完成并可直接运行

**祝你学习和游戏愉快！** 🎮✨

# 快速参考 - 红军长征游戏

## 🚀 快速开始（3步）

### Step 1: 编译
```cmd
cd d:\game
compile.bat
```

### Step 2: 运行
```cmd
game.exe
```

### Step 3: 游戏
- 输入 1/2/3 选择行动
- 击败所有敌人通关
- 完成3个关卡获胜

---

## 📚 文件速查表

| 文件 | 作用 | 关键类 |
|-----|------|-------|
| `GameEvent.h` | 事件管理系统 | GameEventManager, GameLogger |
| `DifficultyStrategy.h` | 难度策略 | EasyStrategy, NormalStrategy, HardStrategy |
| `Level.h` | 关卡定义 | Level, Player, Enemy |
| `LevelFactory.h` | 关卡工厂 | LevelFactory, Level1/2/3 |
| `GameCommand.h` | 游戏命令 | AttackCommand, DefendCommand, HealCommand |
| `GameManager.h` | 游戏管理器 | GameManager (单例) |
| `main.cpp` | 程序入口 | main() |

---

## ⭐ 设计模式一览

| 模式 | 位置 | 核心类 | 作用 |
|-----|------|-------|------|
| 单例 | GameManager.h | GameManager | 全局唯一管理器 |
| 策略 | DifficultyStrategy.h | EasyStrategy 等 | 灵活设置难度 |
| 工厂 | LevelFactory.h | LevelFactory | 创建关卡对象 |
| 观察者 | GameEvent.h | GameEventManager | 事件通知系统 |
| 命令 | GameCommand.h | AttackCommand 等 | 游戏操作封装 |

---

## 🎮 游戏操作

```
每轮战斗选择：
1. 攻击敌人  → 对敌人造成伤害
2. 防守      → 下轮伤害减半
3. 治疗      → 恢复30血量
```

---

## 📊 关卡数据

**第1关: 遵义会议**
- 敌人: 2 个 (血量 30)
- 玩家: 100 血量
- 伤害: 15

**第2关: 四渡赤水**
- 敌人: 5 个 (血量 50)
- 玩家: 80 血量
- 伤害: 12

**第3关: 翻越雪山**
- 敌人: 8 个 (血量 80)
- 玩家: 60 血量
- 伤害: 10

---

## 🔍 代码位置速查

### 找单例模式？
👉 `include/GameManager.h` - 看 `GameManager::getInstance()`

### 找策略模式？
👉 `include/DifficultyStrategy.h` - 看三个 Strategy 类

### 找工厂模式？
👉 `include/LevelFactory.h` - 看 `createLevel()` 方法

### 找观察者模式？
👉 `include/GameEvent.h` - 看 GameEventManager 和 Observer

### 找命令模式？
👉 `include/GameCommand.h` - 看各个 Command 类

### 游戏主逻辑？
👉 `include/GameManager.h` - 看 `runGame()` 和 `runCurrentLevel()`

---

## 📖 文档导航

| 想要... | 读这个文件 |
|--------|-----------|
| 快速了解 | README.md |
| 全面设计文档 | docs/DESIGN_DOCUMENT.md |
| 设计模式详解 | docs/DESIGN_PATTERNS_GUIDE.md |
| 项目总结 | PROJECT_SUMMARY.md |
| 本快速参考 | QUICK_REFERENCE.md |

---

## ✨ 核心概念速记

### 单例模式 ↔️ 一个唯一的游戏管理器
```cpp
GameManager* mgr = GameManager::getInstance();
```

### 策略模式 ↔️ 三种难度有三个策略类
```cpp
std::unique_ptr<DifficultyStrategy> strategy = 
    std::make_unique<EasyStrategy>();
```

### 工厂模式 ↔️ 统一地创建关卡
```cpp
auto level = LevelFactory::createLevel(1);
```

### 观察者模式 ↔️ 事件触发，多个对象收到通知
```cpp
eventManager.registerObserver(&logger);
eventManager.notifyGameStart();  // logger 会被通知
```

### 命令模式 ↔️ 把玩家的操作变成对象
```cpp
AttackCommand cmd(player, enemy);
cmd.execute();  // 执行攻击
```

---

## 🛠️ 常见问题

### Q: 怎么编译？
A: 运行 `compile.bat` (Windows) 或 `g++ -std=c++17 -I./include src/main.cpp -o game`

### Q: 怎么添加新关卡？
A: 在 LevelFactory.h 中创建新的 Level 子类，在工厂中添加 case

### Q: 怎么改变难度参数？
A: 修改 DifficultyStrategy.h 中的具体策略类的返回值

### Q: 怎么添加新事件？
A: 在 GameEventObserver 中添加虚函数，GameEventManager 中添加通知方法

### Q: 怎么添加新命令？
A: 创建继承自 GameCommand 的新类，在游戏循环中使用

---

## 💾 项目结构

```
game/
├─ include/          ← 头文件（定义）
├─ src/              ← 源文件（实现）
├─ docs/             ← 文档
├─ compile.bat       ← 编译脚本
├─ README.md         ← 项目说明
├─ PROJECT_SUMMARY.md ← 项目总结
└─ QUICK_REFERENCE.md ← 本文件
```

---

**享受编程之旅！** 🎓✨

@echo off
REM 红军长征游戏编译脚本（已配置 UTF-8 输出）
REM 说明：为避免中文在控制台出现乱码，本脚本会尝试将控制台切换到 UTF-8 编码。

REM 切换控制台为 UTF-8（65001）并设置 PowerShell 输出为 UTF-8
chcp 65001 >nul
powershell -NoProfile -Command "[Console]::OutputEncoding = [System.Text.Encoding]::UTF8" >nul

echo.
echo ===== 红军长征游戏 编译脚本 =====
echo.

REM 检查是否安装了 g++
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo 错误: 未检测到 g++ 编译器
    echo 请安装 MinGW 或其他 C++ 编译器
    pause
    exit /b 1
)

echo [1/3] 检查编译器... 成功
echo [2/3] 开始编译...
echo.

REM 编译游戏
g++ -std=c++17 -I./include src/main.cpp -o game.exe

REM 检查编译是否成功
if %ERRORLEVEL% EQU 0 (
    echo.
    echo [3/3] 编译成功！
    echo.
    echo ===================================
    echo 游戏已编译完成！
    echo.
    echo 运行游戏: game.exe
    echo ===================================
    echo.
) else (
    echo.
    echo 编译失败，请检查错误信息
    pause
    exit /b 1
)

pause

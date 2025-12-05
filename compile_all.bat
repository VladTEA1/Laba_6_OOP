@echo off
echo ========================================
echo Компиляция редактора подземелья
echo ========================================
echo.

echo 1. Компиляция основной программы...
g++ -std=c++17 -Wall -Wextra -pedantic -I. ^
    main.cpp ^
    NPC.cpp ^
    BattleVisitor.cpp ^
    Observer.cpp ^
    NPCFactory.cpp ^
    BattleManager.cpp ^
    DungeonEditor.cpp ^
    -o dungeon_editor.exe

if %errorlevel% equ 0 (
    echo УСПЕХ!
) else (
    echo ОШИБКА!
    pause
    exit /b 1
)

echo.
echo 2. Компиляция тестов с Google Test...
g++ -std=c++17 -Wall -Wextra -pedantic -I. -IC:/msys64/mingw64/include ^
    tests.cpp ^
    NPC.cpp ^
    BattleVisitor.cpp ^
    Observer.cpp ^
    NPCFactory.cpp ^
    BattleManager.cpp ^
    DungeonEditor.cpp ^
    C:/msys64/mingw64/lib/libgtest.a ^
    C:/msys64/mingw64/lib/libgtest_main.a ^
    -lpthread ^
    -o tests.exe

if %errorlevel% equ 0 (
    echo УСПЕХ!
) else (
    echo ОШИБКА компиляции тестов!
)

echo.
echo ========================================
echo Сборка завершена!
echo.
echo Для запуска программы: dungeon_editor.exe
echo Для запуска тестов:    tests.exe
echo ========================================
pause
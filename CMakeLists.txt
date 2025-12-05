cmake_minimum_required(VERSION 3.10)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основное приложение
add_executable(dungeon_editor
    main.cpp
    NPC.cpp
    BattleVisitor.cpp
    Observer.cpp
    NPCFactory.cpp
    BattleManager.cpp
    DungeonEditor.cpp
)

# Включаем заголовочные файлы
target_include_directories(dungeon_editor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Настройки компиляции
target_compile_options(dungeon_editor PRIVATE -Wall -Wextra -pedantic)

# Тесты (только если файл tests.cpp существует)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests.cpp")
    add_executable(tests
        tests.cpp
        NPC.cpp
        BattleVisitor.cpp
        Observer.cpp
        NPCFactory.cpp
        BattleManager.cpp
        DungeonEditor.cpp
    )
    target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_options(tests PRIVATE -Wall -Wextra -pedantic)
endif()

message(STATUS "Проект DungeonEditor настроен")

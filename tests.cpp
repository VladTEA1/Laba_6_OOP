#include <gtest/gtest.h>
#include <memory>
#include <cmath>
#include "NPC.h"
#include "DungeonEditor.h"
#include "Observer.h"  // ДОБАВИТЬ ЭТУ СТРОКУ

// Тест создания NPC
TEST(NPCTest, Creation) {
    Druid druid("Гендальф", 100, 100);
    EXPECT_EQ(druid.getType(), "Druid");
    EXPECT_EQ(druid.getName(), "Гендальф");
    EXPECT_EQ(druid.getX(), 100);
    EXPECT_EQ(druid.getY(), 100);
    EXPECT_TRUE(druid.isAlive());
    EXPECT_EQ(druid.getHealth(), 100);
}

// Тест расстояния (ИСПРАВЛЕНО координаты)
TEST(NPCTest, Distance) {
    Druid d1("Д1", 1, 1);    // Координаты должны быть > 0
    Druid d2("Д2", 4, 5);    // √((4-1)² + (5-1)²) = √(9+16) = √25 = 5
    EXPECT_NEAR(d1.distanceTo(d2), 5.0, 0.0001);
}

// Тест урона
TEST(NPCTest, Damage) {
    Druid druid("Д", 100, 100);
    druid.takeDamage(30);
    EXPECT_EQ(druid.getHealth(), 70);
    EXPECT_TRUE(druid.isAlive());
    
    druid.takeDamage(100);
    EXPECT_EQ(druid.getHealth(), 0);
    EXPECT_FALSE(druid.isAlive());
}

// Тест исцеления
TEST(NPCTest, Heal) {
    Druid druid("Д", 100, 100);
    druid.takeDamage(50);
    druid.heal(30);
    EXPECT_EQ(druid.getHealth(), 80);
    
    druid.heal(50);  // Не должно превысить 100
    EXPECT_EQ(druid.getHealth(), 100);
}

// Тест DungeonEditor
TEST(DungeonEditorTest, AddNPC) {
    DungeonEditor editor;
    
    EXPECT_TRUE(editor.addNPC("Druid", "Д1", 100, 100));
    EXPECT_EQ(editor.getTotalCount(), 1);
    
    // Попытка добавить NPC с таким же именем должна завершиться неудачей
    EXPECT_FALSE(editor.addNPC("Robber", "Д1", 200, 200));
    EXPECT_EQ(editor.getTotalCount(), 1);
    
    // Удаление NPC
    EXPECT_TRUE(editor.removeNPC("Д1"));
    EXPECT_EQ(editor.getTotalCount(), 0);
}

// Тест фабрики
TEST(NPCFactoryTest, CreateNPC) {
    auto& factory = NPCFactory::getInstance();
    
    auto druid = factory.createNPC("Druid", "Друид1", 100, 100);
    EXPECT_NE(druid, nullptr);
    EXPECT_EQ(druid->getType(), "Druid");
    EXPECT_EQ(druid->getName(), "Друид1");
    
    auto robber = factory.createNPC("Robber", "Разбойник1", 200, 200);
    EXPECT_EQ(robber->getType(), "Robber");
    
    auto werewolf = factory.createNPC("Werewolf", "Оборотень1", 300, 300);
    EXPECT_EQ(werewolf->getType(), "Werewolf");
    
    // Неизвестный тип должен выбрасывать исключение
    EXPECT_THROW(factory.createNPC("Unknown", "Тест", 100, 100), std::invalid_argument);
}

// Тест цикличности убийств (вариант 5) - ИСПРАВЛЕНО координаты
TEST(BattleTest, CyclicKills) {
    // Проверяем типы NPC согласно варианту 5
    // Друид убивает Оборотней
    // Разбойник убивает Друидов  
    // Оборотень убивает Разбойников
    
    Druid druid("Друид", 100, 100);
    Werewolf werewolf("Оборотень", 110, 110);
    Robber robber("Разбойник", 120, 120);
    
    EXPECT_EQ(druid.getType(), "Druid");
    EXPECT_EQ(werewolf.getType(), "Werewolf");
    EXPECT_EQ(robber.getType(), "Robber");
    
    // Проверяем сообщения об убийствах
    EXPECT_TRUE(druid.getKillMessage("Werewolf").find("Друид") != std::string::npos);
    EXPECT_TRUE(robber.getKillMessage("Druid").find("Разбойник") != std::string::npos);
    EXPECT_TRUE(werewolf.getKillMessage("Robber").find("Оборотень") != std::string::npos);
}

// Тест системы наблюдения
TEST(ObserverTest, Singleton) {
    auto& observer1 = Observer::getInstance();
    auto& observer2 = Observer::getInstance();
    
    // Проверяем что это один и тот же объект (singleton)
    EXPECT_EQ(&observer1, &observer2);
    
    EXPECT_GE(observer1.getObserverCount(), 1);  // Должен быть хотя бы один наблюдатель
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
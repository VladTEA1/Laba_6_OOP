#include "DungeonEditor.h"
#include <iostream>
#include <limits>

void printMenu() {
    std::cout << "\n=== Dungeon Editor Balagur Fate 3 ===\n";
    std::cout << "1. Add NPC\n";
    std::cout << "2. Remove NPC\n";
    std::cout << "3. Heal NPC\n";
    std::cout << "4. Show all NPC\n";
    std::cout << "5. Show alive NPC\n";
    std::cout << "6. Statistics\n";
    std::cout << "7. Save to file\n";
    std::cout << "8. Load from file\n";
    std::cout << "9. Set attack range\n";
    std::cout << "10. Mass battle\n";
    std::cout << "11. Tournament\n";
    std::cout << "12. Duel\n";
    std::cout << "13. Create demo data\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose action: ";
}

void createDemoData(DungeonEditor& editor) {
    editor.addNPC("Druid", "Gandalf", 100, 100);
    editor.addNPC("Robber", "Aramis", 150, 150);
    editor.addNPC("Werewolf", "Werewolf1", 120, 120);
    editor.addNPC("Druid", "Radagast", 200, 200);
    editor.addNPC("Robber", "Porthos", 180, 180);
    editor.addNPC("Werewolf", "Lycan", 250, 250);
    editor.addNPC("Druid", "Merlin", 300, 300);
    editor.addNPC("Robber", "Athos", 350, 350);
    std::cout << "Demo data created!\n";
}

int main() {
    DungeonEditor editor;
    
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                std::string type, name;
                int x, y;
                
                std::cout << "Available types: Druid, Robber, Werewolf\n";
                std::cout << "Type: ";
                std::cin >> type;
                std::cout << "Name: ";
                std::cin >> name;
                std::cout << "X (1-500): ";
                std::cin >> x;
                std::cout << "Y (1-500): ";
                std::cin >> y;
                
                editor.addNPC(type, name, x, y);
                break;
            }
            
            case 2: {
                std::string name;
                std::cout << "NPC name to remove: ";
                std::cin >> name;
                editor.removeNPC(name);
                break;
            }
            
            case 3: {
                std::string name;
                int amount;
                std::cout << "NPC name to heal: ";
                std::cin >> name;
                std::cout << "HP amount: ";
                std::cin >> amount;
                editor.healNPC(name, amount);
                break;
            }
            
            case 4:
                editor.printAll();
                break;
                
            case 5:
                editor.printAlive();
                break;
                
            case 6:
                editor.printStatistics();
                break;
                
            case 7:
                editor.saveToFile();
                break;
                
            case 8:
                editor.loadFromFile();
                break;
                
            case 9: {
                double range;
                std::cout << "New attack range: ";
                std::cin >> range;
                editor.setBattleRange(range);
                break;
            }
                
            case 10:
                editor.startMassBattle();
                break;
                
            case 11:
                editor.startTournamentBattle();
                break;
                
            case 12: {
                std::string name1, name2;
                std::cout << "First fighter name: ";
                std::cin >> name1;
                std::cout << "Second fighter name: ";
                std::cin >> name2;
                editor.duel(name1, name2);
                break;
            }
                
            case 13:
                createDemoData(editor);
                break;
                
            case 0:
                std::cout << "Exiting program...\n";
                break;
                
            default:
                std::cout << "Invalid choice!\n";
        }
        
        if (choice != 0) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}   
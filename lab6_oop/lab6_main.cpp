#include "./include/lab6.hpp"

int main() {
    Editor editor;

    ScreenObserver screen;
    FileObserver file;

    editor.attachObserver(&screen);
    editor.attachObserver(&file);

    editor.addNPC("Разбойник", "R1", 10, 10);
    editor.addNPC("Эльф", "E1", 20, 10);
    editor.addNPC("Странствующий рыцарь", "K1", 15, 10);

    std::cout << "NPC:\n";
    editor.printAll();

    std::cout << "\nБой:\n";
    editor.battle(20);

    std::cout << "\nОставшиеся NPC:\n";
    editor.printAll();
}

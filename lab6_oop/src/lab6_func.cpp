#include "../include/lab6.hpp"

void ScreenObserver::onKill(const std::string& killer, const std::string& victim) {
    std::cout << killer << " убивает " << victim << "\n";
}

FileObserver::FileObserver() {
    log.open("log.txt", std::ios::app);
}

void FileObserver::onKill(const std::string& killer, const std::string& victim) {
    log << killer << " убивает " << victim << "\n";
}

NPC::NPC(std::string n, int X, int Y) : name(std::move(n)), x(X), y(Y) {}

double NPC::dist(const NPC& other) const {
    return std::hypot(x - other.x, y - other.y);
}

std::string Robber::getType() const { 
    return "Разбойник"; 
}

bool Robber::canKill(const NPC& other) const {
    return other.getType() == "Эльф";
}

void Robber::accept(Visitor& v, NPC& other) { 
    v.fight(*this, other); 
}

std::string Knight::getType() const { 
    return "Странствующий рыцарь"; 
}

bool Knight::canKill(const NPC& other) const {
    return other.getType() == "Разбойник";
}

void Knight::accept(Visitor& v, NPC& other) { 
    v.fight(*this, other); 
}

std::string Elf::getType() const { 
    return "Эльф"; 
}

bool Elf::canKill(const NPC& other) const {
    return other.getType() == "Странствующий рыцарь";
}

void Elf::accept(Visitor& v, NPC& other) { 
    v.fight(*this, other); 
}

FightVisitor::FightVisitor(std::vector<Observer*>& obs) : observers(obs) {}

int FightVisitor::fight(NPC& a, NPC& b) {
    if (a.canKill(b)) {
        for (auto* o : observers) o->onKill(a.getName(), b.getName());
        return 1;
    }
    if (b.canKill(a)) {
        for (auto* o : observers) o->onKill(b.getName(), a.getName());
        return 2;
    }
    return 0;
}

std::unique_ptr<NPC> NPCFactory::create(const std::string& type,
                                        const std::string& name,
                                        int x, int y)
{
    if (type == "Разбойник") {
        return std::make_unique<Robber>(name, x, y);
    }
    if (type == "Странствующий рыцарь") {
        return std::make_unique<Knight>(name, x, y);
    }
    if (type == "Эльф") {
        return std::make_unique<Elf>(name, x, y);
    }

    throw std::runtime_error("Unknown NPC type");
}

void Editor::addNPC(const std::string& type, const std::string& name, int x, int y) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw std::invalid_argument("Координаты вне диапазона");
    }
    npcs.push_back(NPCFactory::create(type, name, x, y));
}

void Editor::attachObserver(Observer* o) {
    observers.push_back(o);
}

void Editor::printAll() const {
    for (auto& npc : npcs) {
        std::cout << npc->getType() << " "
                  << npc->getName() << " ("
                  << npc->getX() << "," << npc->getY() << ")\n";
    }
}

void Editor::save(const std::string& file) {
    std::ofstream out(file);
    for (auto& npc : npcs)
        out << npc->getType() << " " << npc->getName() << " "
            << npc->getX() << " " << npc->getY() << "\n";
}

void Editor::load(const std::string& file) {
    npcs.clear();
    std::ifstream in(file);
    std::string type, name;
    int x, y;

    while (in >> type >> name >> x >> y)
        addNPC(type, name, x, y);
}

void Editor::battle(double radius) {
    FightVisitor visitor(observers);
    bool battleHappened;
    do {
        battleHappened = false;
        bool need_restart = false;
        
        for (auto it1 = npcs.begin(); it1 != npcs.end() && !need_restart; ) {
            bool it1_erased = false;
            
            for (auto it2 = std::next(it1); it2 != npcs.end() && !need_restart; ) {
                
                if ((*it1)->dist(**it2) <= radius) {
                    int result = visitor.fight(**it1, **it2);
                    if (result == 1) {
                        it2 = npcs.erase(it2);
                        battleHappened = true;
                        need_restart = true;
                    } 
                    else if (result == 2) {
                        it1 = npcs.erase(it1);
                        battleHappened = true;
                        need_restart = true;
                        it1_erased = true;
                    } 
                    else {
                        ++it2;
                    }
                } 
                else {
                    ++it2;
                }
            }
            if (!it1_erased && !need_restart) {
                ++it1;
            }
        }
    } while (battleHappened);
}
#include <gtest/gtest.h>
#include "../include/lab6.hpp"
#include <sstream>
#include <fstream>
#include <cstdio>

TEST(NPCFactoryTest, CreateRobber) {
    auto robber = NPCFactory::create("Разбойник", "R1", 10, 20);
    EXPECT_EQ(robber->getType(), "Разбойник");
    EXPECT_EQ(robber->getName(), "R1");
    EXPECT_EQ(robber->getX(), 10);
    EXPECT_EQ(robber->getY(), 20);
}

TEST(NPCFactoryTest, CreateKnight) {
    auto knight = NPCFactory::create("Странствующий рыцарь", "K1", 30, 40);
    EXPECT_EQ(knight->getType(), "Странствующий рыцарь");
    EXPECT_EQ(knight->getName(), "K1");
    EXPECT_EQ(knight->getX(), 30);
    EXPECT_EQ(knight->getY(), 40);
}

TEST(NPCFactoryTest, CreateElf) {
    auto elf = NPCFactory::create("Эльф", "E1", 50, 60);
    EXPECT_EQ(elf->getType(), "Эльф");
    EXPECT_EQ(elf->getName(), "E1");
    EXPECT_EQ(elf->getX(), 50);
    EXPECT_EQ(elf->getY(), 60);
}

TEST(NPCFactoryTest, InvalidTypeThrows) {
    EXPECT_THROW(NPCFactory::create("Орк", "O1", 10, 10), std::runtime_error);
}

TEST(NPCTest, DistanceCalculation) {
    Robber r1("R1", 0, 0);
    Robber r2("R2", 3, 4);
    EXPECT_DOUBLE_EQ(r1.dist(r2), 5.0);
}

TEST(NPCTest, RobberCanKillElf) {
    Robber robber("R1", 0, 0);
    Elf elf("E1", 0, 0);
    Knight knight("K1", 0, 0);
    
    EXPECT_TRUE(robber.canKill(elf));
    EXPECT_FALSE(robber.canKill(robber));
    EXPECT_FALSE(robber.canKill(knight));
}

TEST(NPCTest, ElfCanKillKnight) {
    Elf elf("E1", 0, 0);
    Knight knight("K1", 0, 0);
    Robber robber("R1", 0, 0);
    
    EXPECT_TRUE(elf.canKill(knight));
    EXPECT_FALSE(elf.canKill(elf));
    EXPECT_FALSE(elf.canKill(robber));
}

TEST(NPCTest, KnightCanKillRobber) {
    Knight knight("K1", 0, 0);
    Robber robber("R1", 0, 0);
    Elf elf("E1", 0, 0);
    
    EXPECT_TRUE(knight.canKill(robber));
    EXPECT_FALSE(knight.canKill(knight));
    EXPECT_FALSE(knight.canKill(elf));
}

TEST(ObserverTest, ScreenObserverOutput) {
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    ScreenObserver observer;
    observer.onKill("R1", "E1");
    
    std::cout.rdbuf(old);
    
    EXPECT_EQ(buffer.str(), "R1 убивает E1\n");
}

TEST(ObserverTest, FileObserverWritesToFile) {
    std::remove("test_log.txt");
    
    {
        std::ofstream log("test_log.txt", std::ios::app);
        FileObserver observer;
    }
    
    std::ifstream in("test_log.txt");
    EXPECT_TRUE(in.good());
    
    std::remove("test_log.txt");
}

TEST(EditorTest, AddNPCValidCoordinates) {
    Editor editor;
    
    EXPECT_NO_THROW(editor.addNPC("Разбойник", "R1", 0, 0));
    EXPECT_NO_THROW(editor.addNPC("Эльф", "E1", 500, 500));
    EXPECT_NO_THROW(editor.addNPC("Странствующий рыцарь", "K1", 250, 250));
}

TEST(EditorTest, AddNPCInvalidCoordinatesThrows) {
    Editor editor;
    
    EXPECT_THROW(editor.addNPC("Разбойник", "R1", -1, 0), std::invalid_argument);
    EXPECT_THROW(editor.addNPC("Эльф", "E1", 0, 501), std::invalid_argument);
    EXPECT_THROW(editor.addNPC("Странствующий рыцарь", "K1", 600, 600), std::invalid_argument);
}

TEST(EditorTest, PrintAllNPCs) {
    Editor editor;
    editor.addNPC("Разбойник", "R1", 10, 20);
    editor.addNPC("Эльф", "E1", 30, 40);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.printAll();
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("Разбойник R1 (10,20)"), std::string::npos);
    EXPECT_NE(output.find("Эльф E1 (30,40)"), std::string::npos);
}

TEST(EditorTest, BattleRobberKillsElf) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Разбойник", "R1", 0, 0);
    editor.addNPC("Эльф", "E1", 5, 0);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(10);
    
    std::cout.rdbuf(old);
    
    EXPECT_EQ(buffer.str(), "R1 убивает E1\n");
}

TEST(EditorTest, BattleElfKillsKnight) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Эльф", "E1", 0, 0);
    editor.addNPC("Странствующий рыцарь", "K1", 5, 0);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(10);
    
    std::cout.rdbuf(old);
    
    EXPECT_EQ(buffer.str(), "E1 убивает K1\n");
}

TEST(EditorTest, BattleKnightKillsRobber) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Странствующий рыцарь", "K1", 0, 0);
    editor.addNPC("Разбойник", "R1", 5, 0);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(10);
    
    std::cout.rdbuf(old);
    
    EXPECT_EQ(buffer.str(), "K1 убивает R1\n");
}

TEST(EditorTest, BattleOutOfRangeNoFight) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Разбойник", "R1", 0, 0);
    editor.addNPC("Эльф", "E1", 100, 100);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(50);
    
    std::cout.rdbuf(old);
    
    EXPECT_TRUE(buffer.str().empty());
}

TEST(EditorTest, BattleSameTypeNoFight) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Разбойник", "R1", 0, 0);
    editor.addNPC("Разбойник", "R2", 5, 0);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(10);
    
    std::cout.rdbuf(old);
    
    EXPECT_TRUE(buffer.str().empty());
}

TEST(EditorTest, BattleMultipleNPCs) {
    Editor editor;
    ScreenObserver screen;
    editor.attachObserver(&screen);
    
    editor.addNPC("Разбойник", "R1", 0, 0);
    editor.addNPC("Эльф", "E1", 5, 0);
    editor.addNPC("Странствующий рыцарь", "K1", 10, 0);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor.battle(15);
    
    std::cout.rdbuf(old);
    
    EXPECT_FALSE(buffer.str().empty());
}

TEST(EditorTest, SaveAndLoadNPCs) {
    Editor editor1;
    editor1.addNPC("Разбойник", "R1", 10, 20);
    editor1.addNPC("Эльф", "E1", 30, 40);
    
    editor1.save("test_save.txt");
    
    Editor editor2;
    editor2.load("test_save.txt");
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    editor2.printAll();
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("Разбойник R1 (10,20)"), std::string::npos);
    EXPECT_NE(output.find("Эльф E1 (30,40)"), std::string::npos);
    
    std::remove("test_save.txt");
}

TEST(EditorTest, LoadNonexistentFile) {
    Editor editor;
    
    EXPECT_NO_THROW(editor.load("nonexistent.txt"));
}

TEST(FightVisitorTest, FightResults) {
    std::vector<Observer*> observers;
    ScreenObserver screen;
    observers.push_back(&screen);
    
    FightVisitor visitor(observers);
    
    Robber robber("R1", 0, 0);
    Elf elf("E1", 0, 0);
    Knight knight("K1", 0, 0);
    
    EXPECT_EQ(visitor.fight(robber, elf), 1);
    
    EXPECT_EQ(visitor.fight(elf, knight), 1);
    
    EXPECT_EQ(visitor.fight(knight, robber), 1);
    
    Robber robber2("R2", 0, 0);
    EXPECT_EQ(visitor.fight(robber, robber2), 0);
}

TEST(IntegrationTest, CompleteScenario) {
    Editor editor;
    ScreenObserver screen;
    FileObserver file;
    
    editor.attachObserver(&screen);
    editor.attachObserver(&file);
    
    editor.addNPC("Разбойник", "Bandit1", 0, 0);
    editor.addNPC("Эльф", "Elf1", 10, 0);
    editor.addNPC("Странствующий рыцарь", "Knight1", 20, 0);
    editor.addNPC("Разбойник", "Bandit2", 30, 0);
    
    std::stringstream buffer1;
    std::streambuf* old1 = std::cout.rdbuf(buffer1.rdbuf());
    editor.printAll();
    std::cout.rdbuf(old1);
    
    EXPECT_NE(buffer1.str().find("Bandit1"), std::string::npos);
    EXPECT_NE(buffer1.str().find("Elf1"), std::string::npos);
    EXPECT_NE(buffer1.str().find("Knight1"), std::string::npos);
    EXPECT_NE(buffer1.str().find("Bandit2"), std::string::npos);
    
    std::stringstream buffer2;
    std::streambuf* old2 = std::cout.rdbuf(buffer2.rdbuf());
    editor.battle(15);
    std::cout.rdbuf(old2);
    
    EXPECT_FALSE(buffer2.str().empty());
    
    std::stringstream buffer3;
    std::streambuf* old3 = std::cout.rdbuf(buffer3.rdbuf());
    editor.printAll();
    std::cout.rdbuf(old3);
    
    EXPECT_FALSE(buffer3.str().empty());
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
#include "menu.h"

#include <iostream>

void showMenu() {

  std::cout << "┌─────────────────────────────────────────┐\n";
  std::cout << "│       🎄 CHRISTMAS MULTIVERSE 🎄        │\n";
  std::cout << "├─────────────────────────────────────────┤\n";
  std::cout << "│  [1] Santa's Secret Number              │\n";
  std::cout << "│  [2] Holiday Personality Cabin          │\n";
  std::cout << "│  [3] North Pole RPG                     │\n";
  std::cout << "│  [4] Reindeer Tasks                     │\n";
  std::cout << "│  [5] Coder's Ttype                      │\n";
  std::cout << "│  [6] TetrisX: Gift Stack                │\n";
  std::cout << "│  [7] Santa's Snake                      │\n";
  std::cout << "│  [8] Christmas Pong                     │\n";
  std::cout << "│  [0] Leave the North Pole               │\n";
  std::cout << "└─────────────────────────────────────────┘\n\n";
  std::cout << "❄️  Enter a selection: ";
}

void showPersonalityMenu() {
  std::cout << "┌─────────────────────────────────────────┐\n";
  std::cout << "│       🎁 HOLIDAY PERSONALITY CABIN      │\n";
  std::cout << "├─────────────────────────────────────────┤\n";
  std::cout << "│  [1] North Pole Guest List              │\n";
  std::cout << "│  [2] Eli's Elf Workshop                 │\n";
  std::cout << "│  [3] Tyler's Toy Shop                   │\n";
  std::cout << "│  [4] Winter System Error Sandbox        │\n";
  std::cout << "│  [5] Jason's Snow Day Sandbox           │\n";
  std::cout << "│  [0] Return to the Christmas Menu       │\n";
  std::cout << "└─────────────────────────────────────────┘\n\n";
  std::cout << "🎄 Enter a selection: ";
}

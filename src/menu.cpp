#include "menu.h"

#include <iostream>

void showMenu() {

  std::cout << "┌─────────────────────────────────────────┐\n";
  std::cout << "│          SELECT A PROGRAM MODULE        │\n";
  std::cout << "├─────────────────────────────────────────┤\n";
  std::cout << "│  [1] Guessing Game                      │\n";
  std::cout << "│  [2] Personality Modules                │\n";
  std::cout << "│  [3] Text-Based RPG Engine              │\n";
  std::cout << "│  [4] Reptor Tasks                       │\n";
  std::cout << "│  [5] Coder's Ttype                      │\n";
  std::cout << "│  [6] TetrisX                            │\n";
  std::cout << "│  [7] Snake                              │\n";
  std::cout << "│  [8] Pong                               │\n";
  std::cout << "│  [0] Exit Program                       │\n";
  std::cout << "└─────────────────────────────────────────┘\n\n";
  std::cout << "Enter selection index: ";
}

void showPersonalityMenu() {
  std::cout << "┌─────────────────────────────────────────┐\n";
  std::cout << "│          PERSONALITY MODULES            │\n";
  std::cout << "├─────────────────────────────────────────┤\n";
  std::cout << "│  [1] User Verification                  │\n";
  std::cout << "│  [2] Eli's Crazy Program                │\n";
  std::cout << "│  [3] Tyler's Module                     │\n";
  std::cout << "│  [4] Runtime System Error Sandbox       │\n";
  std::cout << "│  [5] Jason's Sandbox                    │\n";
  std::cout << "│  [0] Return to Main Menu                │\n";
  std::cout << "└─────────────────────────────────────────┘\n\n";
  std::cout << "Enter selection index: ";
}

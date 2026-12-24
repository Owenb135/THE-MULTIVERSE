#include "guessing_game.h"
#include "core.h"

#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <thread>

void Guessing_game(sf::Music& bgMusic) {
  bgMusic.setLoop(true);
  playTrack(bgMusic, "chiptune.ogg");

  std::random_device rd;
  std::mt19937 gen(rd());

  while (true) {
    clear_screen();
    std::cout << "┌─────────────────────────────────────────┐\n";
    std::cout << "│       🎅 SANTA'S SECRET NUMBER 🎅       │\n";
    std::cout << "├─────────────────────────────────────────┤\n";
    std::cout << "│  Pick a snowy challenge:                │\n";
    std::cout << "│  [1] Easy   (1 - 50)                    │\n";
    std::cout << "│  [2] Medium (1 - 100)                   │\n";
    std::cout << "│  [3] Hard   (1 - 500)                   │\n";
    std::cout << "│  [4] 4-Digit Gift Lock (1000 - 9999)    │\n";
    std::cout << "│  [0] Return to Christmas Menu           │\n";
    std::cout << "└─────────────────────────────────────────┘\n\n";
    std::cout << "❄️  Choose a challenge: ";

    int choice;
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "That number isn't on the nice list. Try again.\n";
      std::this_thread::sleep_for(std::chrono::seconds(1));
      continue;
    }

    if (choice == 0) {
      break;
    }

    int minVal = 1;
    int maxVal = 100;

    if (choice == 1) {
      minVal = 1;
      maxVal = 50;
    } else if (choice == 2) {
      minVal = 1;
      maxVal = 100;
    } else if (choice == 3) {
      minVal = 1;
      maxVal = 500;
    } else if (choice == 4) {
      minVal = 1000;
      maxVal = 9999;
    } else {
      std::cout << "Choose a snowy challenge from 0 to 4.\n";
      std::this_thread::sleep_for(std::chrono::seconds(1));
      continue;
    }

    std::uniform_int_distribution<int> dist(minVal, maxVal);
    int secret = dist(gen);
    int attempts = 0;
    int guess = 0;

    clear_screen();
    std::cout << "┌─────────────────────────────────────────┐\n";
    std::cout << "│       🎁 SANTA'S SECRET NUMBER 🎁       │\n";
    std::cout << "└─────────────────────────────────────────┘\n\n";
    if (choice == 4) {
      std::cout << "Santa has set a secret 4-digit gift-lock code!\n";
    } else {
      std::cout << "An elf picked a secret number between " << minVal << " and " << maxVal << ".\n";
    }
    std::cout << "Guess the secret before the reindeer leave the rooftop!\n";
    std::cout << "(Enter 0 at any time to unwrap the answer)\n\n";

    while (true) {
      std::cout << "Enter your guess: ";
      if (!(std::cin >> guess)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "That isn't a number an elf can use. Try again.\n\n";
        continue;
      }

      if (guess == 0) {
        std::cout << "\nYou unwrapped the answer: " << secret << "\n\n";
        break;
      }

      if (guess < minVal || guess > maxVal) {
        std::cout << "That guess is outside the snowbank! Enter " << minVal << " to " << maxVal << ".\n\n";
        continue;
      }

      attempts++;

      if (guess < secret) {
        std::cout << "Too low! The elves' number is higher. Try again.\n\n";
      } else if (guess > secret) {
        std::cout << "Too high! The elves' number is lower. Try again.\n\n";
      } else {
        std::cout << "\n🎄 Ho ho ho! You found it!\n";
        std::cout << "You guessed the secret number (" << secret << ") in " << attempts;
        if (attempts == 1) {
          std::cout << " attempt! An amazing first-try Christmas miracle!\n\n";
        } else {
          std::cout << " attempts!\n\n";
        }
        break;
      }
    }

    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Want another turn at Santa's gift lock? (y/n): ";
    std::string question;
    std::cin >> question;
    std::string q = lowercase(question);
    if (q == "yes" || q == "y" || q == "sure" || q == "yeah" || q == "okay" || q == "ok" || q == "s") {
      continue;
    } else {
      std::cout << "Thanks for helping Santa! Returning to the Christmas menu...\n";
      std::this_thread::sleep_for(std::chrono::seconds(1));
      break;
    }
  }
}


#include "game_modules.h"
#include "audio.h"
#include "external_modules.h"
#include "PongGame.h"
#include "SnakeGame.h"
#include "TetrisX.h"

#include <chrono>
#include <iostream>
#include <thread>

void rpg_game();

void snake_game() {
    SnakeGame newGame;
}

void tetris_game() {
    TetrisX newGame;
}

void pong_game() {
    PongGame newGame;
}

void r11(sf::Music& bgMusic) {
    bgMusic.setLoop(true);
    playTrack(bgMusic, "chiptune.ogg");
    r10();
}

void gamer(sf::Music& bgMusic) {
    bgMusic.setLoop(true);
    playTrack(bgMusic, "chiptune.ogg");
    std::this_thread::sleep_for(std::chrono::seconds(3));
    rpg_game();
}

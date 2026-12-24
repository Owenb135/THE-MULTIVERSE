#include "multiverse_main.h"

namespace {
void run_personality_menu() {
    while (true) {
        showPersonalityMenu();

        int module;
        if (!(std::cin >> module)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            clear_screen();
            std::cout << "❄️  That selection slipped on the ice. Try again.\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            clear_screen();
            continue;
        }

        if (module == 0) {
            clear_screen();
            return;
        }
        if (module < 1 || module > 5) {
            clear_screen();
            std::cout << "🎄 Choose one of the holiday cabin options.\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            clear_screen();
            continue;
        }

        clear_screen();
        // Ignore error for switch, no default needed
        switch (module) {
        case 1: Users(); break;
        case 2: eli(); break;
        case 3: tyler(); break;
        case 4: why(); break;
        case 5: jason(); break;
        }
        clear_screen();
    }
}
}

int main() {
    using namespace std::chrono_literals;

    handle_automatic_updates();

    sf::Music bgMusic;
    bgMusic.setLoop(true);
    playTrack(bgMusic, "chiptune.ogg");

    std::cout
        << R"(
                 ⭐
                /\
               /🎄\
              /🎁🎄\
             /🎄🎄🎄\
                ||
       ❄️  MERRY CHRISTMAS  ❄️
          THE MULTIVERSE
)" << '\n';

    std::cout << "🎅 HOLIDAY EDITION  |  VERSION: " << get_version() << '\n';
    std::this_thread::sleep_for(5s);
    clear_screen();
    std::cout << "Welcome to a winter wonderland full of games!\n";
    std::cout << "Made by OWENB135/OWEN0963, with a little help from Santa.\n";
    std::cout << "This is a text-based adventure, so type your choices to play.\n\n";
    std::this_thread::sleep_for(4000ms);
    clear_screen();

    while (true) {
        int game;
        showMenu();

        if (!(std::cin >> game)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            clear_screen();
            std::cout << "❄️  That selection slipped on the ice. Try again.\n";
            std::this_thread::sleep_for(2s);
            clear_screen();
            continue;
        }

        if (game == 1) {
            clear_screen();
            std::cout << "🎁 Delivering Santa's secret-number challenge...\n";
            Guessing_game(bgMusic);
            clear_screen();
        } else if (game == 2) {
            clear_screen();
            run_personality_menu();
        } else if (game == 3) {
            clear_screen();
            gamer(bgMusic);
            clear_screen();
        } else if (game == 4) {
            clear_screen();
            r11(bgMusic);
            clear_screen();
        } else if (game == 5) {
            clear_screen();
            CODERS_TTYPE();
            clear_screen();
        } else if (game == 6) {
            clear_screen();
            tetris_game();
            clear_screen();
        } else if (game == 7) {
            clear_screen();
            snake_game();
            clear_screen();
        } else if (game == 8) {
            clear_screen();
            pong_game();
            clear_screen();
        } else if (game == 0) {
            std::cout << "🎄 Thanks for visiting the Multiverse. Merry Christmas!\n";
            std::this_thread::sleep_for(1s);
            break;
        } else {
            clear_screen();
            std::cout << "☃️  Not on Santa's list. Please choose a menu number.\n";
            std::this_thread::sleep_for(2s);
            clear_screen();
        }
    }

    return 0;
}

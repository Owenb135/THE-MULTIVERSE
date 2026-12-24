#include "personality_modules.h"
#include "core.h"

#include <chrono>
#include <cctype>
#include <iostream>
#include <string>
#include <thread>

void Users() {

  std::string user;
  std::cout << "🎄 North Pole guest check-in! Enter your username:\n";
  std::cin >> user;
  if (lowercase(user) == "Owen2024dj" || user == "Owen2024dj" || user == "Owen0963" || user == "owen0963" ) {
    std::cout << "Welcome to Santa's workshop, Owen! Want to play a holiday game?\n";
    std::string y_n;
    // This is for if they want to game.
    std::cin >> y_n;
    //if (y_n == "y" || y_n == "yes" || y_n == "Yes") {
    if(lowercase(y_n) == "y") { // "yeah, actually no" also yes btw
      std::cout << "Then take a sleigh ride to www.roblox.com or Minecraft.net\n";
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
    }

    else {
      std::cout << "Oh deer, the reindeer were hoping you'd say yes!\n";
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
    }
  }
  if (lowercase(user) == "eli") {
    std::cout << "Welcome, Eli! Want to visit the elf math workshop?\n";
    char yorn;
    std::cout << "Choose y or n (the elves are waiting):\n";
    std::cin >> yorn;
    if (tolower(yorn) == 'y') {
      std::cout << "Then copy this elf-approved link into your browser:\n";
      std::cout << "https://www.mathplayground.com/\n";
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
    } else {
      std::cout << "The elves will save you a place by the cocoa pot!\n";
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
    }
  }
  if (user == "braden" || user == "Bradll") { // Case Sensitive?
    std::cout << "Welcome to the winter wonderland...\n";
    std::cout << "Would you like a frosty fact?\n";
    std::cout << "Select y or n, and keep your mittens handy\n";
    std::string q1;
    std::cin >> q1;
    if (tolower(q1[0]) == 'y') {
      std::cout << "Did you know the moon looks like a giant sugar cookie?\n";
      std::cout << "y or n?\n";
      std::string q2;
      std::cin >> q2;
      if (tolower(q2[0]) == 'y') {
        std::cout << "I knew you knew, you clever little elf!\n";
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
      }
      if (tolower(q2[0]) == 'n') {
        std::cout << "A surprise worthy of Santa's nice list!\n";
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
      }
    }
  }
}
void eli() {
  std::string eli;
  std::cout << "HI elIi WE;llcome to the elf workshop ggamem!1/\n";
  std::cout << "Warning: do not type ELI or the snow globe gets weird!!!!\n";
  std::cin >> eli;
  if (eli == "ELI" || eli == "eli" || eli == "Eli") {
    std::cout << "Sttoop TtHhhis Nnow wwwwnooowwww.1.1.1.1.1.1.1.1!\n";
    std::cout << "WWWWARNNINNNG: ELF WORKSHOP GLITCH\n";
    std::cout << "Ending the mischievous snowstorm issuennnnn!\n";
    std::cout << "Tell the head elf yes or no (y or n)\n";
    std::string response;
    std::cin >> response;
    if (response == "y" || response == "Y") {
      std::cout << "Workshop glitch wrapped up and sent to Santa\n";
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
    } else {
      std::cout << "Syetem error in the toy workshop....\n";
      std::cout << "WARNING: THE SNOW GLOBE IS SPINNING TOO FAST. ELF CREW, HOLD ON!\n";
      std::cout << "DO NOT PANIC, DO NOT PANIC!\n";
      std::this_thread::sleep_for(std::chrono::seconds(5));
      std::cout << "ENTER THE NORTH POLE SHUTDOWN CODE:\n";
      int code;
      std::cin >> code;
      if (code == 8501) {
        std::cout << "HAHAHHHBJB YOU FAILED THE ELF TEST, MERRY CHRISTMAS "
                     "HAHAHAHHAHAHHAHAH@!!!\n";
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
      }
    }
  }
}
void tyler() {
    std::string tyler;
    std::cout << "Hi Tyler, welcome to the toy shop. Don't type NUKE\n";
    std::cin >> tyler;

    if (tyler == "NUKE" || tyler == "nuke" || tyler == "Nuke") {
        std::cout << "MAHHHHAHAHHA I WILLLL hhhAUNtt yoiu from the snow globe HHAHHAHAHHAHAHAHHA\n";
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(4000ms);
    } else {
        std::cout << "Good helper! Santa puts you on the nice list.\n";
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(4000ms);
    }
}
void why() {
  std::cout << "Why why why does no one visit the winter system-error snowbank\n";
  using namespace std::chrono_literals;
  std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
}
void jason() {
  std::cout << "Weeelcome Jaaason tooo theeee North Pole pproggram...\n";
  std::this_thread::sleep_for(std::chrono::seconds(5));
  std::cout << " Would you like to continue this snowy adventure?\n";
  std::string inpu53;
  std::cin >> inpu53;
  if (inpu53 == "Yes" || inpu53 == "yes" || inpu53 == "y" || inpu53 == "Y" ||
      inpu53 == "Sure" || inpu53 == "sure") {
    std::cout << "Ok then, let's follow the reindeer trail\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Do you like the icy blue of a winter night? Yes or no\n";
    std::string inpu54;
    std::cin >> inpu54;
    if (inpu54 == "Yes" || inpu54 == "yes" || inpu54 == "y" || inpu54 == "Y" ||
        inpu54 == "Sure" || inpu54 == "sure") {
      std::cout << "I guess you're not like 5 other snowfolk\n";
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Merry Christmas, and goodbye!\n";
    using namespace std::chrono_literals;
    std::this_thread::sleep_for(4000ms); // Sleep for 100 milliseconds
  }
}


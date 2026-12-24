#include "TetrisX.h"


// ============================================================================================================================================================
// 													I n s t a n t i a t i o n   &   I n i t i a l i z a t i o n
// ============================================================================================================================================================

/**
 * @brief Custom Constructor: Initializes the 7-bag-system and OS specific terminal configurations (via AsyncKey), reserves space for the `std::stringstream`
 * and for `complVec` with expected sizes, initiates a new game and starts the main loop.
 */
TetrisX::TetrisX() : bag({ 1, 2, 3, 4, 5, 6, 7 })
{
	AsyncKey::initTerminal();														// OS specific terminal setup
	std::cout << Configs::CLEAR_DISPL << Configs::HIDE_CURSOR;
	std::cout << "🎄 HOLIDAY TETRISX: STACK THE GIFTS 🎄\n"
		<< "TetrisX by iibram (MIT), upgraded by Owenb135.\n";
	// clear all characters from the console and hide the cursor
	std::this_thread::sleep_for(std::chrono::seconds(2));
	std::cout
		<< "Christmas TetrisX Controls\n\n"
		<< "Key          Action\n"
		<< "ARROW UP    Rotate Clockwise\n"
		<< "ARROW LEFT  Move Left (Decoupled input)\n"
		<< "ARROW RIGHT Move Right (Decoupled input)\n"
		<< "ARROW DOWN  Soft Drop (Rapid-fire enabled, auto-decouples upon impact)\n"
		<< "ENTER       Restart Game (Only active on GAME OVER screen)\n"
		<< "K         Instant Quit (Available at any time)\n\n"
		<< "The toy workshop opens in 5 seconds..." << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(5));
	std::cout << Configs::CLEAR_DISPL << Configs::CURSOR_POS0;

	// reserve sufficient memory for the std::stringstream
	// (Emojis require 4 bytes in UTF-8 + any line breaks)
	uint16_t assumedSize = (Configs::ROWS + 5) * 5;									// ((Configs::ROWS + 5) << 2) + (Configs::ROWS + 5) ==> (Configs::ROWS + 5) * 5
	ss.rdbuf()->str().reserve(assumedSize);

	complVec.reserve((Configs::COLS << 2));

	initNewGame();
	startLoop();
}

/**
 * @brief Custom destructor: Shows the cursor on the console again and restores the OS specific terminal configurations.
 */
TetrisX::~TetrisX()
{
	std::cout << Configs::SHOW_CURSOR;												// show the cursor again (user has quit the game)
	AsyncKey::restoreTerminal();													// OS specific terminal restoration
}

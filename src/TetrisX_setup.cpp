#include "TetrisX.h"

/**
 * @brief Sets/Resets all data for a new game session
 */
void TetrisX::initNewGame()
{
	setBoard();
	shuffleBag();

	nextID = bag[nIDX];																// implicitly results in: currID = bag[0] at the start of the game
	actionPerformed = true;															// implies an initial call to drawBoard()
	hitGround = false;																// currBlock hasn't hit the ground yet
	isBlocked = false;																// currBlock isn't blocked yet
	gameOver = false;																// reset game over flag
	newBlock = true;																// immediately spwaning the first block
	CURR_DOWN = false;
	PREV_L = false;
	PREV_R = false;
	PREV_ROT = false;
	PREV_DOWN = false;

	// HUD reset
	score = 0;
	lines = 0;
	level = 0;
}

/**
 * @brief Initializes the entire game board, including the borders.
 */
void TetrisX::setBoard()
{
	for (uint16_t i = 0; i < Configs::SIZE; i++)												// initialize the entire board
	{
		board[i].idx = i;
		board[i].id = 0;
		board[i].solid = false;
	}

	for (uint16_t i = 0, j = 13; i < Configs::LAST; i += Configs::COLS, j += Configs::COLS)		// process the vertical borders
	{
		board[i].id = 10; board[i].solid = true;
		board[j].id = 10; board[j].solid = true;
	}

	for (uint16_t i = Configs::LAST; i < Configs::SIZE; i++)									// process the bottom row
	{
		switch (i)
		{
			case Configs::LAST:
				board[i] = { i, 11, true }; break;
			case Configs::SIZE - 1:
				board[i] = { i, 13, true }; break;
			default:
				board[i] = { i, 12, true }; break;
		}
	}
}

/**
 * @brief Shuffles the cells of the bag with the "Mersenne Twister" and resets `nIDX` to the first cell
 */
void TetrisX::shuffleBag()
{
	static std::random_device rd;
	static std::mt19937 gen(rd());

	std::shuffle(bag.begin(), bag.end(), gen);

	nIDX = 0;
}

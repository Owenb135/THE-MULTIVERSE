#include "TetrisX.h"

/**
 * @brief Spawns the next block from the bag, points to the following block and sets `isBlocked` if the spawn area is already occupied.
 */
void TetrisX::spawnNextBlock()
{
	currID = nextID;

	if (nIDX == 6)
		shuffleBag();
	else
		++nIDX;

	nextID = bag[nIDX];

	currBlock = Configs::BLOCKS[currID - 1];

	isBlocked = false;
	for (B_Cell& b : currBlock)
	{
		isBlocked |= board[b.idx].solid;
		board[b.idx] = { b.idx, currID };
	}

	autoDown = 0;
	actionPerformed = true;
	newBlock = false;
}

/**
 * @brief Handles the falling `currBlock`: DOWN key decoupling and dropping by one row (continuous DOWN or autoDown reached).
 */
void TetrisX::handleFalling()
{
	if (hitGround || (PREV_DOWN && !CURR_DOWN))
	{
		PREV_DOWN = CURR_DOWN;
		if (hitGround)
		{
			hitGround = false;
			autoDown = 0;
		}
	}

	if (CURR_DOWN && !PREV_DOWN || autoDown == Configs::SPEEDS[level])
	{
		move(Movement::DOWN);
		trySolidize();

		if (autoDown == Configs::SPEEDS[level])
			autoDown = 0;
	}
}

#include "TetrisX.h"

// ============================================================================================================================================================
// 																		M o v e m e n t
// ============================================================================================================================================================

/**
 * @brief Captures information regarding the specified movement type and direction, stores the resulting grid indices, and provides feedback on the
 * feasibility of the intended movement direction. The function terminates early if a collision is detected.
 * @param dir enum class Movement { ROTATION, DOWN, LEFT, RIGHT }
 */
void TetrisX::setMoveInfo(Movement dir)
{
	moveInfo.canMove = false;														// assumption: currBlock can't move
	short offIdx;
	short i = -1;

	if (dir == Movement::ROTATION)
	{
		for (B_Cell& b : currBlock)
		{
			// a rotation for the square (ID = 6) never actually arrives here! Listed also as ROT_4X4 solely for the sake of correctness
			offIdx = (currID < 6 ? Configs::ROT_3X3[b.lvl][b.off] : Configs::ROT_4X4[b.lvl][b.off]);

			moveInfo.idx[++i] = b.idx + offIdx;										// collecting the target cell indices for the actual move
			if (board[moveInfo.idx[i]].solid)										// the check: is the targeted cell free?
				return;
		}
	}

	else
	{	// DOWN | LEFT | RIGHT
		if (dir == Movement::DOWN) offIdx = Configs::COLS;
		else if (dir == Movement::LEFT) offIdx = -1;
		else if (dir == Movement::RIGHT) offIdx = 1;

		for (B_Cell& b : currBlock)													// same technique as above (just the offsets can set before once)
		{
			moveInfo.idx[++i] = b.idx + offIdx;
			if (board[moveInfo.idx[i]].solid)
				return;
		}
	}

	moveInfo.canMove = true;														// when arrived here, the currBlock can move
	actionPerformed = true;															// an action - requiring an update of the "canvas" - is happened
}

/**
 * @brief Executes the passed movement for the `currBlock`, if applicable.
 *
 * Invokes `setMoveInfo(Movement)` to check and pre-collect the resulting cells to occupy. If the target movement is applicable, this function performs
 * the movement by updating the board and the currBlock data according to the pre-collected data and the target direction. Also, according the direction
 * of the movement, two different approaches are required during the loop so that the current blocks data isn't overriden faulty.
 * @param dir direction of movement -> enum class Movement { DOWN, LEFT, RIGHT } \ {ROTATION}
 */
void TetrisX::move(Movement dir)
{
	setMoveInfo(dir);																// check and get the data for the user defined movement

	if (moveInfo.canMove)															// if the move is possible, the pre collected indices will be occupied
	{
		short i = -1;
		if (dir == Movement::LEFT)
		{
			for (B_Cell& b : currBlock)												// iterates in ascending order of b.idx (B_cell is sorted that way)
			{
				board[b.idx].id = 0;
				b.idx = moveInfo.idx[++i];
				board[b.idx] = { b.idx, currID };
			}
		}

		else
		{	// DOWN | RIGHT		(Difference: iteration in reverse direction)
			short i = 4;
			for (B_Cell& b : currBlock | std::views::reverse)						 // iterates in descendig order of the indices
			{
				board[b.idx].id = 0;
				b.idx = moveInfo.idx[--i];
				board[b.idx] = { b.idx, currID };
			}
		}
	}
}

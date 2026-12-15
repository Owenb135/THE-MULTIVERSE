#include "TetrisX.h"

/**
 * @brief Rotates the current block clockwise. Like `move(Movement)`, this function calls `setMoveInfo(Movement)` and occupies the designated cells,
 * provided the movement is possible. The loop strictly requires the B-cell indices to be in ascending order; therefore, the order must be sorted into
 * ascending sequence again after each rotation to ensure future movements work correctly.
 */
void TetrisX::rotate()
{
	setMoveInfo(Movement::ROTATION);

	if (moveInfo.canMove)
	{
		short i = -1;
		for (B_Cell& b : currBlock)
		{
			board[b.idx].id = 0;
			b.idx = moveInfo.idx[++i];
			b.off = b.off < 3 ? (b.off + 1) : 0;									// bypassing a high cost modulo operation
		}

		for (B_Cell& b : currBlock)													// process the rotated blocks onto the board
			board[b.idx] = { b.idx, currID };

		std::ranges::sort(currBlock, {}, &B_Cell::idx);								// sort the B_Cells in ascending order by board index
	}
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------
// 															   C o m p l e t i o n   R o u t i n e
// ------------------------------------------------------------------------------------------------------------------------------------------------------------

/**
 * @brief When `currBlock` encounters a solid block or the bottom edge of the game board during its downward movement, this function converts `currBlock`
 * into a solid block as well. It also determines the row where the block has landed; starting from this row, the system checks — moving from right to left
 * and upwards — whether and how many complete rows have been formed. This bottommost row is captured for further processing.
 */
void TetrisX::trySolidize()
{
	if (!moveInfo.canMove)
	{
		uint16_t bottomIdx = 1;														// to avoid division by zero (even though it is guaranteed to be populated)
		uint8_t k = 0;																// index for the comparison with BLOCKS

		for (B_Cell& b : currBlock)
		{
			board[b.idx].solid = true;												// currBlock is registered as SOLID in the board
			bottomIdx = b.idx;														// since currBlock is sorted in ascending order => last B_cell.idx = max
		}
		bottomIdx /= Configs::COLS;													// bottommost row as the index, from which 4 rows upwards must be checked

		if (bottomIdx > 0)
		{
			bottomRow = bottomIdx;													// bottomRow is uint8_t, but indexing unfortunately requires values ​​> 255
			complFSM = State::BOOM_1;												// the completion routine begins
		}

		currID = 0;																	// key control and autoDown are implicitly "disabled"
		hitGround = true;															// impact detected
	}
}

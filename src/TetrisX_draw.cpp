#include "TetrisX.h"

/**
 * @brief Populates the `std::stringstream` with the Unicode characters referenced by each cell's ID and inserts a newline character after each row.
 * Flushing causes the console to immediately output the contents of the `std::stringstream`. The stream is also prepared for the next frame's output.
 */
void TetrisX::drawBoard()
{
	if (actionPerformed)
	{
		// set cursor to position 0
		ss << Configs::CURSOR_POS0;
		ss << "🎄 CHRISTMAS TETRISX: GIFT STACK 🎁\n";

		// temporary FlatBlock
		FlatBlock nextBlock = Configs::FLAT_BLOCKS[nextID - 1];

		// ss << title bar (incl. updates)
		ss << Configs::HUD[0] << std::format("{:0>6} \U00002503", score) << nextBlock[0];
		ss << Configs::HUD[1] << std::format("{:0>3}    \U00002503", level) << nextBlock[1];
		ss << Configs::HUD[2] << std::format("{:0>3}    \U00002503", lines) << nextBlock[2];
		ss << Configs::HUD[3];

		// Just in terms of efficiency and performance, we resort to code duplication here (we don't want to disrupt every draw loop) !!!
		if (!isBlocked)
		{
			// ss << current game board
			for (uint8_t r = 0; r < Configs::ROWS; ++r)
			{
				uint16_t base = r * Configs::COLS;

				for (uint8_t c = 0; c < Configs::COLS; ++c)
					ss << Configs::VISUALS[board[base + c].id];

				ss << '\n';
			}
		}

		else // isBlocked = GAME OVER screen (same code as above, but called once in a game session)
		{
			for (uint8_t r = 0; r < Configs::ROWS; ++r)
			{
				uint16_t base = r * Configs::COLS;

				switch (r)
				{
					case  6: ss << Configs::GAM_OVER[0]; break;
					case  7: ss << Configs::GAM_OVER[1]; break;
					case  8: ss << Configs::GAM_OVER[2]; break;
					case  9: ss << Configs::GAM_OVER[3]; break;
					case 10: ss << Configs::GAM_OVER[4]; break;
					case 11: ss << Configs::GAM_OVER[5]; break;

					default:
						for (uint8_t c = 0; c < Configs::COLS; ++c)
							ss << Configs::VISUALS[board[base + c].id];
						break;
				}
				ss << '\n';
			}

			gameOver = true;
		}

		// immediately output the current game board frame to the console and reset the string stream
		std::cout << ss.str() << std::flush;
		ss.str(""); ss.clear();

		actionPerformed = false;
	}
}

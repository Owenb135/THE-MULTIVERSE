#include "TetrisX.h"

// ============================================================================================================================================================
// 																	   M a i n   L o o p
// ============================================================================================================================================================

/**
 * @brief Starts the main loop and thus the next game session.
 */
void TetrisX::startLoop()
{
	std::cout << std::flush;														// flush the console for immediate response

	const std::chrono::microseconds FRAME_LEN(20000);								// fixed update rate (1000 ms / 20 ms => 50 FPS)
	std::chrono::microseconds accu(0);												// accumulator for summation of the elapsed time
	auto lastTime = std::chrono::steady_clock::now();								// save current time


	while (isRunning)																// the MAIN LOOP starts (vasts the applications whole lifetime)
	{
		auto currTime = std::chrono::steady_clock::now();
		auto elapsedTime = std::chrono::duration_cast<std::chrono::microseconds>(currTime - lastTime);

		if (elapsedTime.count() == 0) continue;										// GUARD: bypass the rest, when no time diff. is registered

		lastTime = currTime;
		accu += elapsedTime;

		while (accu >= FRAME_LEN)													// enter at each target FRAME (every 20 ms => 50 FPS)
		{
			accu -= FRAME_LEN;

			processInput();

			if (!gameOver)
			{
				updateGame();
				drawBoard();

				++autoDown;
				++complFrame;
			}
		}
	}
}

// ============================================================================================================================================================
// 																		C o n t r o l s
// ============================================================================================================================================================

/**
 * @brief Essentially the listener for user inputs (uses the AsyncKey namespace)
 */
void TetrisX::processInput()
{
	if (gameOver)
	{
		if (AsyncKey::isPressed(AsyncKey::Key::K))
		{
			isRunning = false;
		}
		else if (AsyncKey::isPressed(AsyncKey::Key::ENTER))
			initNewGame();
		return;
	}

	if (AsyncKey::isPressed(AsyncKey::Key::K))
	{
		isRunning = false;
		return;
	}

	if (currID)
	{
		bool ROT = AsyncKey::isPressed(AsyncKey::Key::UP);
		bool LEFT = AsyncKey::isPressed(AsyncKey::Key::LEFT);
		bool RIGHT = AsyncKey::isPressed(AsyncKey::Key::RIGHT);

		CURR_DOWN = AsyncKey::isPressed(AsyncKey::Key::DOWN);
		if (LEFT && !PREV_L)  move(Movement::LEFT);
		if (RIGHT && !PREV_R) move(Movement::RIGHT);
		if (currID != 6 && (ROT && !PREV_ROT)) rotate();						// Square (ID = 6) is not rotated! (saving resources)

		PREV_L = LEFT;
		PREV_R = RIGHT;
		PREV_ROT = ROT;
	}
}

/**
 * @brief Updates the game board (the game logic). Advances the line-completion routine, spawns a new block or handles the falling block.
 */
void TetrisX::updateGame()
{
	if (complFSM != State::IDLE)
		advanceCompletion();

	if (complFSM == State::IDLE)
	{
		if (newBlock)
			spawnNextBlock();
		else
			handleFalling();
	}
}

#pragma once

#include "AsyncKey.h"

namespace pong {

inline constexpr int kBoardWidth = 50;
inline constexpr int kBoardHeight = 20;
inline constexpr int kPaddleHeight = 4;
inline constexpr int kLeftPaddleX = 2;
inline constexpr int kRightPaddleX = kBoardWidth - 3;
inline constexpr int kWinningScore = 5;

struct State {
	int leftPaddleY = (kBoardHeight - kPaddleHeight) / 2;
	int rightPaddleY = (kBoardHeight - kPaddleHeight) / 2;
	int ballX = kBoardWidth / 2;
	int ballY = kBoardHeight / 2;
	int ballVelocityX = 1;
	int ballVelocityY = 1;
	int leftScore = 0;
	int rightScore = 0;
	bool gameOver = false;
};

void reset(State& state);
void moveBot(State& state);
void advance(State& state);

} // namespace pong

class PongGame {
public:
	PongGame();
	~PongGame();

private:
	pong::State state;
	bool isRunning = true;
	int botMoveDelay = 0;

	void processInput();
	void updatePlayerPaddle();
	void updateBot();
	void drawBoard();
	void startLoop();
};

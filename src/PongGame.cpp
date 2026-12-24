#include "PongGame.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>

namespace {

constexpr int kTopWall = 1;
constexpr int kBottomWall = pong::kBoardHeight - 2;

void serve(pong::State& state, int directionX) {
	state.ballX = pong::kBoardWidth / 2;
	state.ballY = pong::kBoardHeight / 2;
	state.ballVelocityX = directionX;
	state.ballVelocityY = 1;
}

bool overlapsPaddle(int ballY, int paddleY) {
	return ballY >= paddleY && ballY < paddleY + pong::kPaddleHeight;
}

void reflectFromPaddle(pong::State& state, int paddleY, int directionX) {
	state.ballVelocityX = directionX;
	const int offset = state.ballY - (paddleY + pong::kPaddleHeight / 2);
	if (offset < 0)
		state.ballVelocityY = -1;
	else if (offset > 0)
		state.ballVelocityY = 1;
}

} // namespace

namespace pong {

void reset(State& state) {
	state = State{};
}

void moveBot(State& state) {
	const int center = (kBoardHeight - kPaddleHeight) / 2;
	const int target = state.ballVelocityX > 0
		? state.ballY - kPaddleHeight / 2
		: center;
	if (state.rightPaddleY < target)
		++state.rightPaddleY;
	else if (state.rightPaddleY > target)
		--state.rightPaddleY;

	state.rightPaddleY = std::clamp(state.rightPaddleY, 1,
		kBoardHeight - kPaddleHeight - 1);
}

void advance(State& state) {
	if (state.gameOver)
		return;

	int nextY = state.ballY + state.ballVelocityY;
	if (nextY <= kTopWall || nextY >= kBottomWall) {
		state.ballVelocityY *= -1;
		nextY = state.ballY + state.ballVelocityY;
	}

	const int nextX = state.ballX + state.ballVelocityX;
	if (nextX <= 0) {
		++state.rightScore;
		state.gameOver = state.rightScore >= kWinningScore;
		serve(state, -1);
		return;
	}
	if (nextX >= kBoardWidth - 1) {
		++state.leftScore;
		state.gameOver = state.leftScore >= kWinningScore;
		serve(state, 1);
		return;
	}

	if (nextX == kLeftPaddleX && overlapsPaddle(nextY, state.leftPaddleY)) {
		state.ballX = kLeftPaddleX;
		state.ballY = nextY;
		reflectFromPaddle(state, state.leftPaddleY, 1);
		return;
	}
	if (nextX == kRightPaddleX && overlapsPaddle(nextY, state.rightPaddleY)) {
		state.ballX = kRightPaddleX;
		state.ballY = nextY;
		reflectFromPaddle(state, state.rightPaddleY, -1);
		return;
	}

	state.ballX = nextX;
	state.ballY = nextY;
}

} // namespace pong

PongGame::PongGame() {
	AsyncKey::initTerminal();
	std::cout << "\033[2J\033[?25l"
		<< "PONG - first to " << pong::kWinningScore << " wins\n\n"
		<< "Move the paddle with W / S. The other paddle is controlled by the computer.\n"
		<< "K: quit     ENTER: restart after a match\n"
		<< "Starting in 2 seconds..." << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(2));
	pong::reset(state);
	startLoop();
}

PongGame::~PongGame() {
	std::cout << "\033[?25h";
	AsyncKey::restoreTerminal();
}

void PongGame::processInput() {
	if (AsyncKey::isPressed(AsyncKey::Key::K)) {
		isRunning = false;
		return;
	}

	if (state.gameOver && AsyncKey::isPressed(AsyncKey::Key::ENTER))
	{
		pong::reset(state);
		botMoveDelay = 0;
	}
}

void PongGame::updatePlayerPaddle() {
	if (AsyncKey::isPressed(AsyncKey::Key::W))
		state.leftPaddleY = std::max(1, state.leftPaddleY - 1);
	if (AsyncKey::isPressed(AsyncKey::Key::S))
		state.leftPaddleY = std::min(pong::kBoardHeight - pong::kPaddleHeight - 1,
			state.leftPaddleY + 1);
}

void PongGame::updateBot() {
	if (botMoveDelay == 0) {
		pong::moveBot(state);
		botMoveDelay = 1;
	} else {
		--botMoveDelay;
	}
}

void PongGame::drawBoard() {
	std::cout << "\033[H"
		<< "PONG                 " << state.leftScore << " : " << state.rightScore << "\n"
		<< '+' << std::string(pong::kBoardWidth - 2, '-') << "+\n";

	for (int y = 1; y < pong::kBoardHeight - 1; ++y) {
		std::cout << '|';
		for (int x = 1; x < pong::kBoardWidth - 1; ++x) {
			char cell = ' ';
			if (x == pong::kBoardWidth / 2 && y % 2 == 0)
				cell = ':';
			if (x == pong::kLeftPaddleX &&
				y >= state.leftPaddleY && y < state.leftPaddleY + pong::kPaddleHeight)
				cell = '|';
			if (x == pong::kRightPaddleX &&
				y >= state.rightPaddleY && y < state.rightPaddleY + pong::kPaddleHeight)
				cell = '|';
			if (x == state.ballX && y == state.ballY)
				cell = 'O';
			std::cout << cell;
		}
		std::cout << "|\n";
	}

	std::cout << '+' << std::string(pong::kBoardWidth - 2, '-') << "+\n"
		<< "W/S: move paddle    First to " << pong::kWinningScore << " wins    K: quit";
	if (state.gameOver)
		std::cout << "\n"
			<< (state.leftScore >= pong::kWinningScore ? "LEFT" : "RIGHT")
			<< " PLAYER WINS! Press ENTER to play again or K to quit.";
	std::cout << std::flush;
}

void PongGame::startLoop() {
	using clock = std::chrono::steady_clock;
	const auto frameDuration = std::chrono::milliseconds(20);
	const auto ballStep = std::chrono::milliseconds(100);
	auto nextFrame = clock::now();
	auto lastBallStep = nextFrame;

	while (isRunning) {
		nextFrame += frameDuration;
		processInput();
		if (!isRunning)
			break;

		if (!state.gameOver) {
			updatePlayerPaddle();
			const auto now = clock::now();
			if (now - lastBallStep >= ballStep) {
				updateBot();
				pong::advance(state);
				lastBallStep = now;
			}
		}
		drawBoard();
		std::this_thread::sleep_until(nextFrame);
	}
}

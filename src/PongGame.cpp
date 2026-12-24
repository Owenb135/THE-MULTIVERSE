#include "PongGame.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>

namespace {

constexpr int kTopWall = 1;
constexpr int kBottomWall = pong::kBoardHeight - 2;

int cellIndex(int row, int col) {
	return row * pong::kBoardWidth + col;
}

bool overlapsPaddle(int ballY, int paddleY) {
	return ballY >= paddleY && ballY < paddleY + pong::kPaddleHeight;
}

void serve(pong::State& state, int directionX) {
	state.ballX = pong::kBoardWidth / 2;
	state.ballY = pong::kBoardHeight / 2;
	state.ballVelocityX = directionX;
	state.ballVelocityY = 1;
}

void reflectFromPaddle(pong::State& state, int paddleY, int hitY, int directionX) {
	state.ballVelocityX = directionX;
	const int offset = hitY - (paddleY + pong::kPaddleHeight / 2);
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

void movePlayer(State& state, PlayerMove move) {
	const int maxPaddleY = kBoardHeight - kPaddleHeight - 1;
	const int delta = move == PlayerMove::Up
		? -kPlayerRowsPerPress
		: kPlayerRowsPerPress;
	state.leftPaddleY = std::clamp(state.leftPaddleY + delta, 1, maxPaddleY);
}

bool botMakesError(int percentileRoll) {
	return percentileRoll >= 0 && percentileRoll < kBotErrorPercent;
}

void moveBot(State& state, int percentileRoll) {
	if (botMakesError(percentileRoll))
		return;

	const int center = (kBoardHeight - kPaddleHeight) / 2;
	const int maxPaddleY = kBoardHeight - kPaddleHeight - 1;
	const int target = std::clamp(
		state.ballVelocityX > 0 ? state.ballY - kPaddleHeight / 2 : center,
		1, maxPaddleY);
	state.rightPaddleY += std::clamp(target - state.rightPaddleY, -1, 1);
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
		reflectFromPaddle(state, state.leftPaddleY, nextY, 1);
		return;
	}
	if (nextX == kRightPaddleX && overlapsPaddle(nextY, state.rightPaddleY)) {
		state.ballX = kRightPaddleX;
		state.ballY = nextY;
		reflectFromPaddle(state, state.rightPaddleY, nextY, -1);
		return;
	}

	state.ballX = nextX;
	state.ballY = nextY;
}

} // namespace pong

PongGame::PongGame() {
	AsyncKey::initTerminal();
	std::cout << Configs::CLEAR_DISPL << Configs::HIDE_CURSOR
		<< "🎄 CHRISTMAS PONG: SNOWBALL RALLY 🎄\n\n"
		<< "Return Santa's snowball past the elf's paddle!\n"
		<< "W / S         Move your paddle\n"
		<< "ENTER         Start a new rally after the match\n"
		<< "K             Return to the Christmas menu\n\n"
		<< "The sleigh takes off in 3 seconds..." << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(3));
	std::cout << Configs::CLEAR_DISPL << Configs::CURSOR_POS0;
	initNewGame();
	startLoop();
}

PongGame::~PongGame() {
	std::cout << Configs::SHOW_CURSOR;
	AsyncKey::restoreTerminal();
}

void PongGame::initNewGame() {
	pong::reset(state);
	ballFrame = 0;
	setBoard();
	drawBoard();
}

void PongGame::setBoard() {
	board.fill(0);
	for (int col = 0; col < pong::kBoardWidth; ++col) {
		const uint8_t candyCane = col % 2 == 0 ? 4 : 5;
		board[idx(0, col)] = candyCane;
		board[idx(pong::kBoardHeight - 1, col)] = candyCane;
	}
	for (int row = 0; row < pong::kBoardHeight; ++row) {
		const uint8_t candyCane = row % 2 == 0 ? 4 : 5;
		board[idx(row, 0)] = candyCane;
		board[idx(row, pong::kBoardWidth - 1)] = candyCane;
	}
}

void PongGame::startLoop() {
	std::cout << std::flush;

	const std::chrono::microseconds frameLength(Configs::FRAME_MS * 1000);
	std::chrono::microseconds accumulator(0);
	auto lastTime = std::chrono::steady_clock::now();
	const int framesPerBallStep = Configs::BALL_STEP_MS / Configs::FRAME_MS;

	while (isRunning) {
		const auto currentTime = std::chrono::steady_clock::now();
		const auto elapsedTime =
			std::chrono::duration_cast<std::chrono::microseconds>(currentTime - lastTime);
		if (elapsedTime.count() == 0)
			continue;

		lastTime = currentTime;
		accumulator += elapsedTime;

		while (accumulator >= frameLength) {
			accumulator -= frameLength;
			processInput();
			if (!isRunning)
				break;

			if (!state.gameOver) {
				updatePlayerPaddle();
				if (++ballFrame >= framesPerBallStep) {
					ballFrame = 0;
					updateGame();
				}
			}
			drawBoard();
		}
	}
}

void PongGame::processInput() {
	if (AsyncKey::isPressed(AsyncKey::Key::K)) {
		isRunning = false;
		return;
	}
	if (state.gameOver && AsyncKey::isPressed(AsyncKey::Key::ENTER))
		initNewGame();
}

void PongGame::updatePlayerPaddle() {
	if (AsyncKey::isPressed(AsyncKey::Key::W))
		pong::movePlayer(state, pong::PlayerMove::Up);
	if (AsyncKey::isPressed(AsyncKey::Key::S))
		pong::movePlayer(state, pong::PlayerMove::Down);
}

void PongGame::updateGame() {
	std::uniform_int_distribution<int> errorRoll(0, 99);
	pong::moveBot(state, errorRoll(rng));
	pong::advance(state);
}

void PongGame::drawBoard() {
	setBoard();
	for (int offset = 0; offset < pong::kPaddleHeight; ++offset) {
		board[idx(state.leftPaddleY + offset, pong::kLeftPaddleX)] = 1;
		board[idx(state.rightPaddleY + offset, pong::kRightPaddleX)] = 2;
	}
	board[idx(state.ballY, state.ballX)] = 3;

	ss << Configs::CURSOR_POS0
		<< "🎄 SNOWBALL RALLY   YOU: " << state.leftScore
		<< "     ELF: " << state.rightScore << "\n"
		<< "W/S: move paddle     First to " << pong::kWinningScore
		<< "     K: leave the North Pole\n\n";

	for (int row = 0; row < pong::kBoardHeight; ++row) {
		for (int col = 0; col < pong::kBoardWidth; ++col) {
			const uint8_t cell = board[idx(row, col)];
			if (cell != 0)
				ss << Configs::VISUALS[cell];
			else if (col == pong::kBoardWidth / 2 && row % 2 == 0)
				ss << ": ";
			else
				ss << Configs::VISUALS[0];
		}
		ss << '\n';
	}

	if (state.gameOver) {
		ss << "\n              R A L L Y   O V E R\n"
			<< (state.leftScore >= pong::kWinningScore ? "       🎁 YOU WIN THE GIFT!\n" : "       THE ELF WINS THIS RALLY!\n")
			<< "     [ENTER] Play Again        [K] Leave\n";
	}

	std::cout << ss.str() << std::flush;
	ss.str("");
	ss.clear();
}

#pragma once

#include "AsyncKey.h"

#include <array>
#include <cstdint>
#include <random>
#include <sstream>
#include <string_view>

namespace pong {

inline constexpr int kBoardWidth = 34;
inline constexpr int kBoardHeight = 18;
inline constexpr int kPaddleHeight = 4;
inline constexpr int kLeftPaddleX = 2;
inline constexpr int kRightPaddleX = kBoardWidth - 3;
inline constexpr int kWinningScore = 20;
inline constexpr int kPlayerRowsPerPress = 2;
inline constexpr int kBotErrorPercent = 35;

enum class PlayerMove { Up, Down };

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
void movePlayer(State& state, PlayerMove move);
bool botMakesError(int percentileRoll);
void moveBot(State& state, int percentileRoll);
void advance(State& state);

} // namespace pong

class PongGame {
public:
	PongGame();
	~PongGame();

private:
	struct Configs {
		static constexpr std::string_view CURSOR_POS0 = "\033[H";
		static constexpr std::string_view CLEAR_DISPL = "\033[2J";
		static constexpr std::string_view HIDE_CURSOR = "\033[?25l";
		static constexpr std::string_view SHOW_CURSOR = "\033[?25h";
		static constexpr int FRAME_MS = 20;
		static constexpr int BALL_STEP_MS = 100;
		static constexpr std::array<std::string_view, 6> VISUALS = {
			"  ", "🟩", "🟥", "⚪", "🟥", "⬜"
		};
	};

	pong::State state;
	std::array<uint8_t, pong::kBoardWidth * pong::kBoardHeight> board{};
	std::mt19937 rng{std::random_device{}()};
	std::stringstream ss;
	bool isRunning = true;
	int ballFrame = 0;

	void initNewGame();
	void setBoard();
	void startLoop();
	void processInput();
	void updatePlayerPaddle();
	void updateGame();
	void drawBoard();

	static constexpr int idx(int row, int col) {
		return row * pong::kBoardWidth + col;
	}
};

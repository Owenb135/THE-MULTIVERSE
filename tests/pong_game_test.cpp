#include "PongGame.h"

#include <iostream>
#include <string_view>

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
	if (!condition) {
		std::cerr << "FAIL: " << message << '\n';
		++failures;
	}
}

void testReset() {
	pong::State state;
	state.leftScore = 3;
	state.rightPaddleY = 2;
	pong::reset(state);

	expect(state.leftScore == 0 && state.rightScore == 0, "reset clears both scores");
	expect(state.ballX == pong::kBoardWidth / 2 &&
		state.ballY == pong::kBoardHeight / 2, "reset centers the ball");
	expect(state.leftPaddleY == (pong::kBoardHeight - pong::kPaddleHeight) / 2 &&
		state.rightPaddleY == state.leftPaddleY, "reset centers both paddles");
	expect(!state.gameOver, "reset clears the game-over state");
}

void testWallBounce() {
	pong::State state;
	state.ballX = 10;
	state.ballY = 1;
	state.ballVelocityX = 1;
	state.ballVelocityY = -1;
	pong::advance(state);

	expect(state.ballY == 2 && state.ballVelocityY == 1, "ball bounces down from the top wall");
}

void testPlayerMovement() {
	pong::State state;
	state.leftPaddleY = 7;
	pong::movePlayer(state, pong::PlayerMove::Up);
	expect(state.leftPaddleY == 5, "player moves two rows per key press");

	pong::movePlayer(state, pong::PlayerMove::Down);
	expect(state.leftPaddleY == 7, "player can move back down");

	state.leftPaddleY = 1;
	pong::movePlayer(state, pong::PlayerMove::Up);
	expect(state.leftPaddleY == 1, "player paddle stays inside the top wall");

	state.leftPaddleY = pong::kBoardHeight - pong::kPaddleHeight - 1;
	pong::movePlayer(state, pong::PlayerMove::Down);
	expect(state.leftPaddleY == pong::kBoardHeight - pong::kPaddleHeight - 1,
		"player paddle stays inside the bottom wall");
}

void testBotMovement() {
	pong::State state;
	state.rightPaddleY = 4;
	state.ballY = 10;
	state.ballVelocityX = 1;
	pong::moveBot(state, 99);
	expect(state.rightPaddleY == 5, "bot tracks the incoming ball one row per tick");

	state.rightPaddleY = pong::kBoardHeight - pong::kPaddleHeight - 1;
	state.ballY = pong::kBoardHeight - 2;
	pong::moveBot(state, 99);
	expect(state.rightPaddleY == pong::kBoardHeight - pong::kPaddleHeight - 1,
		"bot paddle stays inside the board");
}

void testBotErrorRate() {
	expect(pong::botMakesError(0), "bot can make an error at the start of the percentile range");
	expect(pong::botMakesError(pong::kBotErrorPercent - 1),
		"bot errors across the configured 35 percent range");
	expect(!pong::botMakesError(pong::kBotErrorPercent),
		"bot moves outside the configured error range");
	expect(!pong::botMakesError(99), "bot moves at the top of the percentile range");

	pong::State state;
	state.rightPaddleY = 4;
	state.ballY = 10;
	pong::moveBot(state, pong::kBotErrorPercent - 1);
	expect(state.rightPaddleY == 4, "a bot error skips its paddle move");
	pong::moveBot(state, pong::kBotErrorPercent);
	expect(state.rightPaddleY == 5, "the bot resumes tracking after an error");
}

void testBotReturnsBall() {
	pong::State state;
	state.rightPaddleY = 5;
	state.ballX = pong::kRightPaddleX - 7;
	state.ballY = 8;
	state.ballVelocityX = 1;
	state.ballVelocityY = 1;

	for (int step = 0; step < 7; ++step) {
		pong::moveBot(state, 99);
		pong::advance(state);
	}

	expect(state.ballX == pong::kRightPaddleX && state.ballVelocityX == -1,
		"bot tracks and returns a descending ball from a distant paddle position");
	expect(state.rightScore == 0, "a successful bot return does not award a point");
}

void testPaddleBounce() {
	pong::State state;
	state.leftPaddleY = 5;
	state.ballX = pong::kLeftPaddleX + 1;
	state.ballY = 5;
	state.ballVelocityX = -1;
	state.ballVelocityY = 1;
	pong::advance(state);

	expect(state.ballX == pong::kLeftPaddleX && state.ballVelocityX == 1,
		"left paddle returns the ball to the right");
	expect(state.ballY == 6 && state.ballVelocityY == -1,
		"impact near the top of a paddle angles the ball upward");
}

void testScoringAndWin() {
	pong::State state;
	state.leftScore = pong::kWinningScore - 1;
	state.ballX = pong::kBoardWidth - 2;
	state.ballY = 10;
	state.ballVelocityX = 1;
	pong::advance(state);

	expect(state.leftScore == pong::kWinningScore, "right-side miss awards a point to the left player");
	expect(state.gameOver, "reaching the winning score ends the match");
	expect(state.ballX == pong::kBoardWidth / 2 &&
		state.ballY == pong::kBoardHeight / 2, "scoring resets the ball to the center");

	pong::advance(state);
	expect(state.leftScore == pong::kWinningScore, "a finished match does not continue scoring");

	pong::State botScores;
	botScores.ballX = 1;
	botScores.ballY = 10;
	botScores.ballVelocityX = -1;
	pong::advance(botScores);
	expect(botScores.rightScore == 1 && !botScores.gameOver,
		"left-side miss awards a point to the computer");
	expect(botScores.ballVelocityX == -1, "next serve travels toward the player after the bot scores");
}

} // namespace

int main() {
	testReset();
	testWallBounce();
	testPlayerMovement();
	testBotMovement();
	testBotErrorRate();
	testBotReturnsBall();
	testPaddleBounce();
	testScoringAndWin();
	return failures == 0 ? 0 : 1;
}

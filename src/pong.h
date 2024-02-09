/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef PONG_H
#define PONG_H

#include <nova-cpp/vec2.h>

namespace nova {
	class Actor;
	class Game;
}

class Pong
{
public:
	Pong(nova::Game& game);

	void onTick(float dt);

private:
	bool isPlaying() const;
	void restartRound();
	void startNewRound();
	void checkBorders();
	void checkPaddleBounce();
	bool isOverlapping(nova::Actor* a, nova::Actor* b) const;

	nova::Game& mGame;
	nova::Actor* mLeftPlayer;
	nova::Actor* mRightPlayer;
	nova::Actor* mBall;

	nova::Vec2 mBallVelocity;
	float mTimeCounter;
	int mLeftPlayerScore;
	int mRightPlayerScore;
	bool mLeftWonLast;
};

#endif


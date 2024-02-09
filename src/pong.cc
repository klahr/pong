/* SPDX-License-Identifier: GPL-3.0-only */
#include "pong.h"
#include <nova-cpp/game.h>
#include <nova-cpp/keys.h>
#include <cstdio>

Pong::Pong(nova::Game& game)
	: mGame(game)
	, mTimeCounter(0)
	, mLeftPlayerScore(0)
	, mRightPlayerScore(0)
	, mLeftWonLast(true)
{
	nova::Material* m = mGame.getMaterial("White");
	nova::Scene* s = mGame.getActiveScene();
	for (int i = 0; i < 30; ++i) {
		nova::Actor* a = new nova::Actor();
		a->setSprite(m, 8.0f, 8.0f);
		a->setPosition(320.0f, 16.0f * i + 4.0f);
		s->addActor(a);
	}
	mLeftPlayer = game.getActor("LeftPlayer");
	mRightPlayer = game.getActor("RightPlayer");
	mBall = game.getActor("Ball");
	restartRound();
}

void Pong::onTick(float dt) {
	mTimeCounter += dt;

	if (!isPlaying() && mTimeCounter > 1.0f) {
		startNewRound();
	}

	const float paddleSpeed = 250.0f;
	if (mGame.isKeyPressed(nova::Key::KEY_f)) {
		mLeftPlayer->translate(0, paddleSpeed * dt);
	} else if (mGame.isKeyPressed(nova::Key::KEY_d)) {
		mLeftPlayer->translate(0, -paddleSpeed * dt);
	}
	if (mGame.isKeyPressed(nova::Key::KEY_j)) {
		mRightPlayer->translate(0, paddleSpeed * dt);
	} else if (mGame.isKeyPressed(nova::Key::KEY_k)) {
		mRightPlayer->translate(0, -paddleSpeed * dt);
	}

	checkBorders();
	checkPaddleBounce();

	mBall->translate(mBallVelocity.x * dt, mBallVelocity.y * dt);
}

bool Pong::isPlaying() const {
	return mBallVelocity.squaredLength() > 0;
}

void Pong::restartRound() {
	mBallVelocity = nova::Vec2();	
	const nova::Vec2 vws = mGame.getVirtualWindowSize();
	mBall->setPosition(vws.x * 0.5f, vws.y * 0.5f);
	mTimeCounter = 0;
	printf("Score: %d - %d\n", mLeftPlayerScore, mRightPlayerScore);
}

void Pong::startNewRound() {
	mBallVelocity.y = 50.0f;
	if (mLeftWonLast) {
		mBallVelocity.x = -150.0f;	
	} else {
		mBallVelocity.x = 150.0f;
	}
}

void Pong::checkBorders() {
	const nova::Vec2 vws = mGame.getVirtualWindowSize();

	const nova::Vec2 lpp = mLeftPlayer->getPosition();
	const nova::Vec2 lps = mLeftPlayer->getSize();
	const nova::Vec2 rpp = mRightPlayer->getPosition();
	const nova::Vec2 rps = mRightPlayer->getSize();
	const nova::Vec2 bp = mBall->getPosition();
	const nova::Vec2 bs = mBall->getSize();
	
	if (lpp.y < lps.y * 0.5f) {
		mLeftPlayer->setPosition(lpp.x, lps.y * 0.5f);
	} else if (lpp.y > vws.y - lps.y * 0.5f) {
		mLeftPlayer->setPosition(lpp.x, vws.y - lps.y * 0.5f);
	}

	if (rpp.y < rps.y * 0.5f) {
		mRightPlayer->setPosition(rpp.x, rps.y * 0.5f);
	} else if (rpp.y > vws.y - rps.y * 0.5f) {
		mRightPlayer->setPosition(rpp.x, vws.y - rps.y * 0.5f);
	}

	if (bp.x < 0 + bs.x * 0.5f) {
		++mRightPlayerScore;
		mLeftWonLast = false;
		restartRound();
	} else if (bp.x > vws.x - bs.x * 0.5f) {
		++mLeftPlayerScore;
		mLeftWonLast = true;
		restartRound();
	} else {
		if (bp.y - bs.y * 0.5f < 0 || bp.y + bs.y * 0.5f > vws.y) {
			mBallVelocity.y = -mBallVelocity.y;
		}
	}
}

void Pong::checkPaddleBounce() {
	if (isOverlapping(mLeftPlayer, mBall)) {
		mBallVelocity.x = -mBallVelocity.x * 1.1f;
		mBallVelocity.y = 4.0f * (mBall->getPosition().y - mLeftPlayer->getPosition().y);
	} else if (isOverlapping(mRightPlayer, mBall)) {
		mBallVelocity.x = -mBallVelocity.x * 1.1f;
		mBallVelocity.y = 4.0f * (mBall->getPosition().y - mRightPlayer->getPosition().y);
	}	
}

bool Pong::isOverlapping(nova::Actor* a, nova::Actor* b) const {
	nova::Vec2 ap = a->getPosition();
	nova::Vec2 as = a->getSize();
	nova::Vec2 bp = b->getPosition();
	nova::Vec2 bs = b->getSize();

	if (ap.x + as.x * 0.5f < bp.x - bs.x * 0.5f) {
		return false;
	}
	if (ap.x - as.x * 0.5f > bp.x + bs.x * 0.5f) {
		return false;
	}
	if (ap.y + as.y * 0.5f < bp.y - bs.y * 0.5f) {
		return false;
	}
	if (ap.y - as.y * 0.5f > bp.y + bs.y * 0.5f) {
		return false;
	}

	return true;
}

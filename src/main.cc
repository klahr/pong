/* SPDX-License-Identifier: GPL-3.0-only */
#include <nova-cpp/game.h>
#include "pong.h"

int main() {
	nova::Game g;
	g.loadResources("assets/resources.json");
	g.setVirtualWindowSize(640.0f, 480.0f);
	g.setActiveScene("Play");

	Pong p = Pong(g);

	while (g.run()) {
		float dt = g.getFrameDeltaTime();
		p.onTick(dt);
	}

	return 0;
}


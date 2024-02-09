#include <nova-cpp/game.h>
#include "pong.h"

int main() {
	nova::Game g;
	g.loadResources("assets/resources.json");
	g.setActiveScene("Play");

	Pong p = Pong(g);

	while (g.run()) {
		float dt = g.getFrameDeltaTime();
		p.onTick(dt);
	}

	return 0;
}


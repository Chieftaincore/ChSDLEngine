#include <iostream>
#include <SDL.h>
#include "../Engine/Game.h"
#include "../Engine/Core/Render/CoreRenderGL.h"

int SDLGame();
int OpenGLrenderer();


int main(int argc, char* argv[]) {

	return OpenGLrenderer();
}

int SDLGame() {

	Game game;

	if (game.Init("chieftaincore's SDL Engine", 1280, 960) == false)
		return -1;

	game.Run();
	return 0;
}

int OpenGLrenderer() {

	CoreRenderGL GL;

	if (GL.Init(1280, 960) == false) {
		return -1;
	}

	GL.Render();
	return 0;
}


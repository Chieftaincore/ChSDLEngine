#pragma once

#include <SDL.h>

#include "Shader.h"
#include <SDL_opengl.h>

#include <gl/GL.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <stdio.h>
#include <stdlib.h>

#include <iostream>



class CoreRenderGL {
	
public:
	int Init(int width, int height);
	void Shutdown();

	void InputProcess();
	void Update(float dTime);
	void Render(float dtime, int);
	int Run();

private:
	bool IsRunning = true;
	bool IsPaused = false;

	void Mouse_Callback(SDL_Window* window, double positionX, double positionY);


	SDL_Window* Window;
	SDL_GLContext Context;

};
#include "CoreRenderGL.h"

/*OpenGL test ground.once its ready.
this Rendering codes and classes will get implemented with rest of the code
then probably all of the code will need refactoring and an Object Manager with new AssetClasses so it will be better suited for making games.
*/

using namespace std;

constexpr int CORE_TARGET_FPS = 60;
constexpr int FRAME_DELAY = 1000 / CORE_TARGET_FPS;

unsigned int VBOs[2], VAOs[2];
unsigned int shaderProgram, shader2Program;

int Roulette = 0;

//vec4(0.75f,0.5f,0.3f,1.0f);

const char* shadGLSL = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
" gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragGoldenGLSL = "#version 330 core\n"
"out vec4 outcolor;\n"
"uniform vec4 deColor;\n"
"void main()\n"
"{\n"
"outcolor = deColor;\n"
"}\0";

const char* fragRedGLSL = "#version 330 core\n"
"out vec4 outcolor;\n"
"uniform vec4 deColor;\n"
"void main()\n"
"{\n"
"outcolor = deColor;\n"
"}\0";

const char* fragverGLSL = "#version 330 core\n"
"layout(location = 0) in vec3 aPos;\n"
"layout(location = 1) in vec3 aColor;\n"
"out vec3 outColor;"

"void main(){\n"
"gl_Position = vec4(aPos, 1.0f);\n"
"outColor = aColor;"
"}";

const char* fragverColorGLSL = "#version 330 core\n"
"out vec4 frcolor;\n"
"in vec3 ourColor;\n"
"void main(){\n"
"frcolor = ourColor;\n"
"}";

int CoreRenderGL::Init(int width, int height) {

	int result = SDL_Init(SDL_INIT_VIDEO);

	if (result < 0) {

		cerr << "[ERROR][SDL] Something Went wrong ond SDL video Initilazation : " << SDL_GetError() << endl;

		Shutdown();
	}

	cout << "[SDL] SDL_Initiliazed" << endl;

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;

    Window = SDL_CreateWindow("OpenGL SDL Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, flags);

	if (!Window) {
		
		cerr << "[ERROR][SDL] Something went wrong on SDL_CreateWindow : " << SDL_GetError() << endl;
		Shutdown();
	}

	cout << "[SDL] Window Created" << endl;

	Context = SDL_GL_CreateContext(Window);

	if (Context == NULL) {
		cerr << "[ERROR][SDL_GL] Something went wrong on SDL_GL_CreateContext : " << SDL_GetError() << endl;
		Shutdown();
	}

	cout << "[SDL_GL] Context Created" << endl;

	SDL_GL_MakeCurrent(Window, Context);


	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {

		cerr << "[ERROR][GLAD] Error on initilazing gladLoadGLLoader" << endl;
		Shutdown();
	}

	GLint returnofgl;
	char infoLog[512];

	unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShader, 1, &shadGLSL, NULL);
	glCompileShader(vertexShader);

	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShader, 1, &fragGoldenGLSL, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &returnofgl);

	if (!returnofgl)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "[ERROR][OpenGL] FRAGMENT SHADER ERROR : \n" << infoLog << std::endl;
	}

	shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &returnofgl);

	if (!returnofgl) {
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);

		cerr << "[ERROR][OpenGL] Something went rong on glLinkProgram : \n" << infoLog << endl;
	}

	glUseProgram(shaderProgram);

	unsigned int fragment2Shader;
	fragment2Shader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragment2Shader, 1, &fragRedGLSL, NULL);
	glCompileShader(fragment2Shader);

	shader2Program = glCreateProgram();

	glAttachShader(shader2Program, vertexShader);
	glAttachShader(shader2Program, fragment2Shader);
	glLinkProgram(shader2Program);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	glDeleteShader(fragment2Shader);

	GLfloat firsttrgVerticies[] = {
		-1.0f,-0.5f,0.0f,
		-0.0f,-0.5f,0.0f,
		-0.5f,0.5f,0.0f,
	};

	GLfloat secondtrgVerticies[] = {
		0.0f,0.5f,0.0f,
		1.0f,0.5f,0.0f,
		0.5f,-0.5f,0.0f
	};

	glGenVertexArrays(2, VAOs);
	glGenBuffers(2, VBOs);

	//first triangle
	glBindVertexArray(VAOs[0]);

	glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(firsttrgVerticies), firsttrgVerticies, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//second triangle
	glBindVertexArray(VAOs[1]);

	glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(secondtrgVerticies), secondtrgVerticies, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
	glEnableVertexAttribArray(0);


	//glBindVertexArray(0);

	Run();

	return 0;
}

int CoreRenderGL::Run() {

	Uint64 now = SDL_GetPerformanceCounter();
	Uint64 _Freq = SDL_GetPerformanceFrequency();

	Uint32 _FPSTimer = SDL_GetTicks();
	int _FPSCount = 0;

	while (IsRunning) {

		Uint64 elNow = SDL_GetPerformanceCounter();
		float dTime = static_cast<float> (elNow - now) / _Freq;
		now = elNow;

		Uint32 frameStart = SDL_GetTicks();
		_FPSCount++;

		InputProcess();
		Update(dTime);
		Render(dTime);

		Uint32 elapsed = SDL_GetTicks() - frameStart;

		if (elapsed < FRAME_DELAY) {
			SDL_Delay(FRAME_DELAY - elapsed);
		}

		if (SDL_GetTicks() - _FPSTimer > 1000) {

			cout << "[FPS Timer] FPS :" << _FPSCount << endl;

			_FPSCount = 0;
			_FPSTimer += 1000;
		}
	}
	
	glDeleteVertexArrays(2, VAOs);
	glDeleteBuffers(2, VBOs);
	glDeleteProgram(shaderProgram);
	glDeleteProgram(shader2Program);

	return 0;
}

//ENG for tests | updates game behaviour
void CoreRenderGL::Update(float DeltaTime) {
	
}


void CoreRenderGL::InputProcess() {

	SDL_Event event;

	while (SDL_PollEvent(&event)) {

		switch (event.type) {

		case SDL_QUIT:
			cout << "[EVENT] QUIT EVENT" << endl;

			IsRunning = false;
			Shutdown();
			break;
		}
	}
}


void CoreRenderGL::Render(float deltatime) {

	//Background
	glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgram);
	glBindVertexArray(VAOs[0]);

	float timevalue = (sin(SDL_GetTicks() / 1000.f));

	float ColorValue1 = static_cast<float>(timevalue / 3.0f + 0.5f);
	int VertexColorLoc1 = glGetUniformLocation(shaderProgram, "deColor");

	glUniform4f(VertexColorLoc1, ColorValue1, ColorValue1 / 2, 0.1f, 1.0f);

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glUseProgram(shader2Program);
	glBindVertexArray(VAOs[1]);

	float ColorValue2 = static_cast<float>(timevalue / 2.0f + 0.5f);

	int VertexColorLoc2 = glGetUniformLocation(shader2Program, "deColor");
	glUniform4f(VertexColorLoc2, ColorValue2, 0.1f, 0.1f, 1.0f);


	glDrawArrays(GL_TRIANGLES, 0, 3);
	//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	//ENG Check the Window size and change the viewport 
	//Note to self code needs to put to somewhere else in the future.
	int w, h;
	SDL_GetWindowSize(Window, &w, &h);
	glViewport(0,0, w, h);

	//Update the window (Double Buffer)
	SDL_GL_SwapWindow(Window);
}

void CoreRenderGL::Shutdown() {
	
	SDL_VideoQuit();

	SDL_Quit();

	exit(0);
}

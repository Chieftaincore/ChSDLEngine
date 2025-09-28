#include "CoreRenderGL.h"

/*OpenGL test ground.once its ready.
this Rendering codes and classes will get implemented with rest of the code
then probably all of the code will need refactoring and an Object Manager with new AssetClasses so it will be better suited for making games.
*/

using namespace std;

constexpr int CORE_TARGET_FPS = 59;
constexpr int FRAME_DELAY = 1000 / CORE_TARGET_FPS;

unsigned int VBO, VAO, EBO;
unsigned int shaderProgram;

int Roulette = 0;

const char* shadGLSL = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
" gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragGLSL = "#version 330 core\n"
"out vec4 outcolor;\n"
"void main()\n"
"{\n"
"outcolor = vec4(0.75f,0.5f,0.3f,1.0f);\n"
"}\0";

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

	glShaderSource(fragmentShader, 1, &fragGLSL, NULL);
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

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	GLfloat Vertices[] = {
		-1.0f,0.5f,0.0f,
		-0.5f,0.5f,0.0f,
		-0.75f,-0.5f,0.0f,

		0.5f,-0.5f,0.0f,
		1.0f,-0.5f,0.0f,
		0.75f,0.5f,0.0f
	};

	unsigned Indicies[]{
	0, 1, 2,
	3, 4, 5
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertices), Vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(Indicies), Indicies, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	glBindVertexArray(0);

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
		Render();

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
	
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderProgram);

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


void CoreRenderGL::Render() {

	//Background
	glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgram);
	glBindVertexArray(VAO);

	//glDrawArrays(GL_TRIANGLES, 0, 3);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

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

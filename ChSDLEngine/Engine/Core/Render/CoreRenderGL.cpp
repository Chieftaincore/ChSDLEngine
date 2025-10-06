#include "CoreRenderGL.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
/*OpenGL test ground.once its ready.
this Rendering codes and classes will get implemented with rest of the code
then probably all of the code will need refactoring and an Object Manager with new AssetClasses so it will be better suited for making games.
*/

using namespace std;

constexpr int CORE_TARGET_FPS = 60;
constexpr int FRAME_DELAY = 1000 / CORE_TARGET_FPS;

unsigned int Texture1, Texture2, Texture3;

//Camera
glm::vec3 CameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 CameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 CameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 CameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);

float lastX = 400, lastY = 300;
float CameraSpeed = 1.2f;
int directionX = 0;
int directionZ = 0;

bool MouseFirst = true;
bool MouseMotion = false;

float Yaw = -90.0f;
float Pitch = 0.0f;
float FOV = 60.0f;

float mouseSensitivity = 0.5f;
float MouseRelayX = 0;
float MouseRelayY = 0;
//

glm::vec3 placeholderCubes[] = {

	glm::vec3(-4.0f, 0.0f, -3.0f),
	glm::vec3(2.0f, -0.8f, -3.0f),
	glm::vec3(-2.9f, 1.7f, -3.0f),
	glm::vec3(2.5f, -2.0f, -2.0f),
	glm::vec3(-1.0f, -1.0f, -2.0f),
	glm::vec3(2.0f, 1.0f, -2.2f),
	glm::vec3(3.0f, -2.0f, 3.0f),
	glm::vec3(3.0f, -1.0f, 4.0f),
	glm::vec3(-3.0f, 2.0f, 1.0f),
};

unsigned int VBO1, VAO1;

unsigned int VBO2, VAO2;

Shader* Shader1;
Shader* Shader2;

int CoreRenderGL::Init(int width, int height) {

	int result = SDL_Init(SDL_INIT_VIDEO);

	if (result < 0) {

		cerr << "[ERROR][SDL] Something Went wrong ond SDL video Initilazation : " << SDL_GetError() << endl;

		Shutdown();
	}

	cout << "[SDL] SDL_Initiliazed" << endl;

	SDL_SetRelativeMouseMode(SDL_TRUE);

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

	cout << "*[GLAD] Hardware that getting used : " << (const char*)glGetString(GL_RENDERER) << endl;

	Shader1 = new Shader("Engine/Core/Render/GLSL/3DvertexShader.glsl", "Engine/Core/Render/GLSL/Transformation2TextureFragment.glsl");
	Shader2 = new Shader("Engine/Core/Render/GLSL/3DvertexShader.glsl", "Engine/Core/Render/GLSL/Transformation2TextureFragment.glsl");

	GLfloat Vertices[] = {
		// position		 // texture coords
		-0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f, 1.0f, 1.0f,
		 0.5f,  0.5f, -0.5f, 1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 0.0f,

		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
		-0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

		-0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		-0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
		-0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

		-0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 1.0f,

		-0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		-0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
		-0.5f, 0.5f, -0.5f, 0.0f, 1.0f
	};

	glGenVertexArrays(1, &VAO1);
	glGenBuffers(1, &VBO1);

	glBindVertexArray(VAO1);

	glBindBuffer(GL_ARRAY_BUFFER, VBO1);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertices), Vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glGenVertexArrays(1, &VAO2);
	glGenBuffers(1, &VBO2);

	glBindVertexArray(VAO2);

	glBindBuffer(GL_ARRAY_BUFFER, VBO2);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertices), Vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	int t_width, t_height, nrChannels;

	glActiveTexture(GL_TEXTURE0);
	glGenTextures(1, &Texture1);
	glBindTexture(GL_TEXTURE_2D, Texture1);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	stbi_set_flip_vertically_on_load_thread(true);

	unsigned char *data = stbi_load("Assets/Images/tealtxt.jpg", &t_width, &t_height, &nrChannels, 0);

	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, t_width, t_height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cerr << "[ERROR][STB_IMAGE] error on Image loaging stbi_load" << endl;
	}
	stbi_image_free(data);

	glActiveTexture(GL_TEXTURE1);
	glGenTextures(1, &Texture2);
	glBindTexture(GL_TEXTURE_2D, Texture2);
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	data = stbi_load("Assets/Images/Chieftain.jpg", &t_width, &t_height, &nrChannels, 0);

	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, t_width, t_height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cerr << "[ERROR][STB_IMAGE] error on Image loaging stbi_load" << endl;
	}

	stbi_image_free(data);

	glActiveTexture(GL_TEXTURE2);
	glGenTextures(1, &Texture3);
	glBindTexture(GL_TEXTURE_2D, Texture3);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	data = stbi_load("Assets/Images/test.jpg", &t_width, &t_height, &nrChannels, 0);

	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, t_width, t_height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cerr << "[ERROR][STB_IMAGE] error on Image loaging stbi_load" << endl;
	}
	stbi_image_free(data);

	Shader1->Use();
	Shader1->SetInt("texture1", 0);
	Shader1->SetInt("texture2", 1);

	Shader2->Use();
	Shader2->SetInt("texture2", 0);
	Shader2->SetInt("texture1", 2);

	glEnable(GL_DEPTH_TEST);
	Run();

	return 0;
}

int CoreRenderGL::Run() {

	Uint64 now = SDL_GetPerformanceCounter();
	Uint64 _Freq = SDL_GetPerformanceFrequency();

	Uint32 _FPSTimer = SDL_GetTicks();
	int _FPSCount = 0;
	int lil = 1;

	while (IsRunning) {

		Uint64 elNow = SDL_GetPerformanceCounter();
		float dTime = static_cast<float> (elNow - now) / _Freq;
		now = elNow;

		Uint32 frameStart = SDL_GetTicks();
		_FPSCount++;

		InputProcess();

		Mouse_Callback(Window, MouseRelayX, MouseRelayY);
		Update(dTime);
		Render(dTime, lil);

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
	
	glDeleteVertexArrays(1, &VAO1);
	glDeleteBuffers(1, &VBO1);

	glDeleteVertexArrays(1, &VAO2);
	glDeleteBuffers(1, &VBO2);

	return 0;
}

//ENG for tests | updates game behaviour
void CoreRenderGL::Update(float DeltaTime) {
	
	if (!IsPaused) {

	GLfloat CameraMovementSpeed = CameraSpeed * DeltaTime;

	if(directionX != 0)
		CameraPos += directionX * CameraMovementSpeed * glm::normalize(glm::cross(CameraFront, CameraUp));

	if (directionZ != 0)
		CameraPos += directionZ * CameraMovementSpeed * CameraFront;
	}

}

void CoreRenderGL::InputProcess() {

	SDL_Event event;

	SDL_bool MouseMode = SDL_GetRelativeMouseMode();

	while (SDL_PollEvent(&event)) {

		switch (event.type) {

		case SDL_KEYDOWN:

			switch (event.key.keysym.sym) {

			case SDLK_ESCAPE:
				cout << "[EVENT] ESCAPE Pause" << endl;

				if (MouseMode == SDL_TRUE) {
					MouseMode = SDL_FALSE;
				}
				else {
					MouseMode = SDL_TRUE;
				}

				SDL_SetRelativeMouseMode(MouseMode);

				IsPaused = !IsPaused;
				break;
			}
		break;
		
		case SDL_QUIT:
			cout << "[EVENT] QUIT EVENT" << endl;

			IsRunning = false;
			Shutdown();
			break;

		case SDL_MOUSEMOTION:
			MouseMotion = true;

			if (!MouseFirst) {
				MouseRelayX = event.motion.xrel;
				MouseRelayY = -event.motion.yrel;
			}
			else {
				MouseFirst = false;
				MouseRelayX = 0;
				MouseRelayY = 0;
			}

			break;
	
		}

		directionX = 0;
		directionZ = 0;

		const Uint8* keys = SDL_GetKeyboardState(nullptr);

		if (keys[SDL_SCANCODE_W]) {
			directionZ = 1;
		}
		else
		{
			if (keys[SDL_SCANCODE_S]) {
				directionZ = -1;
			}
		}

		if (keys[SDL_SCANCODE_D]) {
			directionX = 1;

		}
		else {
			if (keys[SDL_SCANCODE_A]) {
				directionX = -1;
			}
		}

	}
}

void CoreRenderGL::Mouse_Callback(SDL_Window* window, double Xrelay, double Yrelay) {

	if (MouseMotion && !IsPaused) {
		MouseMotion = false;
		Yaw += Xrelay * mouseSensitivity;
		Pitch += Yrelay * mouseSensitivity;

		if (Pitch > 89.0f)
			Pitch = 89.0f;

		if (Pitch < -89.0f)
			Pitch = -89.0f;

		glm::vec3 front;
		front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		front.y = sin(glm::radians(Pitch));
		front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		CameraFront = glm::normalize(front);
	
	}
}


void CoreRenderGL::Render(float deltatime, int littlebudy) {

	//ENG Check the Window size and change the viewport 
	//Note to self code needs to put to somewhere else in the future.
	int w, h;
	SDL_GetWindowSize(Window, &w, &h);

	if (!IsPaused) {

	//Background
	glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	Shader1->Use();
	float timevalue = ((SDL_GetTicks() / 1000.f));
	float sinTime = sin(timevalue);

	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::vec3 CameraDirection = glm::normalize(CameraPos - CameraTarget);

	const GLfloat yaricap = 6.0f;

	glm::mat4 model = glm::mat4(1.0f);
	glm::mat4 view;
	glm::mat4 projection = glm::mat4(1.0f);

	view = glm::lookAt(CameraPos, CameraPos + CameraFront, CameraUp);


	model = glm::rotate(model, sinTime * 2.0f , glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, 1.0f));
	projection = glm::perspective(glm::radians(90.0f), (float)w / (float)h, 0.1f, 100.0f);

	unsigned int modelLoc = glGetUniformLocation(Shader1->ProgramID, "model");
	unsigned int viewLoc = glGetUniformLocation(Shader1->ProgramID, "view");

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

	Shader1->SetMat4("projection", projection);

	glBindVertexArray(VAO1);
	glDrawArrays(GL_TRIANGLES, 0, 36);

	Shader2->Use();
	Shader2->SetMat4("projection", projection);

	glm::mat4 model2;
    modelLoc = glGetUniformLocation(Shader2->ProgramID, "model");
	viewLoc = glGetUniformLocation(Shader2->ProgramID, "view");

	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

	for (int i = 0; i < 9; i++) {

		model2 = glm::mat4(1.0f);
		model2 = glm::translate(model2, placeholderCubes[i]);
		float angle = 20.0f * i;
		model2 = glm::rotate(model2, glm::radians(angle),
			glm::vec3(1.0f, 0.3f, 0.5f));

		Shader2->SetMat4("model", model2);

		glBindVertexArray(VAO2);
		glDrawArrays(GL_TRIANGLES, 0, 36);
	}

	glViewport(0,0, w, h);

	//Update the window (Double Buffer)
	SDL_GL_SwapWindow(Window);
	}

}

void CoreRenderGL::Shutdown() {
	
	SDL_VideoQuit();

	SDL_Quit();

	exit(0);
}

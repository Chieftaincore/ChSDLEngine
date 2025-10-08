#include "Shader.h";

using std::string;
using std::cout;
using std::cerr;
using std::endl;

Shader::Shader(const char* vertexPath, const char* fragPath) {

	string VertexCode;
	string FragmentCode;

	std::ifstream vShadFile;
	std::ifstream fShadFile;

	vShadFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShadFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try {
		vShadFile.open(vertexPath);
		fShadFile.open(fragPath);

		std::stringstream vShaderStream, fShaderStream;
	
		vShaderStream << vShadFile.rdbuf();
		fShaderStream << fShadFile.rdbuf();

		vShadFile.close();
		fShadFile.close();

		VertexCode = vShaderStream.str();
		FragmentCode = fShaderStream.str();
	}
	catch(std::ifstream::failure e)
	{
		std::cerr << "[ERROR][READ](SHADER object const) Failure to read the File ERROR_CODE :" << e.code() << endl;
	}

	const char* vShaderCode = VertexCode.c_str();
	const char* fShaderCode = FragmentCode.c_str();

	unsigned int vertex, fragment;
	int success;
	
	vertex = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);

	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);

	if (!success) {

		char infolog[512];

		glGetShaderInfoLog(vertex, 512, NULL, infolog);
		std::cerr << "[ERROR][GL][GLAD] (Vertex) glGetShaderiv() " << glGetError()
			<< "[INFOLOG][GL] : " << infolog << endl;
	};

	fragment = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragment, 1, &fShaderCode, NULL);
	glCompileShader(fragment);

	glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);

	if (!success) {

		char infolog[512];

		glGetShaderInfoLog(fragment, 512, NULL, infolog);
		std::cerr << "[ERROR][GL][GLAD] (Fragment) glGetShaderiv() " << glGetError() << "\n"
			<< "[INFOLOG][GL] : " << infolog << endl;
	};

	ProgramID = glCreateProgram();

	glAttachShader(ProgramID, vertex);
	glAttachShader(ProgramID, fragment);

	glLinkProgram(ProgramID);

	glGetProgramiv(ProgramID, GL_COMPILE_STATUS , &success);

	if (!success) {

		char infolog[512];

		glGetProgramInfoLog(ProgramID, 512, NULL, infolog);
		std::cerr << "[ERROR][GL][GLAD] (GL_Program) glGetShaderiv() : " << glGetError() << "\n"
			<< "[INFOLOG][GL] : " << infolog << endl;
	};


	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void Shader::Use() {
	glUseProgram(ProgramID);
}

void Shader::SetBool(const std::string& name, bool value) const
{
	glUniform1i(glGetUniformLocation(ProgramID, name.c_str()), (int)value);
}
void Shader::SetInt(const std::string& name, int value) const
{
	glUniform1i(glGetUniformLocation(ProgramID, name.c_str()), value);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const
{
	glUniform3fv(glGetUniformLocation(ProgramID, name.c_str()), 1, &value[0]);
}

void Shader::SetMat4(const std::string& name, glm::mat4 value) const {
	glUniformMatrix4fv(glGetUniformLocation(ProgramID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetFloat(const std::string& name, float value) const
{	
	glUniform1f(glGetUniformLocation(ProgramID, name.c_str()), value);
}


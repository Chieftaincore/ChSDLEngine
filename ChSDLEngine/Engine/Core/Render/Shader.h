#ifndef SHADER_H
#define SHADER_H
#pragma once

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <iostream>

class Shader {

public:
	unsigned int ProgramID;

	Shader(const char* vertexPath, const char* fragmentPath);

	void Use();

	void SetBool(const std::string &name, bool Value) const;
	void SetInt(const std::string &name, int Value) const;
	void SetFloat(const std::string &name, float Value) const;
	void SetMat4(const std::string& name, glm::mat4) const;
	void SetVec3(const std::string& name, const glm::vec3& value) const;
};


#endif
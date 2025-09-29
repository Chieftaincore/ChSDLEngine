#ifndef SHADER_H
#define SHADER_H
#pragma once

#include <glad/glad.h>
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
	void SetFLoat(const std::string &name, float Value) const;
};


#endif
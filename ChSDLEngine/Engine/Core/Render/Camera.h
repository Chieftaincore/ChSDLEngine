#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

//Default Camera Values
const float dSENSITIVITY = 0.5f;
const float dYAW = -90.0f;
const float dPITCH = 0.0f;
const float dSPEED = 1.5f;
const float dFOV = 50.0f;

class Camera
{
public:
	glm::vec3 Position;
	glm::vec3 Front;
	glm::vec3 Up;
	glm::vec3 Right;
	glm::vec3 GlobalUp;

	float Yaw;
	float Pitch;

	float MovementSpeed;
	float MouseSensitivity;

	bool MouseFirst = true;
	bool MouseMotion = false;


	Camera(glm::vec3 VectorPosition = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = dYAW, float pitch = dPITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(dSPEED), MouseSensitivity(dSENSITIVITY)
	{
		Position = VectorPosition;
		Up = up;
		GlobalUp = up;

		Yaw = yaw;
		Pitch = pitch;
		
		UpdateCameraVectors();
	}

	glm::mat4 GetViewMatrix()
	{
		return glm::lookAt(Position, Position + Front, Up);
	}

	void MoveCamera(short directionX, short directionZ, float DeltaTime) {

		float Velocity = MovementSpeed * DeltaTime;

		if (directionX != 0)
			Position += directionX * Velocity * glm::normalize(glm::cross(Front, Up));

		if (directionZ != 0)
			Position += directionZ * Velocity * Front;
	}

	void ProcessMouseMovement(double relayX, double relayY, bool PitchConstrain) {

		Yaw += relayX * MouseSensitivity;
		Pitch += relayY * MouseSensitivity;

		if (PitchConstrain) {
			if (Pitch > 89.0f)
				Pitch = 89.0f;

			if (Pitch < -89.0f)
				Pitch = -89.0f;
		}
	
		UpdateCameraVectors();
	}


private:

	void UpdateCameraVectors() {

		glm::vec3 front;
		front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		front.y = sin(glm::radians(Pitch));
		front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
		Front = glm::normalize(front);

		Right = glm::normalize(glm::cross(Front, GlobalUp));
		Up = glm::normalize(glm::cross(Right, Front));
	}

};

#endif
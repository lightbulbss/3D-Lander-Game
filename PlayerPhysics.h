#pragma once

#include "Shape.h"
#include "ParticleEmitter.h"

#include <stdlib.h>     // sleep function

class Emitter;

class PlayerPhysics : public Shape {
public:
	PlayerPhysics(glm::vec3 p)
	{
		pos = p;
		rot += 180;
	}

	void draw()
	{
		// equilateral triangle 
		glm::vec3 topPos, bLeftPos, bRightPos;
		topPos.y -= triangleRadius;
		bLeftPos.y += triangleRadius / 2;
		bLeftPos.x -= (triangleRadius * sqrt(3)) / 2;
		bRightPos.y += triangleRadius / 2;
		bRightPos.x += (triangleRadius * sqrt(3)) / 2;

		ofPushMatrix();
		ofMultMatrix(getMatrix());
		ofSetColor(ofColor::red);
		ofDrawTriangle(topPos, bLeftPos, bRightPos);
		ofPopMatrix();
		ofSetColor(ofColor::white);


		if (playerParticleEmitter != nullptr)
			playerParticleEmitter->draw();

	}

	
	void integrate()
	{
		// init current framerate (or you can use ofGetLastFrameTime())

		float framerate = ofGetFrameRate();
		if (framerate == 0)
			framerate = 1;
		float dt = 1.0 / framerate;

		// linear motion
		//
		glm::vec3 accel = acceleration;
		accel += (force * 1.0 / mass);
		velocity += accel * dt;
		velocity *= damping;
		pos += (velocity * dt);

		// angular motion
		//
		float a = angularAcceleration;;
		a += (angularForce * 1.0 / mass);
		angularVelocity += a * dt;
		angularVelocity *= damping;
		rot += (angularVelocity * dt);
	}

	// Get heading vector by using a matrix rotation 

	glm::vec3 heading(glm::vec3 initialHeading)
	{
		glm::mat4 Mrot = glm::rotate(glm::mat4(1.0), glm::radians(rot), glm::vec3(0, 1, 0));
		glm::vec3 h = Mrot * glm::vec4(initialHeading, 1);
		return glm::normalize(h);
	}


	ParticleEmitter* playerParticleEmitter = nullptr;
	

	// Physics Data
	glm::vec3 velocity = glm::vec3(0, 0, 0);
	glm::vec3 acceleration = glm::vec3(0, 0, 0);
	glm::vec3 force = glm::vec3(0, 0, 0);
	float mass = 1.0;
	float damping = 0.99;
	float angularForce = 0;
	float angularVelocity = 0.0;
	float angularAcceleration = 0.0;
	bool bThrust = false;
	float prevDist = 0;



	float playerRadius = 0;
	float triangleRadius = 35;
	float attackStartTime = 0; // in ms
	bool haveImage;
	bool drawable = true;

	float nEnergy;		// player health

};
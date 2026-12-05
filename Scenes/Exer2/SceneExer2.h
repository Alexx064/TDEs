#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"
#include <vector>

struct StackCube
{
	glm::vec3 color;
	float y;
	float targetY;
};

class SceneExer2 : public CSceneBase
{
public:
	SceneExer2();
	~SceneExer2();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
	static const int NUM_STACKS = 5;
	static const int MAX_STACK_HEIGHT = 10;

	void SpawnCube();
	bool AllStacksFull() const;
	void ResetSimulation();

	CCamera* pCamera;
	CGridAxis* pGridAxis;
	CShader* pShader;
	CTimer* pTimer;
	CText* pText;

	CPrimitives cube;

	std::vector<StackCube> stacks[NUM_STACKS];
	float fSpawnTimer;
};

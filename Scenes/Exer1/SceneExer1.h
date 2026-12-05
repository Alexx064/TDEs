#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"

class SceneExer1 : public CSceneBase
{
public:
	SceneExer1();
	~SceneExer1();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

	// Funcao para desenhar uma arvore com posicao e escala (x, y, z)
	void DrawTree(glm::vec3 pos, glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f));

private:
	void DrawSnowman(glm::vec3 pos, float swayAngleDeg);

	CCamera* pCamera;
	CGridAxis* pGridAxis;
	CShader* pShader;
	CTimer* pTimer;
	CText* pText;

	// Primitivas basicas
	CPrimitives plane;
	CPrimitives sphere;
	CPrimitives cylinder;
	CPrimitives cone;

	float fElapsedTime;
};

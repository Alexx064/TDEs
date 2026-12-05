#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"
#include <vector>

class SceneExer3 : public CSceneBase
{
public:
	SceneExer3();
	~SceneExer3();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
	void BuildHouseMesh();
	void BuildGroundMesh();

	CCamera* pCamera;
	CShader* pShader;
	CTextures* pTextures;
	CTimer* pTimer;
	CText* pText;

	CPrimitives cube;

	unsigned int houseVAO, houseVBO;
	int houseVertexCount;

	unsigned int groundVAO, groundVBO;
};

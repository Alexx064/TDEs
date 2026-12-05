#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include <string>
#include <vector>

class SceneExer4 : public CSceneBase
{
public:
	SceneExer4();
	~SceneExer4();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
	bool LoadCasaFromTxt(const std::string& filename);
	void BuildGroundMesh();

	CCamera* pCamera;
	CGridAxis* pGridAxis;
	CShader* pShader;
	CTextures* pTextures;
	CTimer* pTimer;
	CText* pText;

	unsigned int casaVAO, casaVBO;
	int casaVertexCount;

	unsigned int groundVAO, groundVBO;
};

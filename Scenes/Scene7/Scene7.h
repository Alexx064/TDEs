#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CAsset.h"
#include "Engine/CPrimitives.h"



class Scene7 : public CSceneBase
{
public:
		Scene7();
		~Scene7();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		void ShowGUI();
private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;			

	// Texto
	CText* pText;			

	// Terreno
	CAsset* pScene;

	// Cube
	CAsset* pCube;

	// Pyramid
	CAsset* pPyramid;

	// House
	CAsset* pHouse;

	// Ativa a GUI
	bool bActiveGUI;

	// Quantidade de reflexão ambiente dos objetos
	float ambientStrength;

	// Posição da fonte de luz
	glm::vec3 lightPos;

	// Lâmpada
	CPrimitives pLamp;
	float speed;

	// Brilho do reflexo especular
	float Shininess;

	// Cor da luz
	glm::vec3 LightColor;

	// Cor do asset
	float Alpha;

	// Grass
	CAsset* pGrass;

	// Fog parameters
	glm::vec4 FogColor;
	float FogDensity;
	int FogMode; 
	float FogStart;
	float FogEnd;
	bool FogEnabled;
};


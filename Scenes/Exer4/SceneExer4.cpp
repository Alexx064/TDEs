#include "SceneExer4.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

SceneExer4::SceneExer4()
{
	pCamera = new CCamera(glm::vec3(-16.0f, 7.5f, 22.0f));
	pCamera->MovementSpeed = SPEED;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Textured", "Scenes/Scene0/Textured.vert", "Scenes/Scene0/Textured.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");

	pGridAxis = new CGridAxis(50.0f);

	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Exer4/CasaTex.jpg");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Textures/grass.bmp");

	casaVAO = casaVBO = 0;
	casaVertexCount = 0;
	groundVAO = groundVBO = 0;

	BuildGroundMesh();
	LoadCasaFromTxt("Scenes/Exer4/Casa.txt");
}

SceneExer4::~SceneExer4()
{
	if (casaVAO) glDeleteVertexArrays(1, &casaVAO);
	if (casaVBO) glDeleteBuffers(1, &casaVBO);
	if (groundVAO) glDeleteVertexArrays(1, &groundVAO);
	if (groundVBO) glDeleteBuffers(1, &groundVBO);

	delete pCamera;
	delete pGridAxis;
	delete pShader;
	delete pTextures;
	delete pTimer;
	delete pText;
}

bool SceneExer4::LoadCasaFromTxt(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		std::cerr << "Erro ao abrir arquivo: " << filename << std::endl;
		return false;
	}

	std::vector<float> vertices;
	std::string line;
	float x, y, z, u, v;
	std::vector<float> values;

	while (std::getline(file, line))
	{
		std::replace(line.begin(), line.end(), ',', ' ');
		std::stringstream ss(line);
		float val;
		while (ss >> val)
		{
			values.push_back(val);
		}
	}
	file.close();

	// Cada vertice possui 5 floats: x, y, z, u, v
	size_t count = values.size() / 5;
	vertices.reserve(count * 5);
	for (size_t i = 0; i < count; ++i)
	{
		x = values[i * 5 + 0];
		y = values[i * 5 + 1];
		z = values[i * 5 + 2];
		u = values[i * 5 + 3];
		v = values[i * 5 + 4];

		vertices.push_back(x);
		vertices.push_back(y);
		vertices.push_back(z);
		vertices.push_back(u);
		vertices.push_back(v);
	}

	casaVertexCount = static_cast<int>(count);
	std::cout << "Casa.txt carregado: " << casaVertexCount << " vertices (" << (casaVertexCount / 3) << " triangulos)" << std::endl;

	glGenVertexArrays(1, &casaVAO);
	glGenBuffers(1, &casaVBO);

	glBindVertexArray(casaVAO);
	glBindBuffer(GL_ARRAY_BUFFER, casaVBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
	return true;
}

void SceneExer4::BuildGroundMesh()
{
	float s = 60.0f;
	float y = -0.02f;
	float groundVerts[] = {
		-s, y,  s,  0.0f, 0.0f,
		 s, y,  s,  1.0f, 0.0f,
		 s, y, -s,  1.0f, 1.0f,

		-s, y,  s,  0.0f, 0.0f,
		 s, y, -s,  1.0f, 1.0f,
		-s, y, -s,  0.0f, 1.0f
	};

	glGenVertexArrays(1, &groundVAO);
	glGenBuffers(1, &groundVBO);

	glBindVertexArray(groundVAO);
	glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(groundVerts), groundVerts, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void SceneExer4::DrawScene(float deltaTime)
{
	pTimer->Update();

	glDisable(GL_CULL_FACE);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	// Eixos 3D
	pShader->Use("Axis");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pGridAxis->DrawAxis();

	// Desenha o chao de grama
	pShader->Use("Textured");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetMat4("model", model);
	pShader->SetFloat("fTileS", 16.0f);
	pShader->SetFloat("fTileT", 16.0f);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetInt("Texture0", 0);

	glBindVertexArray(groundVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);

	// Desenha a casa carregada de Casa.txt com CasaTex.jpg
	if (casaVertexCount > 0)
	{
		pShader->SetFloat("fTileS", 1.0f);
		pShader->SetFloat("fTileT", 1.0f);
		pTextures->ApplyTexture(0);

		glBindVertexArray(casaVAO);
		glDrawArrays(GL_TRIANGLES, 0, casaVertexCount);
		glBindVertexArray(0);
	}

	// HUD
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));
	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 0.0f);

	pText->RenderText(std::format("Exercicio 4 - Loader Casa.txt ({0} vertices / {1} triangulos)", casaVertexCount, casaVertexCount / 3),
		5.0f, static_cast<float>(SCR_HEIGHT) - 30.0f, 0.35f);
	pText->RenderText(std::format("CamPosition x: {0:.2f}  y: {1:.2f}  z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z),
		5.0f, 35.0f, 0.3f);
	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f),
		5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void SceneExer4::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	if (input.IsKeyPressed(GLFW_KEY_W)) pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S)) pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A)) pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D)) pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E)) pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q)) pCamera->ProcessKeyboard(DOWN, deltaTime);

	pCamera->MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;

	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);

	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
		pCamera->ProcessMouseScroll(scrollOffset);
}

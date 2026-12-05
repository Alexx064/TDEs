#include "SceneExer3.h"

namespace
{
	void PushVertex(std::vector<float>& verts, glm::vec3 p, float u, float v)
	{
		verts.push_back(p.x);
		verts.push_back(p.y);
		verts.push_back(p.z);
		verts.push_back(u);
		verts.push_back(v);
	}

	// Adiciona um quad (bl, br, tr, tl) com coordenadas de textura (u0..u1, v0..v1)
	void AddQuad(std::vector<float>& verts,
		glm::vec3 bl, glm::vec3 br, glm::vec3 tr, glm::vec3 tl,
		float u0, float v0, float u1, float v1)
	{
		PushVertex(verts, bl, u0, v0);
		PushVertex(verts, br, u1, v0);
		PushVertex(verts, tr, u1, v1);

		PushVertex(verts, bl, u0, v0);
		PushVertex(verts, tr, u1, v1);
		PushVertex(verts, tl, u0, v1);
	}

	void AddTriangle(std::vector<float>& verts,
		glm::vec3 a, float ua, float va,
		glm::vec3 b, float ub, float vb,
		glm::vec3 c, float uc, float vc)
	{
		PushVertex(verts, a, ua, va);
		PushVertex(verts, b, ub, vb);
		PushVertex(verts, c, uc, vc);
	}
}

SceneExer3::SceneExer3()
{
	pCamera = new CCamera(glm::vec3(-4.0f, 3.2f, 15.0f));
	pCamera->MovementSpeed = SPEED;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Textured", "Scenes/Scene0/Textured.vert", "Scenes/Scene0/Textured.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene1/Primitives.vert", "Scenes/Scene1/Primitives.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");

	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Exer3/grama.bmp");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Exer3/CasaAtlas.jpg");
	pTextures->LoadTextureAnisotropic(2, "Scenes/Exer3/CRATE.BMP");

	cube.generateCube(1.0f);
	cube.setupBuffers();

	houseVAO = houseVBO = 0;
	houseVertexCount = 0;
	groundVAO = groundVBO = 0;

	BuildGroundMesh();
	BuildHouseMesh();
}

SceneExer3::~SceneExer3()
{
	cube.cleanup();

	if (houseVAO) glDeleteVertexArrays(1, &houseVAO);
	if (houseVBO) glDeleteBuffers(1, &houseVBO);
	if (groundVAO) glDeleteVertexArrays(1, &groundVAO);
	if (groundVBO) glDeleteBuffers(1, &groundVBO);

	delete pCamera;
	delete pShader;
	delete pTextures;
	delete pTimer;
	delete pText;
}

void SceneExer3::BuildGroundMesh()
{
	float s = 40.0f;
	float groundVerts[] = {
		-s, 0.0f,  s,  0.0f, 0.0f,
		 s, 0.0f,  s,  1.0f, 0.0f,
		 s, 0.0f, -s,  1.0f, 1.0f,

		-s, 0.0f,  s,  0.0f, 0.0f,
		 s, 0.0f, -s,  1.0f, 1.0f,
		-s, 0.0f, -s,  0.0f, 1.0f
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

void SceneExer3::BuildHouseMesh()
{
	std::vector<float> verts;

	// Regioes UV do CasaAtlas.jpg (flipTexture = true):
	// Porta (topo-esq):       u [0.0, 0.5], v [0.5, 1.0]
	// Telhado (topo-dir):     u [0.5, 1.0], v [0.5, 1.0]
	// Parede lisa (base-esq): u [0.0, 0.5], v [0.0, 0.5]
	// Janela (base-dir):      u [0.5, 1.0], v [0.0, 0.5]

	const float h = 4.0f;       // altura das paredes
	const float zF = 3.0f;      // frente
	const float zB = -3.0f;     // tras
	const float roofH = 6.2f;   // altura da cumeeira

	// --- Parede frontal (+Z) em 3 modulos: Janela | Porta | Parede lisa ---
	AddQuad(verts, {-6.0f, 0.0f, zF}, {-2.0f, 0.0f, zF}, {-2.0f, h, zF}, {-6.0f, h, zF}, 0.5f, 0.0f, 1.0f, 0.5f);
	AddQuad(verts, {-2.0f, 0.0f, zF}, { 2.0f, 0.0f, zF}, { 2.0f, h, zF}, {-2.0f, h, zF}, 0.0f, 0.5f, 0.5f, 1.0f);
	AddQuad(verts, { 2.0f, 0.0f, zF}, { 6.0f, 0.0f, zF}, { 6.0f, h, zF}, { 2.0f, h, zF}, 0.0f, 0.0f, 0.5f, 0.5f);

	// --- Parede traseira (-Z) em 3 modulos: Parede lisa ---
	AddQuad(verts, { 6.0f, 0.0f, zB}, { 2.0f, 0.0f, zB}, { 2.0f, h, zB}, { 6.0f, h, zB}, 0.0f, 0.0f, 0.5f, 0.5f);
	AddQuad(verts, { 2.0f, 0.0f, zB}, {-2.0f, 0.0f, zB}, {-2.0f, h, zB}, { 2.0f, h, zB}, 0.0f, 0.0f, 0.5f, 0.5f);
	AddQuad(verts, {-2.0f, 0.0f, zB}, {-6.0f, 0.0f, zB}, {-6.0f, h, zB}, {-2.0f, h, zB}, 0.0f, 0.0f, 0.5f, 0.5f);

	// --- Parede lateral esquerda (-X) com Janela ---
	AddQuad(verts, {-6.0f, 0.0f, zB}, {-6.0f, 0.0f, zF}, {-6.0f, h, zF}, {-6.0f, h, zB}, 0.5f, 0.0f, 1.0f, 0.5f);

	// --- Parede lateral direita (+X) lisa ---
	AddQuad(verts, { 6.0f, 0.0f, zF}, { 6.0f, 0.0f, zB}, { 6.0f, h, zB}, { 6.0f, h, zF}, 0.0f, 0.0f, 0.5f, 0.5f);

	// --- Empenas triangulares sob o telhado (laterais -X e +X) ---
	AddTriangle(verts,
		{-6.0f, h, zB}, 0.0f, 0.0f,
		{-6.0f, h, zF}, 0.5f, 0.0f,
		{-6.0f, roofH, 0.0f}, 0.25f, 0.35f);

	AddTriangle(verts,
		{ 6.0f, h, zF}, 0.0f, 0.0f,
		{ 6.0f, h, zB}, 0.5f, 0.0f,
		{ 6.0f, roofH, 0.0f}, 0.25f, 0.35f);

	// --- Telhado de duas aguas com beiral ---
	const float xL = -6.8f;
	const float xR =  6.8f;
	const float eaveZ = 3.9f;
	const float eaveY = 3.45f;

	// Agua frontal (+Z) - face superior e inferior (visivel tambem por baixo)
	AddQuad(verts,
		{xL, eaveY, eaveZ}, {xR, eaveY, eaveZ},
		{xR, roofH, 0.0f},  {xL, roofH, 0.0f},
		0.5f, 0.5f, 1.0f, 1.0f);
	AddQuad(verts,
		{xR, eaveY, eaveZ}, {xL, eaveY, eaveZ},
		{xL, roofH, 0.0f},  {xR, roofH, 0.0f},
		0.5f, 0.5f, 1.0f, 1.0f);

	// Agua traseira (-Z) - face superior e inferior (visivel tambem por baixo)
	AddQuad(verts,
		{xR, eaveY, -eaveZ}, {xL, eaveY, -eaveZ},
		{xL, roofH,  0.0f},  {xR, roofH,  0.0f},
		0.5f, 0.5f, 1.0f, 1.0f);
	AddQuad(verts,
		{xL, eaveY, -eaveZ}, {xR, eaveY, -eaveZ},
		{xR, roofH,  0.0f},  {xL, roofH,  0.0f},
		0.5f, 0.5f, 1.0f, 1.0f);

	houseVertexCount = static_cast<int>(verts.size() / 5);

	glGenVertexArrays(1, &houseVAO);
	glGenBuffers(1, &houseVBO);

	glBindVertexArray(houseVAO);
	glBindBuffer(GL_ARRAY_BUFFER, houseVBO);
	glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void SceneExer3::DrawScene(float deltaTime)
{
	pTimer->Update();

	glDisable(GL_CULL_FACE);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	// --- Desenha o chao de grama ---
	pShader->Use("Textured");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetMat4("model", model);
	pShader->SetFloat("fTileS", 12.0f);
	pShader->SetFloat("fTileT", 12.0f);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetInt("Texture0", 0);

	glBindVertexArray(groundVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);

	// --- Desenha a casa usando CasaAtlas.jpg ---
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);
	pTextures->ApplyTexture(1);

	glBindVertexArray(houseVAO);
	glDrawArrays(GL_TRIANGLES, 0, houseVertexCount);
	glBindVertexArray(0);

	// --- Desenha as caixas de madeira a direita da casa usando CRATE.BMP ---
	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isTextured", true);
	pShader->SetInt("Texture0", 0);
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(2);

	// Caixa grande alta atras
	model = glm::translate(glm::mat4(1.0f), glm::vec3(10.5f, 2.0f, -0.3f));
	model = glm::scale(model, glm::vec3(2.6f, 4.0f, 2.6f));
	pShader->SetMat4("model", model);
	cube.render();

	// Caixa menor na base a frente/esquerda
	model = glm::translate(glm::mat4(1.0f), glm::vec3(8.7f, 0.75f, 1.2f));
	model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.5f));
	pShader->SetMat4("model", model);
	cube.render();

	// Caixa empilhada em cima
	model = glm::translate(glm::mat4(1.0f), glm::vec3(8.7f, 2.15f, 0.55f));
	model = glm::scale(model, glm::vec3(1.3f, 1.3f, 1.3f));
	pShader->SetMat4("model", model);
	cube.render();

	// HUD
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));
	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText("Exercicio 3 - Casa com Atlas de Texturas e Caixas", 5.0f, static_cast<float>(SCR_HEIGHT) - 30.0f, 0.35f);
	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void SceneExer3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

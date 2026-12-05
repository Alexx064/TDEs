#include "SceneExer1.h"

SceneExer1::SceneExer1()
{
	pCamera = new CCamera(glm::vec3(0.0f, 5.5f, 15.0f));
	pCamera->MovementSpeed = SPEED;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("PrimitivesLit", "Scenes/Common/PrimitivesLit.vert", "Scenes/Common/PrimitivesLit.frag");

	pGridAxis = new CGridAxis(50.0f);

	// Primitivas basicas (equivalente as primitivas da GLAUX)
	plane.generatePlane(60.0f, 60.0f);
	plane.setupBuffers();

	sphere.generateSphere(1.0f, 32, 16);
	sphere.setupBuffers();

	cylinder.generateCylinder(0.35f, 2.0f, 24);
	cylinder.setupBuffers();

	cone.generateCone(1.8f, 4.5f, 24);
	cone.setupBuffers();

	fElapsedTime = 0.0f;
}

SceneExer1::~SceneExer1()
{
	plane.cleanup();
	sphere.cleanup();
	cylinder.cleanup();
	cone.cleanup();

	delete pCamera;
	delete pShader;
	delete pGridAxis;
	delete pTimer;
	delete pText;
}

void SceneExer1::DrawTree(glm::vec3 pos, glm::vec3 scale)
{
	glm::mat4 baseModel = glm::mat4(1.0f);
	baseModel = glm::translate(baseModel, pos);
	baseModel = glm::scale(baseModel, scale);

	// Tronco (cilindro apoiado em y = 0)
	glm::mat4 model = glm::translate(baseModel, glm::vec3(0.0f, 1.0f, 0.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.85f, 0.42f, 0.08f, 1.0f));
	cylinder.render();

	// Copa (cone acima do tronco)
	model = glm::translate(baseModel, glm::vec3(0.0f, 3.75f, 0.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.0f, 0.75f, 0.0f, 1.0f));
	cone.render();
}

void SceneExer1::DrawSnowman(glm::vec3 pos, float swayAngleDeg)
{
	// Pivo na base do boneco de neve para balancar da esquerda para a direita
	glm::mat4 root = glm::mat4(1.0f);
	root = glm::translate(root, pos);
	root = glm::rotate(root, glm::radians(swayAngleDeg), glm::vec3(0.0f, 0.0f, 1.0f));

	// Esfera inferior (base)
	glm::mat4 model = glm::translate(root, glm::vec3(0.0f, 1.1f, 0.0f));
	model = glm::scale(model, glm::vec3(1.1f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.95f, 0.98f, 1.0f));
	sphere.render();

	// Esfera do meio (tronco)
	model = glm::translate(root, glm::vec3(0.0f, 2.65f, 0.0f));
	model = glm::scale(model, glm::vec3(0.8f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.95f, 0.98f, 1.0f));
	sphere.render();

	// Esfera superior (cabeca)
	model = glm::translate(root, glm::vec3(0.0f, 3.75f, 0.0f));
	model = glm::scale(model, glm::vec3(0.55f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.95f, 0.98f, 1.0f));
	sphere.render();

	// Botoes vermelhos na barriga
	pShader->SetVec4("Color", glm::vec4(0.9f, 0.1f, 0.1f, 1.0f));
	model = glm::translate(root, glm::vec3(0.0f, 2.85f, 0.76f));
	model = glm::scale(model, glm::vec3(0.09f));
	pShader->SetMat4("model", model);
	sphere.render();

	model = glm::translate(root, glm::vec3(0.0f, 2.45f, 0.76f));
	model = glm::scale(model, glm::vec3(0.09f));
	pShader->SetMat4("model", model);
	sphere.render();

	// Olhos pretos
	pShader->SetVec4("Color", glm::vec4(0.05f, 0.05f, 0.05f, 1.0f));
	model = glm::translate(root, glm::vec3(-0.18f, 3.88f, 0.48f));
	model = glm::scale(model, glm::vec3(0.07f));
	pShader->SetMat4("model", model);
	sphere.render();

	model = glm::translate(root, glm::vec3(0.18f, 3.88f, 0.48f));
	model = glm::scale(model, glm::vec3(0.07f));
	pShader->SetMat4("model", model);
	sphere.render();

	// Nariz (cone laranja apontando para +Z)
	pShader->SetVec4("Color", glm::vec4(1.0f, 0.45f, 0.0f, 1.0f));
	model = glm::translate(root, glm::vec3(0.0f, 3.72f, 0.65f));
	model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::scale(model, glm::vec3(0.06f, 0.12f, 0.06f));
	pShader->SetMat4("model", model);
	cone.render();

	// Chapeu azul (aba + copa usando cilindros)
	pShader->SetVec4("Color", glm::vec4(0.15f, 0.25f, 0.9f, 1.0f));
	model = glm::translate(root, glm::vec3(0.0f, 4.22f, 0.0f));
	model = glm::scale(model, glm::vec3(1.9f, 0.08f, 1.9f));
	pShader->SetMat4("model", model);
	cylinder.render();

	model = glm::translate(root, glm::vec3(0.0f, 4.55f, 0.0f));
	model = glm::scale(model, glm::vec3(1.2f, 0.35f, 1.2f));
	pShader->SetMat4("model", model);
	cylinder.render();
}

void SceneExer1::DrawScene(float deltaTime)
{
	pTimer->Update();
	fElapsedTime += deltaTime;

	// Ceu escuro de noite com neve
	glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();

	pShader->Use("PrimitivesLit");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetVec3("LightPos", glm::vec3(10.0f, 20.0f, 15.0f));
	pShader->SetVec3("ViewPos", pCamera->Position);
	pShader->SetFloat("AmbientStrength", 0.35f);
	pShader->SetBool("UseLighting", true);

	// Chao de neve branco
	glm::mat4 model = glm::mat4(1.0f);
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.95f, 1.0f, 1.0f));
	plane.render();

	// Arvores espalhadas pela cena usando DrawTree(pos, scale)
	DrawTree(glm::vec3(-4.5f, 0.0f, 3.0f), glm::vec3(1.2f, 1.4f, 1.2f));
	DrawTree(glm::vec3(-8.0f, 0.0f, -1.5f), glm::vec3(1.0f, 1.2f, 1.0f));
	DrawTree(glm::vec3(-3.5f, 0.0f, -5.0f), glm::vec3(1.3f, 1.3f, 1.3f));
	DrawTree(glm::vec3(1.0f, 0.0f, -6.5f), glm::vec3(1.1f, 1.25f, 1.1f));
	DrawTree(glm::vec3(7.5f, 0.0f, -5.5f), glm::vec3(1.2f, 1.35f, 1.2f));
	DrawTree(glm::vec3(-10.5f, 0.0f, -7.5f), glm::vec3(1.4f, 1.5f, 1.4f));

	// Boneco de neve balancando continuamente numa variacao total de 45 graus (-22.5 a +22.5)
	float swayAngle = 22.5f * sinf(fElapsedTime * 2.0f);
	DrawSnowman(glm::vec3(2.8f, 0.0f, 1.5f), swayAngle);

	// Estrelas / flocos de neve simples no fundo
	pShader->SetBool("UseLighting", false);
	pShader->SetVec4("Color", glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	const glm::vec3 stars[] = {
		{-8.0f, 9.0f, -15.0f}, {-4.0f, 11.0f, -18.0f}, {0.5f, 8.5f, -16.0f},
		{4.5f, 10.5f, -17.0f}, {8.0f, 7.5f, -14.0f}, {11.0f, 9.5f, -18.0f},
		{-11.0f, 7.0f, -16.0f}, {2.0f, 12.0f, -19.0f}, {-2.0f, 6.5f, -15.0f}
	};
	for (const auto& s : stars)
	{
		model = glm::translate(glm::mat4(1.0f), s);
		model = glm::scale(model, glm::vec3(0.08f));
		pShader->SetMat4("model", model);
		sphere.render();
	}

	// HUD
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));
	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText("Exercicio 1 - Arvores e Boneco de Neve (variacao 45 graus)", 5.0f, static_cast<float>(SCR_HEIGHT) - 30.0f, 0.35f);
	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void SceneExer1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

#include "SceneExer2.h"
#include <cstdlib>
#include <ctime>

SceneExer2::SceneExer2()
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	pCamera = new CCamera(glm::vec3(0.0f, 5.5f, 16.0f));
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

	// Cubos de tamanho 1
	cube.generateCube(1.0f);
	cube.setupBuffers();

	ResetSimulation();
}

SceneExer2::~SceneExer2()
{
	cube.cleanup();

	delete pCamera;
	delete pShader;
	delete pGridAxis;
	delete pTimer;
	delete pText;
}

bool SceneExer2::AllStacksFull() const
{
	for (int i = 0; i < NUM_STACKS; ++i)
	{
		if (static_cast<int>(stacks[i].size()) < MAX_STACK_HEIGHT)
			return false;
	}
	return true;
}

void SceneExer2::ResetSimulation()
{
	for (int i = 0; i < NUM_STACKS; ++i)
	{
		stacks[i].clear();
	}
	fSpawnTimer = 0.0f;
}

void SceneExer2::SpawnCube()
{
	// Coleta as pilhas que ainda nao estao cheias
	std::vector<int> availableStacks;
	for (int i = 0; i < NUM_STACKS; ++i)
	{
		if (static_cast<int>(stacks[i].size()) < MAX_STACK_HEIGHT)
			availableStacks.push_back(i);
	}

	if (availableStacks.empty())
		return;

	int chosen = availableStacks[std::rand() % availableStacks.size()];
	int heightIndex = static_cast<int>(stacks[chosen].size());

	// Cor aleatoria (evitando cores muito escuras)
	float r = 0.2f + static_cast<float>(std::rand() % 81) / 100.0f;
	float g = 0.2f + static_cast<float>(std::rand() % 81) / 100.0f;
	float b = 0.2f + static_cast<float>(std::rand() % 81) / 100.0f;

	StackCube item;
	item.color = glm::vec3(r, g, b);
	item.targetY = 0.5f + static_cast<float>(heightIndex) * 1.0f; // exatamente acima do ultimo cubo
	item.y = 11.5f; // inicia no topo e cai ate a pilha

	stacks[chosen].push_back(item);
}

void SceneExer2::DrawScene(float deltaTime)
{
	pTimer->Update();

	// Atualiza queda suave dos cubos ate sua posicao na pilha
	const float fallSpeed = 14.0f;
	for (int i = 0; i < NUM_STACKS; ++i)
	{
		for (auto& item : stacks[i])
		{
			if (item.y > item.targetY)
			{
				item.y -= fallSpeed * deltaTime;
				if (item.y < item.targetY)
					item.y = item.targetY;
			}
		}
	}

	// Gera 1 cubo a cada 1 segundo (ou reinicia quando todas as pilhas estiverem completas)
	fSpawnTimer += deltaTime;
	if (fSpawnTimer >= 1.0f)
	{
		fSpawnTimer -= 1.0f;
		if (AllStacksFull())
			ResetSimulation();
		else
			SpawnCube();
	}

	glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();

	pShader->Use("PrimitivesLit");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetVec3("LightPos", glm::vec3(8.0f, 15.0f, 15.0f));
	pShader->SetVec3("ViewPos", pCamera->Position);
	pShader->SetFloat("AmbientStrength", 0.35f);
	pShader->SetBool("UseLighting", true);

	// Moldura cinza (base + pilares laterais)
	pShader->SetVec4("Color", glm::vec4(0.5f, 0.5f, 0.52f, 1.0f));

	// Base
	glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.15f, 0.0f));
	model = glm::scale(model, glm::vec3(5.6f, 0.3f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	// Pilar esquerdo
	model = glm::translate(glm::mat4(1.0f), glm::vec3(-2.65f, 5.25f, 0.0f));
	model = glm::scale(model, glm::vec3(0.3f, 10.8f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	// Pilar direito
	model = glm::translate(glm::mat4(1.0f), glm::vec3(2.65f, 5.25f, 0.0f));
	model = glm::scale(model, glm::vec3(0.3f, 10.8f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	// Desenha os cubos das 5 pilhas (x = -2, -1, 0, 1, 2)
	int totalCubes = 0;
	for (int i = 0; i < NUM_STACKS; ++i)
	{
		float x = static_cast<float>(i) - 2.0f;
		totalCubes += static_cast<int>(stacks[i].size());

		for (const auto& item : stacks[i])
		{
			model = glm::translate(glm::mat4(1.0f), glm::vec3(x, item.y, 0.0f));
			pShader->SetMat4("model", model);
			pShader->SetVec4("Color", glm::vec4(item.color, 1.0f));
			cube.render();
		}
	}

	// HUD
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));
	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("Exercicio 2 - Empilhamento de Cubos ({0}/50)", totalCubes), 5.0f, static_cast<float>(SCR_HEIGHT) - 30.0f, 0.35f);
	pText->RenderText(std::format("Pilhas: [{0}, {1}, {2}, {3}, {4}]   FPS: {5:.0f}",
		stacks[0].size(), stacks[1].size(), stacks[2].size(), stacks[3].size(), stacks[4].size(), pTimer->GetFPS()),
		5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void SceneExer2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

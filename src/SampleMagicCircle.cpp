#include "SampleMagicCircle.h"

void SampleMagicCircle::init()
{
	m_pCamera = std::make_unique<Camera>(m_app);
	m_pEffect = std::make_unique<Effect>("data/effect2.xml", glm::vec3(0,0,0));
	m_pSquare = std::make_unique<Square>(8.5f);

	m_pCamera->setPos(glm::vec3(0,0,20));
}

void SampleMagicCircle::update(float dt)
{
	m_pCamera->update(dt);
	m_pEffect->update(dt, m_pCamera->getViewMatrix());
}

void SampleMagicCircle::render(int width, int height)
{
	glClearColor(0.0f, 0.0f, 0.0f, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 viewMatrix = m_pCamera->getViewMatrix();
	const glm::mat4 projMatrix = glm::perspective(glm::radians(60.0f), (float)width / (float)height, 0.1f, 1000.0f);

	m_pSquare->render(viewMatrix, projMatrix);
	m_pEffect->render(viewMatrix, projMatrix);
}

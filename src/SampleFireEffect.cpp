#include "SampleFireEffect.h"

void SampleFireEffectRunner::init()
{
	m_pCamera = std::make_unique<Camera>(m_app);
	m_pEffect = std::make_unique<Effect>("data/effect.xml", glm::vec3(0,0,0));

	m_pCamera->setPos(glm::vec3(0,0,20));
}

void SampleFireEffectRunner::update(float dt)
{
	m_pCamera->update(dt);
	m_pEffect->update(dt, m_pCamera->getViewMatrix());
}

void SampleFireEffectRunner::render(int width, int height)
{
	glClearColor(0.0f, 0.0f, 0.0f, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 viewMatrix = m_pCamera->getViewMatrix();
	const glm::mat4 projMatrix = glm::perspective(glm::radians(60.0f), (float)width / (float)height, 0.1f, 1000.0f);

	m_pEffect->render(viewMatrix, projMatrix);
}

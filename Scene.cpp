#include "Scene.h"
#include <cstdio>
Scene* Scene::create()
{
	Scene* scene = new Scene;
	if (scene->init()) {
		return scene;
	}
	delete scene;
	return nullptr;
}

bool Scene::init()
{
	loadimage(&m_BackgroundImg,"assets/(background1).jpg");
	return true;
}

void Scene::drawTick()
{
	putimage(0, 0, &m_BackgroundImg);
}

void Scene::eventTick(float delta)
{
}

#include "Plant.h"
#include"Tools.h"
#include"Rect.h"
#include"Scene.h"

Plant* Plant::create()
{
	Plant* plant = new Plant;
	if(plant->init())
		return plant;
	delete plant;
	return nullptr;
}

Plant* Plant::create(const char* filename)
{
	Plant* plant = new Plant;
	if (plant->init()&&plant->setImage(filename))
		return plant;
	delete plant;
	return nullptr;
}

bool Plant::init()
{
    return true;
}

void Plant::drawTick()
{
	IMAGE* frame = nullptr;
	if (m_IsStartAnim && m_Animation)
		frame = m_Animation->index(m_AnimIndex);
	if (frame)
		Tools::putimage_alpha(m_Position.x, m_Position.y, frame);
	else if (m_Image.getwidth() > 0 && m_Image.getheight() > 0)
		Tools::putimage_alpha(m_Position.x, m_Position.y, &m_Image);
	if (m_ShowDebugBox)
	{
		Rect rect = getBoundingBox();
		setlinecolor(RED);
		setlinestyle
		(PS_SOLID, 3);
		rectangle(rect.x, rect.y, rect.x + rect.w, rect.y + rect.h);
	}
}

void Plant::eventTick(float delta)
{
	m_AnimCount += delta;
	if (m_AnimCount >= m_Animation->getInterval())
	{
		m_AnimIndex++;
		if (m_AnimIndex >= m_Animation->count())
			m_AnimIndex = 0;
		m_AnimCount -= m_Animation->getInterval();
	}
	if (m_ActionTimer > 0.0f)
		m_ActionTimer -= delta;
}

bool Plant::setImage(const char* filename)
{
	loadimage(&m_Image, filename);
	return true;
}

SunflowerPlant* SunflowerPlant::create()
{
	SunflowerPlant* plant = new SunflowerPlant;
	if (plant->init())
		return plant;
	delete plant;
	return nullptr;
}

bool SunflowerPlant::onAction(Scene& scene)
{
	scene.spawnSunFromPlant(this);
	return true;
}

PeashooterPlant* PeashooterPlant::create()
{
	PeashooterPlant* plant = new PeashooterPlant;
	if (plant->init())
		return plant;
	delete plant;
	return nullptr;
}

bool PeashooterPlant::onAction(Scene& scene)
{
	return scene.tryPeashooterShoot(this);
}


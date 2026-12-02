#include "Bullet.h"
#include"Tools.h"

Bullet* Bullet::create(const char* filename)
{
	Bullet* bullet = new Bullet;
	if (bullet->init() && bullet->setImage(filename))
		return bullet;
	delete bullet;
	return nullptr;
}

bool Bullet::init()
{
	return true;
}

void Bullet::drawTick()
{
	if (!m_Dead)
		Tools::putimage_alpha(m_Position.x, m_Position.y, &m_Image);
}

void Bullet::eventTick(float delta)
{
	if (m_Dead)
		return;
	m_Position.x += m_Speed * delta;
	if (m_Position.x > 1400.0f)
		m_Dead = true;
}

bool Bullet::setImage(const char* filename)
{
	loadimage(&m_Image, filename);
	return true;
}


#include "Zombie.h"
#include"Tools.h"

Zombie* Zombie::create()
{
	Zombie* zombie = new Zombie;
	if (zombie->init())
	{
		return zombie;
	}
		delete zombie;
		return nullptr;
}

Zombie* Zombie::create(const char* filename)
{
Zombie*zombie = new Zombie;
if (zombie->init() && zombie->setImage(filename)) {
	return zombie;
}
delete zombie;
return nullptr;
}

bool Zombie::init()
{
	return true;
}

void Zombie::setState(ZombieState state)
{
	if (m_State == ZombieState::Die)
		return;

	m_State = state;
	m_AnimIndex = 0;
	m_AnimCount = 0.0f;
	if (state == ZombieState::Walk)
		m_Animation = m_WalkAnimation;
	else if (state == ZombieState::Eat)
		m_Animation = m_EatAnimation;
	else
	{
		m_Animation = m_DieAnimation;
		m_DeathTimer = 1.0f;
	}
}

void Zombie::takeDamage(float damage)
{
	if (m_State == ZombieState::Die)
		return;
	m_Hp -= damage;
	if (m_Hp <= 0.0f)
	{
		m_Hp = 0.0f;
		setState(ZombieState::Die);
	}
}

void Zombie::drawTick()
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

void Zombie::eventTick(float delta)
{
	if (m_State == ZombieState::Die)
	{
		m_DeathTimer -= delta;
		if (m_DeathTimer <= 0.0f)
			m_Removable = true;
	}
	else if (m_State == ZombieState::Walk)
	{
		m_Position.x -= 20.0f * delta;
	}

	if (m_Animation)
	{
		m_AnimCount += delta;
		if (m_AnimCount >= m_Animation->getInterval())
		{
			m_AnimIndex++;
			if (m_AnimIndex >= m_Animation->count())
				m_AnimIndex = 0;
			m_AnimCount -= m_Animation->getInterval();
		}
	}
}

bool Zombie::setImage(const char* filename)
{
	loadimage(&m_Image, filename);
	return true;
}


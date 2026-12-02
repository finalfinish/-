#include "Sun.h"
#include"Tools.h"
#include<cmath>

Sun* Sun::create(Animation* animation)
{
	Sun* sun = new Sun;
	if (sun->init())
	{
		sun->m_Animation = animation;
		return sun;
	}
	delete sun;
	return nullptr;
}

bool Sun::init()
{
	return true;
}

void Sun::drawTick()
{
	if (m_Expired || !m_Animation || m_Animation->count() == 0)
		return;
	IMAGE* frame = m_Animation->index(m_AnimIndex);
	if (frame)
		Tools::putimage_alpha(m_Position.x, m_Position.y, frame);
}

void Sun::eventTick(float delta)
{
	if (m_Expired)
		return;

	if (m_Animation && m_Animation->count() > 0)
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

	if (m_Falling)
	{
		m_Position.y += m_FallSpeed * delta;
		if (m_Position.y >= m_TargetY)
		{
			m_Position.y = m_TargetY;
			m_Falling = false;
		}
	}
	else
	{
		m_IdleTimer -= delta;
		if (m_IdleTimer <= 0.0f)
			m_Expired = true;
	}
}

bool Sun::contains(const Vec2& point) const
{
	float cx = m_Position.x + 39.0f;
	float cy = m_Position.y + 39.0f;
	float dx = point.x - cx;
	float dy = point.y - cy;
	return dx * dx + dy * dy <= 42.0f * 42.0f;
}


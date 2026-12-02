#define _CRT_SECURE_NO_WARNINGS
#include "Card.h"
#include"Tools.h"
#include<cstdio>

void Card::init(PlantType type, const Rect& rect, IMAGE* ready, IMAGE* gray, int cost, float cooldown)
{
	m_Type = type;
	m_Rect = rect;
	m_ReadyImage = ready;
	m_GrayImage = gray;
	m_Cost = cost;
	m_CooldownTotal = cooldown;
	m_Cooldown = 0.0f;
}

void Card::eventTick(float delta)
{
	if (m_Cooldown > 0.0f)
	{
		m_Cooldown -= delta;
		if (m_Cooldown < 0.0f)
			m_Cooldown = 0.0f;
	}
}

void Card::drawTick(int sunCount, bool selected) const
{
	bool affordable = sunCount >= m_Cost;
	IMAGE* image = (affordable && isReady()) ? m_ReadyImage : m_GrayImage;
	if (image && image->getwidth() > 0)
		Tools::putimage_alpha((int)m_Rect.x, (int)m_Rect.y, image);

	if (selected)
	{
		setlinecolor(RGB(255, 220, 80));
		setlinestyle(PS_SOLID, 3);
		rectangle((int)m_Rect.x - 2, (int)m_Rect.y - 2,
			(int)(m_Rect.x + m_Rect.w) + 2, (int)(m_Rect.y + m_Rect.h) + 2);
	}

	char text[64] = { 0 };
	sprintf(text, "%d", m_Cost);
	settextcolor(affordable ? RGB(255, 245, 190) : RGB(255, 120, 120));
	outtextxy((int)(m_Rect.x + m_Rect.w - 34), (int)(m_Rect.y + m_Rect.h - 20), text);

	if (m_Cooldown > 0.0f)
	{
		sprintf(text, "%.0f", m_Cooldown);
		settextcolor(RGB(255, 255, 255));
		outtextxy((int)(m_Rect.x + 36), (int)(m_Rect.y + 18), text);
	}
}

bool Card::hitTest(const Vec2& point) const
{
	return point.x >= m_Rect.x - 4 && point.x <= m_Rect.x + m_Rect.w + 4
		&& point.y >= m_Rect.y - 4 && point.y <= m_Rect.y + m_Rect.h + 4;
}


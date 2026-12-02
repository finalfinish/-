#pragma once
#include<easyx.h>
#include"Vec2.h"
#include"Rect.h"

class Bullet
{
private:
	Bullet() = default;
	Bullet(Bullet&) = default;
public:
	static Bullet* create(const char* filename);
	bool init();
	void drawTick();
	void eventTick(float delta);
public:
	bool setImage(const char* filename);
	void setPosition(const Vec2& pos) { m_Position = pos; }
	void setCenter(const Vec2& center)
	{
		m_Position.x = center.x - m_Image.getwidth() * 0.5f;
		m_Position.y = center.y - m_Image.getheight() * 0.5f;
	}
	void setRow(int row) { m_Row = row; }
	int getRow() const { return m_Row; }
	bool isDead() const { return m_Dead; }
	Rect getBoundingBox() const
	{
		return Rect(m_Position.x, m_Position.y, m_Image.getwidth(), m_Image.getheight());
	}
private:
	IMAGE m_Image;
	Vec2 m_Position;
	int m_Row = 0;
	bool m_Dead = false;
	float m_Speed = 420.0f;
};


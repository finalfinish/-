#pragma once
#include<easyx.h>
#include"Vec2.h"
#include"Animation.h"
#include"Rect.h"

class Sun
{
private:
	Sun() = default;
	Sun(Sun&) = default;
public:
	static Sun* create(Animation* animation);
	bool init();
	void drawTick();
	void eventTick(float delta);
public:
	void setPosition(const Vec2& pos) { m_Position = pos; }
	void setTargetY(float y) { m_TargetY = y; }
	void setFallSpeed(float speed) { m_FallSpeed = speed; }
	void setIdleLife(float life) { m_IdleLife = life; m_IdleTimer = life; }
	bool contains(const Vec2& point) const;
	bool isExpired() const { return m_Expired; }
	int getValue() const { return m_Value; }
	Vec2 getPosition() const { return m_Position; }
private:
	Animation* m_Animation = nullptr;
	Vec2 m_Position;
	float m_TargetY = 0.0f;
	float m_FallSpeed = 50.0f;
	float m_IdleLife = 10.0f;
	float m_IdleTimer = 10.0f;
	bool m_Falling = true;
	bool m_Expired = false;
	int m_Value = 25;
	int m_AnimIndex = 0;
	float m_AnimCount = 0.0f;
};


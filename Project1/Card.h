#pragma once
#include<easyx.h>
#include"Rect.h"
#include"Vec2.h"
#include"Plant.h"

class Card
{
public:
	Card() = default;
	void init(PlantType type, const Rect& rect, IMAGE* ready, IMAGE* gray, int cost, float cooldown);
	void eventTick(float delta);
	void drawTick(int sunCount, bool selected) const;
	bool hitTest(const Vec2& point) const;
	bool isReady() const { return m_Cooldown <= 0.0f; }
	bool canUse(int sunCount) const { return isReady() && sunCount >= m_Cost; }
	void startCooldown() { m_Cooldown = m_CooldownTotal; }
	PlantType getType() const { return m_Type; }
	int getCost() const { return m_Cost; }
	Rect getRect() const { return m_Rect; }
private:
	PlantType m_Type = PlantType::Sunflower;
	Rect m_Rect;
	IMAGE* m_ReadyImage = nullptr;
	IMAGE* m_GrayImage = nullptr;
	int m_Cost = 50;
	float m_Cooldown = 0.0f;
	float m_CooldownTotal = 4.0f;
};


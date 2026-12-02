#pragma once
#include<easyx.h>
#include"Vec2.h"
#include"Animation.h"
#include"Rect.h"

enum class ZombieState
{
	Walk,
	Eat,
	Die
};

class Zombie
{
private:
	Zombie() = default;
	Zombie(Zombie&) = default;
public:
	static Zombie* create();
	static Zombie* create(const char* filename);

	bool init();
	void drawTick();
	void eventTick(float delta);
public:
	bool setImage(const char* filename);
	void setPosition(const Vec2& pos) { m_Position = pos; }
	void setAnimation(Animation* anim) { m_Animation = anim; }
	void startAnimation(bool isStartAnim = true) { m_IsStartAnim = isStartAnim; }
	Rect getBoundingBox()const
	{
		return Rect(m_Position.x, m_Position.y, m_Image.getwidth(), m_Image.getheight());
	}

	// ---- 新增：行走/啃食/死亡状态、血量、动画 ----
	void setAnimations(Animation* walk, Animation* eat, Animation* die)
	{
		m_WalkAnimation = walk;
		m_EatAnimation = eat;
		m_DieAnimation = die;
		m_Animation = walk;
		m_AnimIndex = 0;
		m_AnimCount = 0.0f;
	}
	void setRow(int row) { m_Row = row; }
	int getRow() const { return m_Row; }
	void setHp(float hp) { m_Hp = hp; }
	float getHp() const { return m_Hp; }
	void takeDamage(float damage);
	void setState(ZombieState state);
	ZombieState getState() const { return m_State; }
	bool isDying() const { return m_State == ZombieState::Die; }
	bool isRemovable() const { return m_Removable; }
	void setShowDebugBox(bool show) { m_ShowDebugBox = show; }

	Vec2 getPosition() const { return m_Position; }
	float getBodyCenterX() const { return m_Position.x + m_Image.getwidth() * 0.63f; }
	float getMouthX() const { return m_Position.x + m_Image.getwidth() * 0.43f; }
	Rect getHitBox() const
	{
		// The zombie PNG has large transparent margins. Use the visible body,
		// otherwise a pea disappears well before touching the zombie.
		return Rect(m_Position.x + m_Image.getwidth() * 0.38f,
			m_Position.y + m_Image.getheight() * 0.16f,
			m_Image.getwidth() * 0.52f,
			m_Image.getheight() * 0.82f);
	}
private:
	IMAGE m_Image;
	Vec2 m_Position;
	Animation* m_Animation;
	bool m_IsStartAnim = false;
	int m_AnimIndex = 0;
	float m_AnimCount = 0.0f;

	// ---- 新增 ----
	int m_Row = 0;
	float m_Hp = 120.0f;
	ZombieState m_State = ZombieState::Walk;
	Animation* m_WalkAnimation = nullptr;
	Animation* m_EatAnimation = nullptr;
	Animation* m_DieAnimation = nullptr;
	float m_DeathTimer = 0.0f;
	bool m_Removable = false;
	bool m_ShowDebugBox = true;
};


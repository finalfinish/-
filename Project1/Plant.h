#pragma once
#include <easyx.h>
#include"Vec2.h"
#include"Animation.h"
#include"Rect.h"

enum class PlantType
{
	Sunflower,
	Peashooter
};

class Scene;

class Plant
{
protected:
	Plant() = default;
	Plant(Plant&) = default;
public:
	static Plant* create();
	static Plant* create(const char* filename);

		bool init();
		void drawTick();
		void eventTick(float delta);

	// 虚函数：由 SunflowerPlant / PeashooterPlant 重写，Scene 通过 Plant* 调用。
	virtual ~Plant() = default;
	virtual bool onAction(Scene& scene) { (void)scene; return false; }
	virtual float actionInterval() const { return 6.0f; }
public:
	bool setImage(const char* filename);
	void setPosition(const Vec2& pos) { m_Position = pos; }
	void setAnimation(Animation*anim) { m_Animation = anim; }
	void startAnimation(bool isStartAnim=true) { m_IsStartAnim = isStartAnim; }
	Rect getBoundingBox()const
	{
		return Rect(m_Position.x, m_Position.y, m_Image.getwidth(), m_Image.getheight());
	}

	// ---- 新增：植物类型、生命值、动作计时器 ----
	void setType(PlantType type) { m_Type = type; }
	PlantType getType() const { return m_Type; }
	void setRow(int row) { m_Row = row; }
	void setCol(int col) { m_Col = col; }
	int getRow() const { return m_Row; }
	int getCol() const { return m_Col; }
	void setHp(float hp) { m_Hp = hp; }
	float getHp() const { return m_Hp; }
	void takeDamage(float damage) { m_Hp -= damage; }
	bool isDead() const { return m_Hp <= 0.0f; }
	void setActionTimer(float timer) { m_ActionTimer = timer; }
	bool actionReady() const { return m_ActionTimer <= 0.0f; }
	void resetActionTimer(float timer) { m_ActionTimer = timer; }
	void setShowDebugBox(bool show) { m_ShowDebugBox = show; }

	Vec2 getCenter() const
	{
		return Vec2(m_Position.x + m_Image.getwidth() * 0.5f,
			m_Position.y + m_Image.getheight() * 0.5f);
	}
	Vec2 getMouthPosition() const
	{
		// Center of the peashooter barrel, not the image's top-left.
		return Vec2(m_Position.x + m_Image.getwidth() * 0.84f,
			m_Position.y + m_Image.getheight() * 0.37f);
	}
	Rect getHitBox() const { return getBoundingBox(); }
private:
	IMAGE m_Image;
	Vec2 m_Position;
	Animation* m_Animation;
	bool m_IsStartAnim = false;
	int m_AnimIndex = 0;
	float m_AnimCount = 0.0f;

	// ---- 新增 ----
	PlantType m_Type = PlantType::Sunflower;
	int m_Row = 0;
	int m_Col = 0;
	float m_Hp = 100.0f;
	float m_ActionTimer = 0.0f;
	bool m_ShowDebugBox = true;
};

// 继承与派生：两个具体植物都继承 Plant，并重写虚函数。
class SunflowerPlant final : public Plant
{
public:
	SunflowerPlant() = default;
	static SunflowerPlant* create();
	bool onAction(Scene& scene) override;
	float actionInterval() const override { return 6.0f; }
};

class PeashooterPlant final : public Plant
{
public:
	PeashooterPlant() = default;
	static PeashooterPlant* create();
	bool onAction(Scene& scene) override;
	float actionInterval() const override { return 1.5f; }
};


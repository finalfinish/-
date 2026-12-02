#pragma once
#include<easyx.h>
#include"Plant.h"
#include"Zombie.h"
#include"Bullet.h"
#include"Sun.h"
#include"Card.h"
#include<list>
class Scene
{
private:
	friend class SunflowerPlant;
	friend class PeashooterPlant;
	Scene() = default;
	Scene(Scene&) = default;
public:
	static Scene* create();
public:
	bool init();
	void drawTick();
	void eventTick(float delta);
private:
	void handleInput();
	void updateCards(float delta);
	void updatePlants(float delta);
	void updateZombies(float delta);
	void updateBullets(float delta);
	void updateSuns(float delta);
	void updateWaves(float delta);
	void checkWinLose();
	void plantAt(int row, int col);
	void spawnZombie(int row);
	void spawnSkySun();
	void spawnSunFromPlant(Plant* plant);
	bool tryPeashooterShoot(Plant* plant);
	bool cellAt(float x, float y, int& row, int& col) const;
	void drawUI();
	void drawWinLose();
private:
	IMAGE m_BackgroundImg;

	Plant* m_PlantTable[5][9];
	Zombie* m_Zombie = nullptr;
	Animation* m_ZombieAnimation;//僵尸动画
	std::list<Zombie*> m_Zombies[5];//僵尸结构
	float m_CreateZombieCount=0.0f;//创造僵尸累加器

	// ---- 新增：资源、卡槽、阳光、子弹、波次 ----
	Animation* m_SunflowerAnimation = nullptr;
	Animation* m_PeashooterAnimation = nullptr;
	Animation* m_ZombieEatAnimation = nullptr;
	Animation* m_ZombieDieAnimation = nullptr;
	Animation* m_SunAnimation = nullptr;

	IMAGE m_PeaImage;
	IMAGE m_CardSunReady;
	IMAGE m_CardSunGray;
	IMAGE m_CardPeaReady;
	IMAGE m_CardPeaGray;

	Card m_Cards[2];
	std::list<Bullet*> m_Bullets;
	std::list<Sun*> m_Suns;

	int m_Sun = 150;
	int m_SelectedCard = -1;
	float m_SkySunTimer = 5.0f;

	int m_CurrentWave = -1;
	int m_WaveState = 0;          // 0=等待，1=出怪，2=全部出完
	float m_WaveTimer = 15.0f;
	int m_SpawnedInWave = 0;
	float m_SpawnTimer = 0.0f;
	bool m_AllWavesSpawned = false;

	bool m_Win = false;
	bool m_Lose = false;
};


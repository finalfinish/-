#define _CRT_SECURE_NO_WARNINGS
#include "Scene.h"
#include "Tools.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <windows.h>

namespace
{
	bool pathExists(const std::string& path)
	{
		return GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES;
	}

	bool hasAssets(const std::string& dir)
	{
		return pathExists(dir + "\\assets\\(background1).jpg")
			&& pathExists(dir + "\\assets\\Game\\plants\\sunflower\\sunflower_00.png");
	}

	std::string parentDir(std::string path)
	{
		while (!path.empty() && (path.back() == '\\' || path.back() == '/'))
			path.pop_back();
		size_t pos = path.find_last_of("\\/");
		if (pos == std::string::npos)
			return ".";
		if (pos == 2 && path.size() >= 3 && path[1] == ':')
			return path.substr(0, 3);
		return path.substr(0, pos);
	}

	// The game may be started from VS, from the solution folder, or from the
	// output folder. Locate the folder that actually contains assets/ and make
	// all existing "assets/..." paths relative to it.
	void ensureAssetRoot()
	{
		char cwd[MAX_PATH] = { 0 };
		char exe[MAX_PATH] = { 0 };
		GetCurrentDirectoryA(MAX_PATH, cwd);
		GetModuleFileNameA(nullptr, exe, MAX_PATH);

		std::string cwdStr(cwd);
		std::string exeDir = parentDir(std::string(exe));

		std::vector<std::string> dirs;
		dirs.push_back(cwdStr);
		std::string p = cwdStr;
		for (int i = 0; i < 6; i++)
		{
			p = parentDir(p);
			dirs.push_back(p);
		}

		dirs.push_back(exeDir);
		p = exeDir;
		for (int i = 0; i < 6; i++)
		{
			p = parentDir(p);
			dirs.push_back(p);
		}

		dirs.push_back(cwdStr + "\\Project1");
		dirs.push_back(cwdStr + "\\Project1\\Project1");
		dirs.push_back(exeDir + "\\..\\..");
		dirs.push_back(exeDir + "\\..\\..\\..");
		dirs.push_back(exeDir + "\\..\\..\\Project1");
		dirs.push_back(exeDir + "\\..\\..\\Project1\\Project1");

		for (auto& dir : dirs)
		{
			if (hasAssets(dir))
			{
				SetCurrentDirectoryA(dir.c_str());
				return;
			}
		}
	}

	const int kRows = 5;
	const int kCols = 9;
	const float kLawnX = 237.0f;
	const float kLawnY = 72.0f;
	const float kCellW = 755.0f / 9.0f;
	const float kCellH = 503.0f / 5.0f;
	const float kHouseLine = 235.0f;
	const float kSpawnX = 1010.0f;

	const int kWaveCount = 3;
	const int kWaveCounts[kWaveCount] = { 3, 6, 10 };
	const float kWaveIntervals[kWaveCount] = { 6.0f, 3.5f, 2.2f };

	float cellCenterX(int col)
	{
		return kLawnX + (col + 0.5f) * kCellW;
	}

	float cellCenterY(int row)
	{
		return kLawnY + (row + 0.5f) * kCellH;
	}
}

Scene* Scene::create()
{
	Scene* scene = new Scene;
	if (scene->init()) {
		return scene;
	}
	delete scene;
	return nullptr;
}

bool Scene::init()
{
	ensureAssetRoot();
	loadimage(&m_BackgroundImg, "assets/(background1).jpg");

	// Peashooter animation from the same Game art set as the sunflower.
	Animation* PlantAnimation = Animation::create();
	PlantAnimation->setInterval(0.08f);
	for (int i = 0; i < 13; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/plants/peashooter/peashooter_%02d.png", i);
		PlantAnimation->addImage(buff);
	}
	m_PeashooterAnimation = PlantAnimation;

	// Sunflower animation.
	m_SunflowerAnimation = Animation::create();
	m_SunflowerAnimation->setInterval(0.08f);
	for (int i = 0; i < 18; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/plants/sunflower/sunflower_%02d.png", i);
		m_SunflowerAnimation->addImage(buff);
	}

	// Zombie walk / eat / die animations.
	m_ZombieAnimation = Animation::create();
	m_ZombieAnimation->setInterval(0.075f);
	for (int i = 0; i < 22; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/zombie/walk/walk_%02d.png", i);
		m_ZombieAnimation->addImage(buff);
	}
	m_ZombieEatAnimation = Animation::create();
	m_ZombieEatAnimation->setInterval(0.07f);
	for (int i = 0; i < 21; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/zombie/eat/eat_%02d.png", i);
		m_ZombieEatAnimation->addImage(buff);
	}
	m_ZombieDieAnimation = Animation::create();
	m_ZombieDieAnimation->setInterval(0.09f);
	for (int i = 0; i < 10; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/zombie/die/die_%02d.png", i);
		m_ZombieDieAnimation->addImage(buff);
	}

	// Sun animation, pea image and card images.
	m_SunAnimation = Animation::create();
	m_SunAnimation->setInterval(0.06f);
	for (int i = 0; i < 22; i++)
	{
		char buff[128] = { 0 };
		sprintf(buff, "assets/Game/fx/sun/sun_%02d.png", i);
		m_SunAnimation->addImage(buff);
	}
	loadimage(&m_PeaImage, "assets/Game/fx/pea.png");
	loadimage(&m_CardSunReady, "assets/Game/ui/card_sunflower.png");
	loadimage(&m_CardSunGray, "assets/Game/ui/card_sunflower_gray.png");
	loadimage(&m_CardPeaReady, "assets/Game/ui/card_peashooter.png");
	loadimage(&m_CardPeaGray, "assets/Game/ui/card_peashooter_gray.png");

	// Clear the lawn instead of filling 5x5 placeholder plants.
	for (int i = 0; i < kRows; i++)
	{
		for (int j = 0; j < kCols; j++)
		{
			m_PlantTable[i][j] = nullptr;
		}
	}

	m_Cards[0].init(PlantType::Sunflower, Rect(176.0f, 14.0f, 100.0f, 60.0f),
		&m_CardSunReady, &m_CardSunGray, 50, 4.0f);
	m_Cards[1].init(PlantType::Peashooter, Rect(286.0f, 14.0f, 100.0f, 60.0f),
		&m_CardPeaReady, &m_CardPeaGray, 100, 4.0f);

	m_Sun = 200;
	m_SelectedCard = -1;
	m_SkySunTimer = 5.0f;
	m_CurrentWave = -1;
	m_WaveState = 0;
	m_WaveTimer = 20.0f;
	m_SpawnedInWave = 0;
	m_SpawnTimer = 0.0f;
	m_AllWavesSpawned = false;
	m_Win = false;
	m_Lose = false;
	m_CreateZombieCount = 0.0f;

	return true;
}

void Scene::handleInput()
{
	ExMessage msg;
	while (peekmessage(&msg, EX_MOUSE | EX_KEY))
	{
		if (msg.message == WM_RBUTTONDOWN)
		{
			m_SelectedCard = -1;
			continue;
		}
		if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)
		{
			m_SelectedCard = -1;
			continue;
		}
		if (msg.message != WM_LBUTTONDOWN)
			continue;
		if (m_Win || m_Lose)
			continue;

		Vec2 point((float)msg.x, (float)msg.y);

		// Collect a sun first.
		for (auto it = m_Suns.begin(); it != m_Suns.end(); ++it)
		{
			if ((*it)->contains(point))
			{
				m_Sun += (*it)->getValue();
				delete *it;
				m_Suns.erase(it);
				return;
			}
		}

		// Seed cards.
		for (int i = 0; i < 2; i++)
		{
			if (m_Cards[i].hitTest(point))
			{
				if (!m_Cards[i].canUse(m_Sun))
					return;
				m_SelectedCard = (m_SelectedCard == i) ? -1 : i;
				return;
			}
		}

		// Lawn.
		int row = 0;
		int col = 0;
		if (m_SelectedCard >= 0 && cellAt(point.x, point.y, row, col))
			plantAt(row, col);
	}
}

bool Scene::cellAt(float x, float y, int& row, int& col) const
{
	if (x < kLawnX || x >= kLawnX + kCellW * kCols ||
		y < kLawnY || y >= kLawnY + kCellH * kRows)
		return false;
	col = (int)((x - kLawnX) / kCellW);
	row = (int)((y - kLawnY) / kCellH);
	return row >= 0 && row < kRows && col >= 0 && col < kCols;
}

void Scene::plantAt(int row, int col)
{
	if (m_SelectedCard < 0 || m_SelectedCard > 1)
		return;
	if (m_PlantTable[row][col])
		return;

	Card& card = m_Cards[m_SelectedCard];
	if (!card.canUse(m_Sun))
		return;

	const char* firstFrame = (card.getType() == PlantType::Sunflower)
		? "assets/Game/plants/sunflower/sunflower_00.png"
		: "assets/Game/plants/peashooter/peashooter_00.png";
	Plant* plant = nullptr;
	if (card.getType() == PlantType::Sunflower)
		plant = SunflowerPlant::create();
	else
		plant = PeashooterPlant::create();
	if (!plant)
		return;
	plant->setImage(firstFrame);

	plant->setType(card.getType());
	plant->setRow(row);
	plant->setCol(col);
	plant->setHp(100.0f);
	plant->setShowDebugBox(false);
	plant->setAnimation(card.getType() == PlantType::Sunflower
		? m_SunflowerAnimation : m_PeashooterAnimation);
	plant->startAnimation(true);
	plant->setActionTimer(card.getType() == PlantType::Sunflower ? 4.5f : 0.5f);

	Rect box = plant->getBoundingBox();
	float px = cellCenterX(col) - box.w * 0.5f;
	float py = cellCenterY(row) + 30.0f - box.h;
	plant->setPosition(Vec2(px, py));
	m_PlantTable[row][col] = plant;

	m_Sun -= card.getCost();
	card.startCooldown();
	m_SelectedCard = -1;
}

void Scene::updateCards(float delta)
{
	for (int i = 0; i < 2; i++)
		m_Cards[i].eventTick(delta);
}

void Scene::updatePlants(float delta)
{
	for (int row = 0; row < kRows; row++)
	{
		for (int col = 0; col < kCols; col++)
		{
			Plant* plant = m_PlantTable[row][col];
			if (!plant)
				continue;

			plant->eventTick(delta);
			if (plant->isDead())
			{
				delete plant;
				m_PlantTable[row][col] = nullptr;
				continue;
			}

			if (!plant->actionReady())
				continue;

			// 基类指针调用虚函数，实际执行向日葵/豌豆射手的重写版本。
			if (plant->onAction(*this))
				plant->resetActionTimer(plant->actionInterval());
		}
	}
}

bool Scene::tryPeashooterShoot(Plant* plant)
{
	int row = plant->getRow();
	for (auto& zombie : m_Zombies[row])
	{
		if (!zombie->isDying() && zombie->getBodyCenterX() > plant->getCenter().x + 8.0f)
		{
			Bullet* bullet = Bullet::create("assets/Game/fx/pea.png");
			if (bullet)
			{
				bullet->setRow(row);
				bullet->setCenter(plant->getMouthPosition());
				m_Bullets.push_back(bullet);
			}
			return true;
		}
	}
	return false;
}

void Scene::updateZombies(float delta)
{
	for (int row = 0; row < kRows; row++)
	{
		for (auto it = m_Zombies[row].begin(); it != m_Zombies[row].end();)
		{
			Zombie* zombie = *it;
			zombie->eventTick(delta);

			if (zombie->isDying())
			{
				if (zombie->isRemovable())
				{
					delete zombie;
					it = m_Zombies[row].erase(it);
				}
				else
				{
					++it;
				}
				continue;
			}

			Plant* target = nullptr;
			int targetCol = -1;
			float mouth = zombie->getMouthX();
			for (int col = 0; col < kCols; col++)
			{
				Plant* plant = m_PlantTable[row][col];
				if (!plant)
					continue;
				float dx = mouth - plant->getCenter().x;
				if (dx <= 34.0f && dx >= -55.0f)
				{
					target = plant;
					targetCol = col;
					break;
				}
			}

			if (target)
			{
				if (zombie->getState() != ZombieState::Eat)
					zombie->setState(ZombieState::Eat);
				target->takeDamage(28.0f * delta);
				if (target->isDead())
				{
					delete target;
					m_PlantTable[row][targetCol] = nullptr;
					zombie->setState(ZombieState::Walk);
				}
			}
			else if (zombie->getState() == ZombieState::Eat)
			{
				zombie->setState(ZombieState::Walk);
			}

			if (zombie->getBodyCenterX() < kHouseLine)
				m_Lose = true;

			++it;
		}
	}
}

void Scene::updateBullets(float delta)
{
	for (auto it = m_Bullets.begin(); it != m_Bullets.end();)
	{
		Bullet* bullet = *it;
		bullet->eventTick(delta);

		bool hit = false;
		if (!bullet->isDead())
		{
			for (auto& zombie : m_Zombies[bullet->getRow()])
			{
				if (zombie->isDying())
					continue;
				if (bullet->getBoundingBox().IsOverlay(zombie->getHitBox()))
				{
					zombie->takeDamage(20.0f);
					hit = true;
					break;
				}
			}
		}

		if (hit || bullet->isDead())
		{
			delete bullet;
			it = m_Bullets.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void Scene::spawnSkySun()
{
	float x = 280.0f + (float)(rand() % 660);
	float targetY = 180.0f + (float)(rand() % 350);
	Sun* sun = Sun::create(m_SunAnimation);
	if (!sun)
		return;
	sun->setPosition(Vec2(x - 39.0f, -80.0f));
	sun->setTargetY(targetY);
	sun->setFallSpeed(55.0f);
	sun->setIdleLife(10.0f);
	m_Suns.push_back(sun);
}

void Scene::spawnSunFromPlant(Plant* plant)
{
	Sun* sun = Sun::create(m_SunAnimation);
	if (!sun)
		return;
	Vec2 center = plant->getCenter();
	sun->setPosition(Vec2(center.x - 39.0f, center.y - 50.0f));
	sun->setTargetY(center.y + 30.0f);
	sun->setFallSpeed(45.0f);
	sun->setIdleLife(10.0f);
	m_Suns.push_back(sun);
}

void Scene::updateSuns(float delta)
{
	m_SkySunTimer -= delta;
	if (m_SkySunTimer <= 0.0f)
	{
		spawnSkySun();
		m_SkySunTimer = 7.0f + (float)(rand() % 3);
	}

	for (auto it = m_Suns.begin(); it != m_Suns.end();)
	{
		(*it)->eventTick(delta);
		if ((*it)->isExpired())
		{
			delete *it;
			it = m_Suns.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void Scene::spawnZombie(int row)
{
	Zombie* zombie = Zombie::create("assets/Game/zombie/walk/walk_00.png");
	if (!zombie)
		return;

	zombie->setAnimations(m_ZombieAnimation, m_ZombieEatAnimation, m_ZombieDieAnimation);
	zombie->startAnimation(true);
	zombie->setRow(row);
	zombie->setHp(120.0f);
	zombie->setShowDebugBox(false);
	float feetY = cellCenterY(row) + 48.0f;
	zombie->setPosition(Vec2(kSpawnX, feetY - 142.0f));
	m_Zombies[row].push_back(zombie);
}

void Scene::updateWaves(float delta)
{
	if (m_AllWavesSpawned)
		return;

	if (m_WaveState == 0)
	{
		m_WaveTimer -= delta;
		if (m_WaveTimer <= 0.0f)
		{
			++m_CurrentWave;
			if (m_CurrentWave >= kWaveCount)
			{
				m_AllWavesSpawned = true;
				m_WaveState = 2;
				return;
			}
			m_WaveState = 1;
			m_SpawnedInWave = 0;
			m_SpawnTimer = 0.5f;
		}
		return;
	}

	m_SpawnTimer -= delta;
	if (m_SpawnTimer > 0.0f)
		return;
	if (m_SpawnedInWave >= kWaveCounts[m_CurrentWave])
		return;

	spawnZombie(rand() % kRows);
	++m_SpawnedInWave;
	m_SpawnTimer = kWaveIntervals[m_CurrentWave];

	if (m_SpawnedInWave >= kWaveCounts[m_CurrentWave])
	{
		if (m_CurrentWave == kWaveCount - 1)
		{
			m_AllWavesSpawned = true;
			m_WaveState = 2;
		}
		else
		{
			m_WaveState = 0;
			m_WaveTimer = 12.0f;
		}
	}
}

void Scene::checkWinLose()
{
	if (m_Win || m_Lose)
		return;
	bool anyZombie = false;
	for (int row = 0; row < kRows; row++)
	{
		if (!m_Zombies[row].empty())
		{
			anyZombie = true;
			break;
		}
	}
	if (m_AllWavesSpawned && !anyZombie)
		m_Win = true;
}

void Scene::drawUI()
{
	setbkmode(TRANSPARENT);
	settextstyle(16, 0, "Arial");

	// Sun panel.
	setfillcolor(RGB(48, 34, 22));
	solidroundrect(8, 8, 168, 88, 14, 14);
	setlinecolor(RGB(198, 152, 72));
	setlinestyle(PS_SOLID, 2);
	roundrect(8, 8, 168, 88, 14, 14);
	if (m_SunAnimation && m_SunAnimation->count() > 0)
	{
		IMAGE* sunFrame = m_SunAnimation->index(0);
		if (sunFrame)
			Tools::putimage_alpha(14, 8, sunFrame);
	}
	char text[128] = { 0 };
	sprintf(text, "%d", m_Sun);
	settextcolor(RGB(255, 245, 210));
	settextstyle(30, 0, "Arial");
	outtextxy(92, 30, text);

	// Seed bank.
	setfillcolor(RGB(30, 48, 24));
	solidroundrect(168, 8, 400, 88, 14, 14);
	setlinecolor(RGB(120, 150, 70));
	setlinestyle(PS_SOLID, 2);
	roundrect(168, 8, 400, 88, 14, 14);
	settextstyle(16, 0, "Arial");
	for (int i = 0; i < 2; i++)
		m_Cards[i].drawTick(m_Sun, m_SelectedCard == i);

	// Wave.
	sprintf(text, "WAVE %d / %d", m_CurrentWave < 0 ? 0 : m_CurrentWave + 1, kWaveCount);
	settextcolor(RGB(255, 240, 200));
	settextstyle(22, 0, "Arial");
	outtextxy(1130, 18, text);
}

void Scene::drawWinLose()
{
	if (!m_Win && !m_Lose)
		return;

	setfillcolor(RGB(25, 20, 15));
	solidroundrect(420, 210, 980, 430, 20, 20);
	setlinecolor(RGB(210, 170, 80));
	setlinestyle(PS_SOLID, 3);
	roundrect(420, 210, 980, 430, 20, 20);

	const char* title = m_Win ? "LEVEL COMPLETE!" : "THE ZOMBIES ATE YOUR BRAINS!";
	settextcolor(m_Win ? RGB(255, 220, 80) : RGB(255, 90, 80));
	settextstyle(38, 0, "Arial");
	outtextxy(700 - textwidth(title) / 2, 270, title);

	const char* sub = m_Win ? "All three waves defeated." : "A zombie reached your house.";
	settextcolor(RGB(240, 230, 210));
	settextstyle(20, 0, "Arial");
	outtextxy(700 - textwidth(sub) / 2, 340, sub);
}

void Scene::drawTick()
{
	putimage(0, 0, &m_BackgroundImg);

	// Plants.
	for (int i = 0; i < kRows; i++)
	{
		for (int j = 0; j < kCols; j++)
		{
			if (m_PlantTable[i][j])
				m_PlantTable[i][j]->drawTick();
		}
	}

	// Zombies.
	for (int i = 0; i < kRows; i++)
	{
		for (auto& zombie : m_Zombies[i])
		{
			zombie->drawTick();
		}
	}

	// Bullets.
	for (auto& bullet : m_Bullets)
		bullet->drawTick();

	// Suns.
	for (auto& sun : m_Suns)
		sun->drawTick();

	drawUI();
	drawWinLose();
}

void Scene::eventTick(float delta)
{
	handleInput();
	if (m_Win || m_Lose)
		return;

	updateCards(delta);
	updatePlants(delta);
	updateZombies(delta);
	if (m_Lose)
		return;
	updateBullets(delta);
	updateSuns(delta);
	updateWaves(delta);
	checkWinLose();
}


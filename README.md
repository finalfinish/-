# 植物大战僵尸（在原始代码上增量完成）

这份工程是在你原来的 14 个源文件基础上补完的，不是在旁边另写一套。

## 保留了什么

- `Animation`、`Tools`、`Rect`、`Vec2` 基本原样保留。
- `Plant`、`Zombie` 原来的 `create()`、`setImage()`、`setAnimation()`、`drawTick()`、`eventTick()` 保留，只增加字段和少量逻辑。
- `Scene` 原来的 `create()`、`init()`、`eventTick()`、`drawTick()` 结构保留。
- `main.cpp` 的主循环没有重写，只把窗口改成和背景一致的 `1400×600`。
- 没有加入继承、虚函数、存档、音频、后台缓冲等 AI 版内容；那些在 `_ai_version_backup` 里。

## 已实现的功能

- 5 行 × 9 列草坪。
- 两个种植卡槽：向日葵 50 阳光、豌豆射手 100 阳光，冷却 4 秒。
- 左键点卡牌，再点草坪种植；右键或 Esc 取消选择。
- 天空阳光和向日葵产出的阳光，点击收集，每个 25。
- 豌豆射手只在本行有僵尸时发射豌豆，豌豆伤害 20。
- 僵尸 120 血，会行走、啃食植物、死亡；植物 100 血。
- 三波僵尸：3 / 6 / 10 只，第一波 20 秒，波次间隔 12 秒。
- 僵尸进屋判负，三波清空判胜，有结算面板。

## 主要数值

| 项目 | 数值 |
|---|---|
| 初始阳光 | 200 |
| 向日葵 | 50 阳光，冷却 4 秒，每 6 秒产 25 阳光 |
| 豌豆射手 | 100 阳光，冷却 4 秒，每 1.5 秒发射，伤害 20 |
| 普通僵尸 | 120 血，移速 20 像素/秒，啃食 28 伤害/秒 |
| 植物生命 | 100 |
| 波次 | 3 / 6 / 10，首波 20 秒，波间隔 12 秒 |
| 房屋判定线 | x = 235 |

## 文件改动

新增：
- `Bullet.h/.cpp`：豌豆子弹。
- `Sun.h/.cpp`：阳光。
- `Card.h/.cpp`：卡槽。

增量修改：
- `Plant.h/.cpp`：增加类型、行/列、血量、动作计时器；原来的绘制和动画逻辑保留，调试红框改成可开关。
- `Zombie.h/.cpp`：增加行、血量、行走/啃食/死亡状态和三套动画；原来的 `eventTick` 动画逻辑保留。
- `Scene.h/.cpp`：增加卡槽、阳光、子弹、波次、胜负和 UI；清掉了原来 5×5 的占位植物，替换了写死的 `G:/Project1/...` 僵尸路径。
- `main.cpp`：只改窗口尺寸。
- `Project1.vcxproj`：加入新文件，增加 `/utf-8`，Win32 配置改为 MultiByte（原代码使用 `char*`，Unicode 配置编不过）；输出目录固定到项目内，避免解决方案构建和项目构建生成到两个不同位置。
- `Project1.vcxproj.user`：调试工作目录设为 `$(ProjectDir)`，保证相对路径 `assets/...` 能找到；项目文件里也设置了同样的工作目录。

## 构建和运行

1. 关闭所有旧 VS 窗口。
2. 打开 **`D:\C_support\PlantVsZombies.sln`**（这个解决方案在项目外，会使用新的 `.vs` 缓存，不依赖当前被占用的 `Project1\.vs`）。
3. 选择 `x64` + `Debug`。
4. 重新生成。
5. 直接 F5 运行；调试工作目录已经设为工程目录，资源路径是 `assets/...`。

项目内也有一份 `D:\C_support\Project1\PlantVsZombies.sln`，但如果你现在打开 VS 仍报错，优先用项目外那份。

已实际编译通过，四个配置都在项目内：
- `x64 Debug`：`Project1/x64/Debug/植物大战僵尸.exe`
- `x64 Release`：`Project1/x64/Release/植物大战僵尸.exe`
- `Win32 Debug`：`Project1/Win32/Debug/植物大战僵尸.exe`
- `Win32 Release`：`Project1/Win32/Release/植物大战僵尸.exe`

### 如果 VS 仍然报“缺少路径”

1. 关闭所有 VS 窗口（包括后台残留的 `devenv`）。
2. 不要点最近列表里的旧路径（之前工程从 `G:` 盘移过来，最近列表可能还指向旧位置）。
3. 用 VS 的“打开项目或解决方案”，直接粘贴：
   `D:\C_support\PlantVsZombies.sln`
4. 如果还不行，关闭 VS 后把 `D:\C_support\Project1\.vs` 整个删掉，再打开上面的 `.sln`。也可以直接打开项目文件：
   `D:\C_support\Project1\Project1\Project1.vcxproj`

`.vs` 是 VS 的缓存，不是源码；删掉只会丢失窗口布局和 Class View 缓存，不会丢代码。当前 `.vs` 被 VS 进程占用，程序无法自动删，需要你在 VS 关闭后手动删。

## 资源说明

- 原版素材仍在 `Project1/assets/Plant`、`Project1/assets/Zombie`、`Project1/assets/(background1).jpg`。
- 新增的向日葵、僵尸行走/啃食/死亡、阳光、豌豆、卡牌图片在 `Project1/assets/Game`，这些是当前工程需要的，不要删。

## 本次修复（大小 / 枪口 / 命中）

- 豌豆射手改用和向日葵同一套 `assets/Game` 素材：向日葵 `73×74`，豌豆 `71×71`，不再出现 `60×60` 旧素材和 `73×74` 混用。
- `Plant::getMouthPosition()` 现在返回枪口**中心**；`Bullet::setCenter()` 用这个中心放置豌豆，豌豆从枪口生成，不再偏右偏下。
- `Zombie::getHitBox()` 不再使用整张 `166×144` 透明画布，改成可见身体区域（约 `x+63..x+149`、`y+23..y+141`），豌豆会飞到僵尸身上才消失。
- 修复后截图：`screenshots/08_fixed_launch.png`、`screenshots/09_fixed_hitbox.png`；`04_wave_peas.png` 也已换成修复后的画面。

## 继承 / 派生 / 虚函数（当前版）

这版已经在游戏运行路径里真正使用了继承和虚函数，不是只写一个没人调用的示例：

- [Plant.h](Project1/Plant.h)：`Plant` 作为基类，构造函数改为 `protected`，增加：
  - `virtual ~Plant() = default;`
  - `virtual bool onAction(Scene& scene)`
  - `virtual float actionInterval() const`
- [Plant.h](Project1/Plant.h)：两个派生类：
  - `class SunflowerPlant final : public Plant`
  - `class PeashooterPlant final : public Plant`
  - 两者都重写 `onAction()` 和 `actionInterval()`。
- [Scene.h](Project1/Scene.h)：`Plant* m_PlantTable[5][9]` 保存基类指针；`Scene` 声明两个派生类为 `friend`，并提供 `tryPeashooterShoot()`。
- [Scene.cpp](Project1/Scene.cpp)：
  - `plantAt()` 根据卡牌创建 `SunflowerPlant` 或 `PeashooterPlant`，向上转型为 `Plant*`。
  - `updatePlants()` 调用 `plant->onAction(*this)`，通过基类指针发生虚函数动态绑定。
  - 向日葵的重写版本调用 `spawnSunFromPlant()`；豌豆的重写版本调用 `tryPeashooterShoot()`。
  - 动作完成后用 `plant->actionInterval()` 重置计时器。
- 没有把 `Plant` 改成纯虚抽象类，是为了保留原来的 `Plant::create()`；`Plant` 仍是可实例化的基类，派生类重写虚函数，运行时多态已经真实发生。
- 原有 `Plant::create()`、`drawTick()`、`eventTick()` 和 `Scene` 的大部分函数体没有重写；必要改动集中在 `Plant` 的构造访问权限、虚函数/派生类，以及 `Scene` 的创建和分发。

## 启动异常 0xC0000005

`Animation.cpp` 里 `m_ImageArray.push_back(img)` 报“写入位置 0x00000000”的原因不是 vector 本身，而是 **VS 的工作目录不是项目目录，`assets/Game/...` 找不到**。`loadimage` 失败后仍把无效的 `IMAGE` 推进数组，才在拷贝时访问空指针。

已修复：
- `Scene::init()` 启动时自动从当前目录、exe 目录、各级父目录里查找包含 `assets/` 的根目录，并切换过去；不再依赖 VS 的调试工作目录。
- `Animation::addImage()` 先检查文件是否存在、图片尺寸是否有效，无效帧直接跳过。
- `Animation::index()` 对空数组和越界索引做保护；`Plant/Zombie/Sun` 绘制时也检查空帧。
- 已用错误工作目录 `D:\C_support` 启动验证，游戏仍能正常显示背景、卡槽和 200 阳光。

## 验证截图

在 `screenshots/`：
- `01_planting.png`：种下向日葵和豌豆，阳光从 200 扣到 50。
- `02_sunflower_sun.png`：向日葵产出阳光。
- `03_collect_sun.png`：点击阳光后从 150 变成 175。
- `04_wave_peas.png`：多株豌豆射击、三波出怪。
- `05_zombie_eating.png`：僵尸停在植物位置啃食。
- `06_win.png`：三波清空后的 `LEVEL COMPLETE!`。
- `07_lose.png`：僵尸进屋后的失败面板。
- `08_fixed_launch.png`：修复后的同套素材和枪口发射位置。
- `09_fixed_hitbox.png`：豌豆接近僵尸可见身体，碰撞框已收紧。

## 备注

- 当前源码统一为 UTF-8，工程加了 `/utf-8`；原文件中的中文注释保留，`Scene.cpp` 的注释改成了英文以避免编码问题。
- VS 如果还开着旧文件，关闭重开一次，避免编辑器缓存和 Class View 显示旧内容。
- 目前没有做暂停、重开、铲子、音效；结算后需要关闭程序重新开始。
- AI 版的完整备份在 `_ai_version_backup`，需要对照或取回旧实现时再用。

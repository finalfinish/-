#include <easyx.h>
#include "Scene.h"
#include<ctime>
int main()
{
	srand(time(nullptr));
	initgraph(1400, 600,EX_SHOWCONSOLE);
	Scene* scene = Scene::create();
	
	float fps = 1000.0f / 60;
	clock_t begin_time = clock(), end_time = 0;
	BeginBatchDraw();
	while (true)
	{
		end_time = clock();
		if (float(end_time - begin_time) >= fps){
			scene->eventTick(float(end_time - begin_time)/CLOCKS_PER_SEC);
			FlushBatchDraw();
			scene->drawTick();
			begin_time = end_time;
		}

	}
	EndBatchDraw();
	return 0;
}

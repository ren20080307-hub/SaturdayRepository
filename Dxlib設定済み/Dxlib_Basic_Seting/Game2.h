#pragma once

#include "Player.h"
#include "Map.h"


class Game2
{
private:

	Player player;
	Map map;

	int nowCount;
	int PrevCount;

public:

	Game();
	~Game();
	bool Init();
	void Run();

private:

	void Update(float deltaTime);

	void Draw();
};


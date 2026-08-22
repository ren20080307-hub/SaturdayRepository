#include "Game2.h"
#include "DxLib.h"

Game2::Game()
{
	nowCount = 0;
	PrevCount = 0;

}

Game2::~Game()
{
	DxLib_End();
}

//=============================================
//初期化
//=============================================

bool Game::Init()
{
	ChangeWindowMode(TRUE);

	SetGraphMode(Config::WINDOW_WIDTH,Config::WINDOW_HEIGHT, Config::COLOR_BIT);

	if (DxLib_Init() == -1)
	{
		return false;
	}

	//=============================================
	//Player初期化
	//=============================================

	if (!player.Init())
	{
		return false;
	}

	//=============================================
	//Map初期化
	//=============================================

	if (!map.Init())
	{
		return false;
	}

	//=============================================
	//タイマー初期化
	//=============================================

	GetNowCount = GetNowCount();
	PrevCount = nowCount;

	return true;
}

//=============================================
// ゲームループ
//=============================================

void Game::Run()
{
	while (processMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		//=============================================
		// DeltaTime
		//=============================================

		GetNowCount = GetNowCount();

		float deltaTime = (GetNowCount - PrevCount) / 1000.00f;

		//=============================================
		// 更新
		//=============================================

		Update(deltaTime);

		//=============================================
		// 描画
		//=============================================

		ClearDrawScreen();

		Draw();

		ScreenFlip();
		prevCount = nowCount;

	}
}


//========================================
// 更新
//========================================

void Game::Update(float deltaTime)
{
	player.Update(deltaTime, map);
}


//========================================
// 描画
//========================================

void Game::Draw()
{
	map.Draw();

	player.Draw();
}

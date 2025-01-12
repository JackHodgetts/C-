#include "GameLoop.h"
#include "BulletManager.h"
#include "HealthBar.h"
#include <sstream>

int GameLoop::init() 
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) // Game Loop initalize - Duration 376ms, Time 2.52s
	{
		std::cout << "could not initalize SDL.\n";
		std::cout << SDL_GetError() << "\n";

		return -1;
	}
		
	window = SDL_CreateWindow("Tank Blitz", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, screenWeight, screenHeight, SDL_WINDOW_SHOWN);

	if (window == nullptr) {
		std::cout << "Something went wrong creating window! " << SDL_GetError() << "\n";
		std::cout << SDL_GetError() << "\n";

		return -1;
	}

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (renderer == nullptr) {
		std::cerr << "Error creating renderer: " << SDL_GetError() << "\n";
		return -1;
	}

	// Ensure the render color is set to grey before clearing the screen
	SDL_SetRenderDrawColor(renderer, 84, 84, 84, 255);  // Set grey background color
	SDL_RenderClear(renderer);  // Clear screen with grey color
	SDL_RenderPresent(renderer); // Present the screen

	enemyManager = new EnemyManager(renderer);

	// Spawn multiple enemies at different positions
	enemyManager->spawnEnemy(100, 200);
	enemyManager->spawnEnemy(400, 350);
	enemyManager->spawnEnemy(100, 500);
	enemyManager->spawnEnemy(400, 200);

	player = new Player(renderer, enemyManager);

	player->init();


	textRenderer = new TextRenderer("assets/OpenSans-Regular.ttf", 28);

	tiledMap = std::unique_ptr<TiledMap>(new TiledMap(renderer, "assets/TileMap.png"));	
	currentLevel = 1;
	std::string firstLevel = "./assets/level1.txt";
	tiledMap = std::make_unique<TiledMap>(renderer, firstLevel);
	tiledMap->init();

	healthBar = new HealthBar(renderer, 100, 200); // Example: max HP 100, width 200 pixels

	bm = new BulletManager(this->renderer, this->player, this->enemyManager);
	bm->init();

	soundPlayer = new SoundPlayer();

	remainingTime = 180;
	lastUpdateTime = SDL_GetTicks();

	return 0;
}

void GameLoop::render() //Game Loop Render - Duration 10ms, Time 2.72s
{
	SDL_SetRenderDrawColor(renderer, 84, 84, 84, 255);
	SDL_RenderClear(renderer);
	tiledMap->render();
	player->render();
	enemyManager->render();
	bm->draw();
	
	stringstream Health;
	Health << "Health: ";
	textRenderer->RenderText(renderer, Health.str(), 700, 10);

	if (healthBar) {
		healthBar->draw(800, 18);
	}

	stringstream Ammo;
	Ammo << "Ammo: " << (3 - bm->currentShot);
	textRenderer->RenderText(renderer, Ammo.str(), 700, 50);

	stringstream Score;
	Score << "Score: "<< bm->currentScore;
	textRenderer->RenderText(renderer, Score.str(), 700, 90);

	stringstream Timer;
	Timer << "Time: " << remainingTime;
	textRenderer->RenderText(renderer, Timer.str(), 700, 130);

	SDL_RenderPresent(renderer);
}

void GameLoop::handleInput(SDL_Scancode& keyScanCode) // Duration 6ms, Time 7.07s
{
	switch (keyScanCode) {
	case SDL_SCANCODE_UP:
		player->moveForward();
		break;

	case SDL_SCANCODE_DOWN:
		player->moveBackward();
		break;

	case SDL_SCANCODE_RIGHT:

		player->rotateRight();
		break;

	case SDL_SCANCODE_LEFT:

		player->rotateLeft();
		break;

	case SDL_SCANCODE_SPACE:

		std::cout << "Spacebar was pressed\n";
		bm->processInput();
		soundPlayer->PlaySounds(Sounds::FIRED);
		break;

	case SDL_SCANCODE_P:
		std::cout << "P key pressed: Decreasing health\n";
		healthBar->setHp(healthBar->getHp() - 10); // Decrease health by 10
		break;

	default: 
		break;

	}

}

bool GameLoop::keepAlive() //Game Loop keep alive - 5ms
{
	SDL_Event evt;

	while (SDL_PollEvent(&evt))
	{
		if (evt.type == SDL_QUIT)
		{
			return false;
		}

		if (evt.type == SDL_KEYDOWN)
		{
			handleInput(evt.key.keysym.scancode);
		}

	}

	return true;
}

void GameLoop::update() //Duration 2ms, Time 2.01s
{
	Uint32 currentTime = SDL_GetTicks();
	if (currentTime - lastUpdateTime >= 1000) 
	{
		remainingTime--; 
		lastUpdateTime = currentTime; 
	}

	if (remainingTime < 0) 
	{
		remainingTime = 0;
		stopGame();
	}

	bm->update();
	enemyManager->update();

	if (enemyManager->isAllEnemiesDestroyed()) {
		loadNextLevel();
	}
}

void GameLoop::loadNextLevel()
{
	currentLevel++; // Increase the level count

	textRenderer->RenderText(renderer, "Level " + std::to_string(currentLevel) + " Complete!", 700, 170);
	SDL_RenderPresent(renderer);
	SDL_Delay(2000);

	// Clear any existing enemies
	enemyManager->clean();

	// Load a new tilemap based on level number
	std::string nextMap = "./assets/level" + std::to_string(currentLevel) + ".txt";
	tiledMap = std::make_unique<TiledMap>(renderer, nextMap);
	tiledMap->init();

	player->setPosition(100, 100);

	// Spawn new enemies for Level 2
	if (currentLevel == 2) {
		enemyManager->spawnEnemy(70, 300);
		enemyManager->spawnEnemy(500, 400);
		enemyManager->spawnEnemy(300, 220);
	}

	if (currentLevel == 3) {
		enemyManager->spawnEnemy(80, 300);
		enemyManager->spawnEnemy(500, 400);
		enemyManager->spawnEnemy(300, 200);
	}

	if (currentLevel == 4) {
		enemyManager->spawnEnemy(125, 196);
		enemyManager->spawnEnemy(130, 430);
		enemyManager->spawnEnemy(430, 500);
	}

	if (currentLevel == 5) {
		enemyManager->spawnEnemy(125, 196);
		enemyManager->spawnEnemy(430, 230);
		enemyManager->spawnEnemy(430, 500);
	}

	if (currentLevel > 5) {
		textRenderer->RenderText(renderer, "You Win!", 750, 250);
		SDL_RenderPresent(renderer);
		SDL_Delay(2000);
		quitGame();
	}
}

void GameLoop::quitGame() 
{
	SDL_RenderPresent(renderer);
	SDL_Delay(2000);

	clean();

	SDL_Quit();
	exit(0);
}

void GameLoop::stopGame()
{

	textRenderer->RenderText(renderer, "Game Over!", 700, 250);
	SDL_RenderPresent(renderer);
	SDL_Delay(2000);  

	clean();

	SDL_Quit();
	exit(0); 
}

void GameLoop::clean()
{
	player->clean();
	
	enemyManager->clean();
	delete enemyManager;
	enemyManager = nullptr;

	tiledMap->clean();

	delete healthBar; // Free memory
	healthBar = nullptr;

	bm->clean();
	delete player;

	if (soundPlayer != nullptr) {
		delete soundPlayer;

		soundPlayer = nullptr;
	}

	SDL_DestroyWindow(window);
	SDL_Quit();
}

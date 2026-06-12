#include<iostream>
#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include<vector>
#include<string>
#include<cmath>

enum GameState { MENU, 
	LEVEL_SELECT,  
	PLAYING_CUBE, 
	PLAYING_SHIP, 
	PAUSED_CUBE, 
	PAUSED_SHIP, 
	GAMEOVER, 
	WIN };
struct LevelObj { float beat; int type; float y; };

void main()
{
	setlocale(0, "");
	srand(time(NULL));

	sf::RenderWindow window(sf::VideoMode(1270, 720), "Quantum Mechanics");
	sf::Vector2u windowSize = window.getSize();

	sf::Texture menuBgTex;
	if (!menuBgTex.loadFromFile("menu_bg.jpg"))
	{
		std::cerr << "error loading menu_bg.jpg\n";
		return ;
	}
	sf::Sprite menuBg(menuBgTex);
	float menuScaleX = (float)windowSize.x / menuBgTex.getSize().x;
	float menuScaleY = (float)windowSize.y / menuBgTex.getSize().y;
	menuBg.setScale(menuScaleX, menuScaleY);
	sf::Texture bgFarTex;
	bgFarTex.loadFromFile("bg_far.jpg");
	bgFarTex.setRepeated(true);
	sf::Sprite bgFar(bgFarTex);
	sf::Texture bgMidTex;
	bool hasMid = bgMidTex.loadFromFile("bg_near54.png");
	if (hasMid) bgMidTex.setRepeated(true);
	sf::Sprite bgMid(bgMidTex);
	sf::Texture bgNearTex;
	bgNearTex.loadFromFile("fon.png");
	bgNearTex.setRepeated(true);
	sf::Sprite bgNear(bgNearTex);
	float bgS = (float)windowSize.y / bgFarTex.getSize().y;
	bgFar.setScale(bgS, bgS);
	bgMid.setScale(bgS, bgS);
	bgNear.setScale(bgS, bgS);
	sf::Texture shipOpenTex, shipClosedTex;
	bool hasShip = shipOpenTex.loadFromFile("ship_open.png") && shipClosedTex.loadFromFile("ship_closed.png");
	sf::Sprite shipSprite;
	sf::RectangleShape shipRect(sf::Vector2f(160, 80));
	bool useShip = false;
	if (hasShip)
	{
		useShip = true;
		shipSprite.setTexture(shipOpenTex);
		float shipScale = 160.f / shipOpenTex.getSize().x;
		shipSprite.setScale(shipScale, shipScale);
		shipSprite.setOrigin(shipOpenTex.getSize().x / 2, shipOpenTex.getSize().y / 2);
		shipSprite.setPosition(200, 350);
	}
	else
	{
		shipRect.setFillColor(sf::Color(255, 140, 0));
		shipRect.setOutlineColor(sf::Color(180, 80, 0));
		shipRect.setOutlineThickness(3);
		shipRect.setOrigin(80, 40);
		shipRect.setPosition(200, 350);
	}

	sf::Font font;
	if (!font.loadFromFile("arial.ttf"))
	{
		std::cerr << "error loading font\n";
		return;
	}
	sf::SoundBuffer clickBuf;
	sf::Sound clickSnd;
	bool hasClick = clickBuf.loadFromFile("click.ogg");
	if (hasClick)
	{
		clickSnd.setBuffer(clickBuf);
		clickSnd.setVolume(60);
	}
	sf::SoundBuffer pauseBuf;
	sf::Sound pauseSnd;
	bool hasPause = pauseBuf.loadFromFile("click.ogg");
	if (hasPause)
	{
		pauseSnd.setBuffer(pauseBuf);
		pauseSnd.setVolume(60);
	}
	sf::Music menuMusic;
	bool hmenu = menuMusic.openFromFile("Tobu_-_Amplified__SkySound.cc_.ogg");
	if (hmenu)
	{
		menuMusic.setLoop(true);
		menuMusic.setVolume(20);
	}
	sf::Music l1Music;
	bool hl1 = l1Music.openFromFile("Geometry_Dash_-_Polargeist_Lvl._3_OST__SkySound.cc_.ogg");
	if (hl1) l1Music.setVolume(50);

	sf::Music l2Music;
	bool hl2 = l2Music.openFromFile("Geometry-Dash_Time-Machine_5.ogg");
	if (hl2) l2Music.setVolume(50);
	sf::Text titleText("QUANTUM MECHANICS", font, 65);
	titleText.setFillColor(sf::Color::White);
	titleText.setOutlineColor(sf::Color::Black);
	titleText.setOutlineThickness(3);
	titleText.setOrigin(titleText.getLocalBounds().width / 2, titleText.getLocalBounds().height / 2);
	titleText.setPosition(windowSize.x / 2, windowSize.y / 2 - 160);
	sf::RectangleShape playB(sf::Vector2f(280, 70));
	playB.setFillColor(sf::Color(50, 200, 50));
	playB.setOrigin(140, 35);
	playB.setPosition(windowSize.x / 2, windowSize.y / 2 - 20);
	sf::Text playT("PLAY", font, 45);
	playT.setFillColor(sf::Color::White);
	playT.setOrigin(playT.getLocalBounds().width / 2, playT.getLocalBounds().height / 2);
	playT.setPosition(windowSize.x / 2, windowSize.y / 2 - 25);
	sf::RectangleShape shopB(sf::Vector2f(280, 70));
	shopB.setFillColor(sf::Color(255, 180, 0));
	shopB.setOrigin(140, 35);
	shopB.setPosition(windowSize.x / 2, windowSize.y / 2 + 70);
	sf::Text shopT("SHOP", font, 45);
	shopT.setFillColor(sf::Color::White);
	shopT.setOrigin(shopT.getLocalBounds().width / 2, shopT.getLocalBounds().height / 2);
	shopT.setPosition(windowSize.x / 2, windowSize.y / 2 + 65);
	sf::Text selT("SELECT LEVEL", font, 55);
	selT.setFillColor(sf::Color::White);
	selT.setOutlineColor(sf::Color::Black);
	selT.setOutlineThickness(3);
	selT.setOrigin(selT.getLocalBounds().width / 2, selT.getLocalBounds().height / 2);
	selT.setPosition(windowSize.x / 2, 150);
	sf::RectangleShape l1B(sf::Vector2f(400, 100));
	l1B.setFillColor(sf::Color(140, 50, 255));
	l1B.setOrigin(200, 50);
	l1B.setPosition(windowSize.x / 2, 300);
	sf::Text l1T("Cube", font, 30);
	l1T.setFillColor(sf::Color::White);
	l1T.setOrigin(l1T.getLocalBounds().width / 2, l1T.getLocalBounds().height / 2);
	l1T.setPosition(windowSize.x / 2, 290);

	sf::RectangleShape l2B(sf::Vector2f(400, 100));
	l2B.setFillColor(sf::Color(50, 200, 200));
	l2B.setOrigin(200, 50);
	l2B.setPosition(windowSize.x / 2, 450);
	sf::Text l2T("Ship", font, 30);
	l2T.setFillColor(sf::Color::White);
	l2T.setOrigin(l2T.getLocalBounds().width / 2, l2T.getLocalBounds().height / 2);
	l2T.setPosition(windowSize.x / 2, 440);

	sf::RectangleShape backB(sf::Vector2f(150, 50));
	backB.setFillColor(sf::Color(150, 50, 50));
	backB.setOrigin(75, 25);
	backB.setPosition(120, 50);
	sf::Text backT("BACK", font, 25);
	backT.setFillColor(sf::Color::White);
	backT.setOrigin(backT.getLocalBounds().width / 2, backT.getLocalBounds().height / 2);
	backT.setPosition(120, 47);
	sf::RectangleShape pauseOv(sf::Vector2f(windowSize.x, windowSize.y));
	pauseOv.setFillColor(sf::Color(0, 0, 0, 180));
	sf::Text pauseTi("PAUSE", font, 60);
	pauseTi.setFillColor(sf::Color::White);
	pauseTi.setOrigin(pauseTi.getLocalBounds().width / 2, pauseTi.getLocalBounds().height / 2);
	pauseTi.setPosition(windowSize.x / 2, 200);

	sf::RectangleShape resB(sf::Vector2f(300, 70));
	resB.setFillColor(sf::Color(50, 200, 50));
	resB.setOrigin(150, 35);
	resB.setPosition(windowSize.x / 2, 320);
	sf::Text resT("RESUME", font, 35);
	resT.setFillColor(sf::Color::White);
	resT.setOrigin(resT.getLocalBounds().width / 2, resT.getLocalBounds().height / 2);
	resT.setPosition(windowSize.x / 2, 315);

	sf::RectangleShape quitB(sf::Vector2f(300, 70));
	quitB.setFillColor(sf::Color(200, 50, 50));
	quitB.setOrigin(150, 35);
	quitB.setPosition(windowSize.x / 2, 420);
	sf::Text quitT("QUIT TO MENU", font, 25);
	quitT.setFillColor(sf::Color::White);
	quitT.setOrigin(quitT.getLocalBounds().width / 2, quitT.getLocalBounds().height / 2);
	quitT.setPosition(windowSize.x / 2, 415);

	sf::RectangleShape player(sf::Vector2f(55, 55));
	player.setFillColor(sf::Color(255, 140, 0));
	player.setOutlineColor(sf::Color(180, 80, 0));
	player.setOutlineThickness(2);
	player.setOrigin(27.5f, 27.5f);
	player.setPosition(200, 592.5f);

	float playerSpeedY = 0;
	float cubeGravity = 3600;
	float shipGravity = 700;
	float currentGravity = cubeGravity;
	float jumpForce = -1050;
	float shipUpForce = -350;
	bool onGround = true;
	bool jumping = false;
	float floorY = 620;
	float ceilingY = 50;
	float playerGroundY = 592.5f;
	float playerRotation = 0;
	float rotationSpeed = 360;

	std::vector<sf::ConvexShape> spikes;
	float spikeSpeed = 600;

	float bgFarSpeed = 20;
	float bgMidSpeed = 50;
	float bgNearSpeed = 100;
	float bpm = 140;
	float beatTime = 60.f / bpm;
	float musicTimer = 0;
	bool musicStarted = false;

	std::vector<LevelObj> level1Data;
	std::vector<LevelObj> level2Data;
	LevelObj objTemp;
	for (int i = 0; i < 30; i++)
	{
		objTemp.beat = 4 + i * 2;
		objTemp.type = (i % 3 == 2) ? 1 : 0;
		objTemp.y = 0;
		level1Data.push_back(objTemp);
	}
	for (float b = 3; b <= 64; b += 1.5f)
	{
		objTemp.beat = b;
		objTemp.type = 2;
		objTemp.y = 0;
		level2Data.push_back(objTemp);
	}

	int currentIndex = 0;
	int score = 0;

	sf::RectangleShape progressBg(sf::Vector2f(400, 20));
	progressBg.setFillColor(sf::Color(40, 40, 40));
	progressBg.setPosition(windowSize.x / 2 - 200, 15);

	sf::RectangleShape progressFill(sf::Vector2f(0, 20));
	progressFill.setFillColor(sf::Color(50, 255, 50));
	progressFill.setPosition(windowSize.x / 2 - 200, 15);

	sf::Text progressText;
	progressText.setFont(font);
	progressText.setCharacterSize(18);
	progressText.setFillColor(sf::Color::White);
	progressText.setPosition(windowSize.x / 2 - 200, 38);

	sf::Text gameOverText("GAME OVER\n Click", font, 55);
	gameOverText.setFillColor(sf::Color::Red);
	gameOverText.setOrigin(gameOverText.getLocalBounds().width / 2, gameOverText.getLocalBounds().height / 2);
	gameOverText.setPosition(windowSize.x / 2, windowSize.y / 2);

	sf::Text winText("YOU WIN!\nClick", font, 55);
	winText.setFillColor(sf::Color::Green);
	winText.setOrigin(winText.getLocalBounds().width / 2, winText.getLocalBounds().height / 2);
	winText.setPosition(windowSize.x / 2, windowSize.y / 2);

	GameState gameState = MENU;
	GameState currentLevel = PLAYING_CUBE;
	GameState previousState = MENU;
	sf::Clock clock;
	if (hmenu) menuMusic.play();

	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds(); //сбрасывает таймер и возвращает время прошедшее с прошлого сброса
		if (deltaTime > 0.05f) deltaTime = 0.05f;
		if (musicStarted && (gameState == PLAYING_CUBE || gameState == PLAYING_SHIP)) musicTimer += deltaTime;

		static float blinkTimer = 0;
		static bool eyesOpen = true;
		if (hasShip && (gameState == PLAYING_SHIP || gameState == PAUSED_SHIP))
		{
			blinkTimer += deltaTime;
			if (blinkTimer > 0.8f)
			{
				blinkTimer = 0;
				eyesOpen = !eyesOpen;
				shipSprite.setTexture(eyesOpen ? shipOpenTex : shipClosedTex);
			}
		}

		sf::Event event;
		while (window.pollEvent(event)) //достаёт одно событие из очереди
		{
			if (event.type == sf::Event::Closed) window.close();

			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
			{
				if (gameState == PLAYING_CUBE)
				{
					previousState = PLAYING_CUBE;
					gameState = PAUSED_CUBE;
					l1Music.pause();
					if (hasPause) pauseSnd.play();
				}
				else if (gameState == PLAYING_SHIP)
				{
					previousState = PLAYING_SHIP;
					gameState = PAUSED_SHIP;
					l2Music.pause();
					if (hasPause) pauseSnd.play();
				}
				else if (gameState == PAUSED_CUBE)
				{
					gameState = PLAYING_CUBE;
					l1Music.play();
					if (hasPause) pauseSnd.play();
				}
				else if (gameState == PAUSED_SHIP)
				{
					gameState = PLAYING_SHIP;
					l2Music.play();
					if (hasPause) pauseSnd.play();
				}
				else if (gameState == GAMEOVER || gameState == WIN)
				{
					gameState = MENU;
					l1Music.stop();
					l2Music.stop();
					musicStarted = false;
					if (hmenu) menuMusic.play();
				}
			}

			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
			{
				sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);

				if (gameState == MENU)
				{
					if (playB.getGlobalBounds().contains(mousePos))
					{
						gameState = LEVEL_SELECT;
						if (hasClick) clickSnd.play();
					}
					if (shopB.getGlobalBounds().contains(mousePos))
					{
						if (hasClick) clickSnd.play();
					}
				}
				else if (gameState == LEVEL_SELECT)
				{
					if (l1B.getGlobalBounds().contains(mousePos))
					{
						currentLevel = PLAYING_CUBE;
						gameState = PLAYING_CUBE;
						currentGravity = cubeGravity;
						player.setPosition(200, playerGroundY);
						playerSpeedY = 0;
						playerRotation = 0;
						player.setRotation(0);
						onGround = true;
						jumping = false;
						spikes.clear();
						score = 0;
						musicTimer = 0;
						currentIndex = 0;
						menuMusic.stop();
						l1Music.stop();
						l1Music.play();
						musicStarted = true;
						if (hasClick) clickSnd.play();
					}
					if (l2B.getGlobalBounds().contains(mousePos))
					{
						currentLevel = PLAYING_SHIP;
						gameState = PLAYING_SHIP;
						currentGravity = shipGravity;
						if (useShip)
						{
							shipSprite.setPosition(200, 350);
							shipSprite.setRotation(0);
						}
						else
						{
							shipRect.setPosition(200, 350);
							shipRect.setRotation(0);
						}
						playerSpeedY = 0;
						spikes.clear();
						score = 0;
						musicTimer = 0;
						currentIndex = 0;
						menuMusic.stop();
						l2Music.stop();
						l2Music.play();
						musicStarted = true;
						if (hasClick) clickSnd.play();
					}
					if (backB.getGlobalBounds().contains(mousePos))
					{
						gameState = MENU;
						if (hasClick) clickSnd.play();
					}
				}
				else if (gameState == PAUSED_CUBE || gameState == PAUSED_SHIP)
				{
					if (resB.getGlobalBounds().contains(mousePos))
					{
						gameState = previousState;
						if (previousState == PLAYING_CUBE) l1Music.play();
						else l2Music.play();
						if (hasClick) clickSnd.play();
					}
					if (quitB.getGlobalBounds().contains(mousePos))
					{
						gameState = MENU;
						l1Music.stop();
						l2Music.stop();
						musicStarted = false;
						if (hmenu) menuMusic.play();
						if (hasClick) clickSnd.play();
					}
				}
				else if (gameState == GAMEOVER || gameState == WIN)
				{
					gameState = currentLevel;
					musicTimer = 0;
					currentIndex = 0;
					spikes.clear();
					score = 0;
					if (currentLevel == PLAYING_CUBE)
					{
						currentGravity = cubeGravity;
						player.setPosition(200, playerGroundY);
						playerSpeedY = 0;
						playerRotation = 0;
						player.setRotation(0);
						onGround = true;
						jumping = false;
						l1Music.stop();
						l1Music.play();
					}
					else
					{
						currentGravity = shipGravity;
						if (useShip)
						{
							shipSprite.setPosition(200, 350);
							shipSprite.setRotation(0);
						}
						else
						{
							shipRect.setPosition(200, 350);
							shipRect.setRotation(0);
						}
						playerSpeedY = 0;
						l2Music.stop();
						l2Music.play();
					}
					musicStarted = true;
					if (hasClick) clickSnd.play();
				}
			}
		}

		if (gameState == PLAYING_CUBE)
		{
			bool jumpPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
				sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
				sf::Mouse::isButtonPressed(sf::Mouse::Left);

			if (jumpPressed && onGround && !jumping)
			{
				playerSpeedY = jumpForce;
				onGround = false;
				jumping = true;
			}
			if (!jumpPressed) jumping = false;

			playerSpeedY += currentGravity * deltaTime;
			player.move(0, playerSpeedY * deltaTime);

			if (!onGround)
			{
				playerRotation += rotationSpeed * deltaTime;
				player.setRotation(playerRotation);
			}

			if (player.getPosition().y >= playerGroundY)
			{
				player.setPosition(player.getPosition().x, playerGroundY);
				playerSpeedY = 0;
				playerRotation = round(playerRotation / 90) * 90;
				player.setRotation(playerRotation);
				onGround = true;
			}

			float currentBeat = musicTimer / beatTime;
			while (currentIndex < (int)level1Data.size() && level1Data[currentIndex].beat <= currentBeat)
			{
				float spawnX = 1350;
				if (level1Data[currentIndex].type == 0)
				{
					sf::ConvexShape spike;
					spike.setPointCount(3);
					spike.setPoint(0, sf::Vector2f(0, 40));
					spike.setPoint(1, sf::Vector2f(20, 0));
					spike.setPoint(2, sf::Vector2f(40, 40));
					spike.setFillColor(sf::Color(10, 10, 10));
					spike.setPosition(spawnX, floorY - 40);
					spikes.push_back(spike);
				}
				else
				{
					for (int i = 0; i < 3; i++)
					{
						sf::ConvexShape spike;
						spike.setPointCount(3);
						spike.setPoint(0, sf::Vector2f(0, 40));
						spike.setPoint(1, sf::Vector2f(20, 0));
						spike.setPoint(2, sf::Vector2f(40, 40));
						spike.setFillColor(sf::Color(10, 10, 10));
						spike.setPosition(spawnX + i * 50, floorY - 40);
						spikes.push_back(spike);
					}
				}
				currentIndex++;
			}

			for (int i = 0; i < (int)spikes.size(); i++)
			{
				spikes[i].move(-spikeSpeed * deltaTime, 0);
				sf::FloatRect playerBounds = player.getGlobalBounds();
				sf::FloatRect spikeBounds = spikes[i].getGlobalBounds();
				sf::FloatRect playerHitbox(playerBounds.left + 6, playerBounds.top + 6, playerBounds.width - 12, playerBounds.height - 12);
				sf::FloatRect spikeHitbox(spikeBounds.left + 6, spikeBounds.top + 3, spikeBounds.width - 12, spikeBounds.height - 6);
				if (playerHitbox.intersects(spikeHitbox))
				{
					gameState = GAMEOVER;
					l1Music.stop();
					musicStarted = false;
					break;
				}
			}

			if (player.getPosition().y >= playerGroundY)
			{
				player.setPosition(player.getPosition().x, playerGroundY);
				playerSpeedY = 0;
				playerRotation = round(playerRotation / 90) * 90;
				player.setRotation(playerRotation);
				onGround = true;
			}
			else onGround = false;

			std::vector<sf::ConvexShape> tempSpikes;
			for (int i = 0; i < (int)spikes.size(); i++)
			{
				if (spikes[i].getPosition().x > -100) tempSpikes.push_back(spikes[i]);
				else score += 10;
			}
			spikes = tempSpikes;

			float progress = (float)currentIndex / level1Data.size();
			progressFill.setSize(sf::Vector2f(400 * progress, 20));
			progressText.setString(std::to_string((int)(progress * 100)) + "%");

			if (currentIndex >= (int)level1Data.size() && spikes.empty())
			{
				gameState = WIN;
				l1Music.stop();
				musicStarted = false;
			}
		}

		if (gameState == PLAYING_SHIP)
		{
			bool flyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
				sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
				sf::Mouse::isButtonPressed(sf::Mouse::Left);

			if (flyPressed) playerSpeedY = shipUpForce;
			else playerSpeedY += shipGravity * deltaTime;

			if (useShip) shipSprite.move(0, playerSpeedY * deltaTime);
			else shipRect.move(0, playerSpeedY * deltaTime);

			float shipAngle = 0;
			if (flyPressed) shipAngle = -20;
			else if (playerSpeedY > -80 && playerSpeedY < 80) shipAngle = 0;
			else if (playerSpeedY >= 80) shipAngle = 25;
			else shipAngle = -10;

			if (useShip) shipSprite.setRotation(shipAngle);
			else shipRect.setRotation(shipAngle);

			float shipY = useShip ? shipSprite.getPosition().y : shipRect.getPosition().y;
			float shipX = useShip ? shipSprite.getPosition().x : shipRect.getPosition().x;
			if (shipY < ceilingY + 40)
			{
				if (useShip) shipSprite.setPosition(shipX, ceilingY + 40);
				else shipRect.setPosition(shipX, ceilingY + 40);
				playerSpeedY = 0;
			}
			if (shipY > floorY - 40)
			{
				if (useShip) shipSprite.setPosition(shipX, floorY - 40);
				else shipRect.setPosition(shipX, floorY - 40);
				playerSpeedY = 0;
			}

			float currentBeat = musicTimer / beatTime;
			while (currentIndex < (int)level2Data.size() && level2Data[currentIndex].beat <= currentBeat)
			{
				float spawnX = 1500;
				float offsetX = 80;

				sf::ConvexShape topSpike;
				topSpike.setPointCount(3);
				topSpike.setPoint(0, sf::Vector2f(0, 0));
				topSpike.setPoint(1, sf::Vector2f(17, 35));
				topSpike.setPoint(2, sf::Vector2f(35, 0));
				topSpike.setFillColor(sf::Color(10, 10, 10));
				topSpike.setPosition(spawnX, ceilingY + 5);
				spikes.push_back(topSpike);

				sf::ConvexShape bottomSpike;
				bottomSpike.setPointCount(3);
				bottomSpike.setPoint(0, sf::Vector2f(0, 35));
				bottomSpike.setPoint(1, sf::Vector2f(17, 0));
				bottomSpike.setPoint(2, sf::Vector2f(35, 35));
				bottomSpike.setFillColor(sf::Color(10, 10, 10));
				bottomSpike.setPosition(spawnX + offsetX, floorY - 35);
				spikes.push_back(bottomSpike);

				currentIndex++;
			}

			for (int i = 0; i < (int)spikes.size(); i++)
			{
				spikes[i].move(-spikeSpeed * deltaTime, 0);
				sf::FloatRect shipBounds = useShip ? shipSprite.getGlobalBounds() : shipRect.getGlobalBounds();
				sf::FloatRect spikeBounds = spikes[i].getGlobalBounds();
				sf::FloatRect shipHitbox(shipBounds.left + shipBounds.width * 0.3f, shipBounds.top + shipBounds.height * 0.3f, shipBounds.width * 0.4f, shipBounds.height * 0.4f);
				sf::FloatRect spikeHitbox(spikeBounds.left + 6, spikeBounds.top + 3, spikeBounds.width - 12, spikeBounds.height - 6);
				if (shipHitbox.intersects(spikeHitbox))
				{
					gameState = GAMEOVER;
					l2Music.stop();
					musicStarted = false;
					break;
				}
			}

			std::vector<sf::ConvexShape> tempSpikes;
			for (int i = 0; i < (int)spikes.size(); i++)
			{
				if (spikes[i].getPosition().x > -100) tempSpikes.push_back(spikes[i]);
				else score += 10;
			}
			spikes = tempSpikes;

			float progress = (float)currentIndex / level2Data.size();
			progressFill.setSize(sf::Vector2f(400 * progress, 20));
			progressText.setString(std::to_string((int)(progress * 100)) + "%");

			if (currentIndex >= (int)level2Data.size() && spikes.empty())
			{
				gameState = WIN;
				l2Music.stop();
				musicStarted = false;
			}
		}

		if (gameState == PLAYING_CUBE || gameState == PLAYING_SHIP)
		{
			float bgFarOffset = bgFarSpeed * musicTimer;
			bgFar.setTextureRect(sf::IntRect((int)(bgFarOffset / bgS) % bgFarTex.getSize().x, 0, windowSize.x / bgS + 1, bgFarTex.getSize().y));
			if (hasMid)
			{
				float bgMidOffset = bgMidSpeed * musicTimer;
				bgMid.setTextureRect(sf::IntRect((int)(bgMidOffset / bgS) % bgMidTex.getSize().x, 0, windowSize.x / bgS + 1, bgMidTex.getSize().y));
			}
			float bgNearOffset = bgNearSpeed * musicTimer;
			bgNear.setTextureRect(sf::IntRect((int)(bgNearOffset / bgS) % bgNearTex.getSize().x, 0, windowSize.x / bgS + 1, bgNearTex.getSize().y));
		}

		window.clear(sf::Color(20, 20, 40));

		if (gameState == MENU)
		{
			window.draw(menuBg);
			sf::RectangleShape darkOverlay(sf::Vector2f(windowSize.x, windowSize.y));
			darkOverlay.setFillColor(sf::Color(0, 0, 0, 100));
			window.draw(darkOverlay);
			window.draw(titleText);
			window.draw(playB);
			window.draw(playT);
			window.draw(shopB);
			window.draw(shopT);
		}
		else if (gameState == LEVEL_SELECT)
		{
			window.draw(menuBg);
			sf::RectangleShape darkOverlay(sf::Vector2f(windowSize.x, windowSize.y));
			darkOverlay.setFillColor(sf::Color(0, 0, 0, 120));
			window.draw(darkOverlay);
			window.draw(selT);
			window.draw(l1B);
			window.draw(l1T);
			window.draw(l2B);
			window.draw(l2T);
			window.draw(backB);
			window.draw(backT);
		}
		else
		{
			window.draw(bgFar);
			if (hasMid) window.draw(bgMid);
			window.draw(bgNear);

			sf::RectangleShape ground(sf::Vector2f(windowSize.x + 100, 200));
			ground.setFillColor(sf::Color(10, 10, 10));
			ground.setPosition(-50, floorY);
			window.draw(ground);

			if (currentLevel == PLAYING_SHIP)
			{
				sf::RectangleShape ceiling(sf::Vector2f(windowSize.x + 100, ceilingY));
				ceiling.setFillColor(sf::Color(10, 10, 10));
				ceiling.setPosition(-50, 0);
				window.draw(ceiling);
			}

			for (int i = 0; i < (int)spikes.size(); i++) window.draw(spikes[i]);

			if (currentLevel == PLAYING_CUBE) window.draw(player);
			else
			{
				if (useShip) window.draw(shipSprite);
				else window.draw(shipRect);
			}

			window.draw(progressBg);
			window.draw(progressFill);
			window.draw(progressText);

			if (gameState == WIN) window.draw(winText);
			if (gameState == GAMEOVER) window.draw(gameOverText);

			if (gameState == PAUSED_CUBE || gameState == PAUSED_SHIP)
			{
				window.draw(pauseOv);
				window.draw(pauseTi);
				window.draw(resB);
				window.draw(resT);
				window.draw(quitB);
				window.draw(quitT);
			}
		}
		window.display();
	}
}
#include "client.h"

#include "button.h"
#include "gui.h"
#include "hexBoard.h"
#include "pane.h"
#include "renderer.h"
#include "textBox.h"
#include "structureWidget.h"
#include "vertex.h"
#include "widget.h"

#include <SDL3/SDL_timer.h>

#include <SDL3/SDL_video.h>
#include <atomic>
#include <future>
#include <cstring>
#include <string_view>

Client::Client()
{
	playerState = PlayerState(0);
	server = Socket();
	ip = "";
	localServer = false;
	localSocket = nullptr;
	queuedRoad = NULL;
	UIMode = NORMAL;
	isMyTurn = false;
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS))
	{
		SDL_Log("Error in init %s\n", SDL_GetError());
	}

	// these need to be before window creation
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	window = SDL_CreateWindow("catan-client", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

	renderer = std::make_unique<Renderer>(window);

	PrepareScenes();

	gui = std::make_unique<Gui>(*renderer, sceneMainMenu);
}

void Client::PrepareScenes()
{
	using namespace UiColors;

	Widget::CreateInfo rootPaneInfo {
		.name = "main-menu-root",
		.anchor = Widget::LayoutOrigin::TOP_LEFT,
		.pivot = Widget::LayoutOrigin::TOP_LEFT,
		.position{ 0, 0 },
		.size{ 640, 480 },
		.bgColor = mainMenuBgColor,
		.cornerRounding = 0.0f
	};
	sceneMainMenu = Pane::Create(rootPaneInfo);

	Widget::CreateInfo titleBannerInfo {
		.name = "main-menu-title-banner",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 50 },
		.size{},
		.bgColor = mainMenuBannerColor,
		.cornerRounding = 0.0f
	};
	auto titleBanner = TextBox::Create(titleBannerInfo);
	sceneMainMenu->AddChild(titleBanner);
	titleBanner->SetText("Catan");
	titleBanner->SetFontSize(72);

	Widget::CreateInfo nameBoxInfo {
		.name = "main-menu-player-name-background",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 160 },
		.size{ 240, 40 },
		.bgColor = { 0.2f, 0.2f, 0.2f, 1.0f },
		.cornerRounding = 0.1f
	};
	auto nameBox = Pane::Create(nameBoxInfo);
	sceneMainMenu->AddChild(nameBox);

	auto submitName = [this](Widget& w) {
		auto& f = static_cast<TextInputField&>(w);
		playerState.setPlayerName(f.GetText());
	};

	Widget::CreateInfo playerNameInfo {
		.name = "main-menu-player-name-field",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 },
		.size{ 220, 32 },
		.bgColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.cornerRounding = 0.0f,
		.focusLostCb = submitName // just submit the name every time you are done typing or click off
	};
	playerNameField = TextInputField::Create(playerNameInfo);
	playerNameField->SetFontSize(20);
	playerNameField->SetMaxLength(64);
	playerNameField->SetPlaceholder("Username");
	playerNameField->SetOnSubmit([this](TextInputField&) {
		gui->ClearFocusedWidget();
	});
	playerNameField->SetOnBlur([this]() {
		if (gui)
			gui->ClearFocusedWidget();
	});
	nameBox->AddChild(playerNameField);

	auto flashOnHover = [](Widget& w) {
		Pane& self = static_cast<Pane&>(w);
		self.SetColor(glm::vec4{1.0});
	};

	auto disableFlash = [=](Widget& w) {
		Pane& self = static_cast<Pane&>(w);
		self.SetColor(mainMenuButtonColor);
	};


	Widget::CreateInfo connectIPBoxInfo {
		.name = "main-menu-connection-ip-background",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 }, 
		.size{ 240, 40 },
		.bgColor = { 0.2f, 0.2f, 0.2f, 1.0f },
		.cornerRounding = 0.1f
	};
	auto ipBox = Pane::Create(connectIPBoxInfo);
	sceneMainMenu->AddChild(ipBox);

	auto submitIP = [this](Widget& w) {
		auto& f = static_cast<TextInputField&>(w);
		ip = f.GetText();
	};

	Widget::CreateInfo connectIPInfo {
		.name = "main-menu-connection-ip-field",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 },
		.size{ 220, 32 },
		.bgColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.cornerRounding = 0.0f,
		.focusLostCb = submitIP // just submit the name every time you are done typing or click off
	};
	connectionIPField = TextInputField::Create(connectIPInfo);
	connectionIPField->SetFontSize(20);
	connectionIPField->SetMaxLength(64);
	connectionIPField->SetPlaceholder("IP");
	connectionIPField->SetOnSubmit([this](TextInputField&) {
		gui->ClearFocusedWidget();
	});
	connectionIPField->SetOnBlur([this]() {
		if (gui)
			gui->ClearFocusedWidget();
	});
	ipBox->AddChild(connectionIPField);

	Widget::CreateInfo portBoxInfo {
		.name = "main-menu-port-background",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 60 }, 
		.size{ 240, 40 },
		.bgColor = { 0.2f, 0.2f, 0.2f, 1.0f },
		.cornerRounding = 0.1f
	};
	auto portBox = Pane::Create(portBoxInfo);
	sceneMainMenu->AddChild(portBox);

	auto submitPort = [this](Widget& w) {
		auto& f = static_cast<TextInputField&>(w);
		std::string port = f.GetText();
		try
		{
			hostPort = std::stoi(port);
		}
		catch (std::invalid_argument const& ex)
		{
			std::cout <<"invalid argument:"<<ex.what()<<std::endl;
			hostPort = -1;
		}
		catch (std::out_of_range const& ex)
		{
			std::cout <<"out of range:"<<ex.what()<<std::endl;
			hostPort = -1;
		}
		return true;
	};

	Widget::CreateInfo portInfo {
		.name = "main-menu-port-field",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 },
		.size{ 220, 32 },
		.bgColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.cornerRounding = 0.0f,
		.focusLostCb = submitPort // just submit the name every time you are done typing or click off
	};
	portField = TextInputField::Create(portInfo);
	portField->SetFontSize(20);
	portField->SetMaxLength(64);
	portField->SetPlaceholder("PORT");
	portField->SetOnSubmit([this](TextInputField&) {
		gui->ClearFocusedWidget();
	});
	portField->SetOnBlur([this]() {
		if (gui)
			gui->ClearFocusedWidget();
	});
	portBox->AddChild(portField);

	Widget::CreateInfo connectButtonInfo {
		.name = "main-menu-connect-widget",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ -50, 50 },
		.size{},
		.bgColor = mainMenuButtonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto connectButton = TextBox::Create(connectButtonInfo);
	portBox->AddChild(connectButton);
	connectButton->SetText("Connect");
	connectButton->SetFontSize(36);
	connectButton->SetPressFunction([this](Button&) {
		playerState.setPlayerName(playerNameField->GetText());
		ip = connectionIPField->GetText();
		//default port
		int ret = 1;
		if(hostPort <= 0)
			return false;
		ret = ConnectToServer(ip.c_str(), std::to_string(hostPort).c_str());
		if(ret != 0)
			return false;

		gui->SetRoot(sceneInGame);
		return true;
	});

	//============================================
	Widget::CreateInfo hostButtonInfo {
		.name = "main-menu-host-widget",
		.anchor = Widget::LayoutOrigin::MIDDLE_RIGHT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 20, 0 },
		.size{},
		.bgColor = mainMenuButtonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto hostButton = TextBox::Create(hostButtonInfo);
	connectButton->AddChild(hostButton);
	hostButton->SetText("Host");
	hostButton->SetFontSize(36);
	hostButton->SetPressFunction([this](Button&) { 
		//default port
		int ret = 1;
		if(hostPort <= 0)
			return false;
		ret = SpawnServer(hostPort); 
		if(ret != 0)
			return false;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		ret = ConnectToServer("127.0.0.1", std::to_string(hostPort).c_str());
		if(ret != 0){
			localSocket->send("QUIT\n");
			// if the server is still running wait for it
			if(serverThread->joinable())
			{
				std::cout<<"stopping server"<<std::endl;
				serverThread->join();
				serverThread = NULL;
			}
			return false;
		}

		gui->SetRoot(sceneInGame);
		return true;
	});

	auto exitFn = [this](Button&) {
		std::cout << "exit\n";
		Stop();
	};

	Widget::CreateInfo exitButtonTextInfo{
		.name = "main-menu-exit-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 400 },
		.size{},
		.bgColor = mainMenuButtonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto exitButton= TextBox::Create(exitButtonTextInfo);
	sceneMainMenu->AddChild(exitButton);
	exitButton->SetText("Exit");
	exitButton->SetFontSize(36);
	exitButton->SetPressFunction(exitFn);

	Widget::CreateInfo inGameRootInfo {
		.name = "in-game-root",
		.anchor = Widget::LayoutOrigin::TOP_LEFT,
		.pivot = Widget::LayoutOrigin::TOP_LEFT,
		.position{ 0, 0 },
		.size{ 640, 480 },
		.bgColor = inGameBgColor,
		.cornerRounding = 0.0f
	};
	sceneInGame = Pane::Create(inGameRootInfo);

	Widget::CreateInfo boardInfo {
		.name = "in-game-board",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 },
		.size{},
		.bgColor = inGameBgColor,
		.cornerRounding = 0.0f
	};
	boardWidget = HexBoard::Create(boardInfo, &board, 70, UiColors::boardTileColor);
	sceneInGame->AddChild(boardWidget);

	boardWidget->SetPressCallback([this](HexBoard& board, const HexBoardHit& hit) {
		switch (hit.kind)
		{
			case HexHitKind::Vertex:
				if (hit.vertexObject)
				{
					
					auto pos = board.AbsoluteVertexPosition(hit.vertex);
					std::cout << "vertex pressed: " << hit.vertexObject->getRow() << "," << hit.vertexObject->getColumn() << '\n';
					
					if(hit.vertexObject->getOwnerId() == -1){
						if(setupSettlement){
							
							std::cout<<"build setup settlement"<<std::endl;
							buildSetupSettlement(*hit.vertexObject);
							setupSettlement = false;
						}
						else if(UIMode == PLACE_SETTLEMENT)
						{
							std::cout<<"build settlement"<<std::endl;
							buildSettlement(*hit.vertexObject);
							UIMode = NORMAL;
						}
					
					}
					else if(UIMode == PLACE_CITY && hit.vertexObject->getOwnerId() == playerState.getPlayerId())
					{
						std::cout<<"build city"<<std::endl;
						buildCity(*hit.vertexObject);
						UIMode = NORMAL;
					}
				}
				break;
			case HexHitKind::Edge:
				if (hit.edgeObject){
					std::cout << "edge pressed: " << hit.edgeObject->getRow() << ","
							  << hit.edgeObject->getColumn() << '\n';
					if(hit.edgeObject->getOwnerId() == -1){
						if(setupRoad){
							
							std::cout<<"build setup road"<<std::endl;
							buildSetupRoad(*hit.edgeObject);
							setupRoad = false;
						}
						else if(UIMode == PLACE_ROAD) // TODO: NORMAL for testing but implement PLACE_ROAD ui mode switching
						{
							buildRoad(*hit.edgeObject);
							UIMode = NORMAL;
						}
						else if(UIMode == ROAD_CARD)
						{
							if(queuedRoad == NULL)
							{
								queuedRoad = hit.edgeObject;
							}
							else
							{
								doRoadBuilding(*hit.edgeObject,*queuedRoad);
								queuedRoad = NULL;
								UIMode = NORMAL;
							}
						}
					}
				}
				break;
			case HexHitKind::Tile:
				if (hit.tile){
					std::cout << "tile pressed: " << hit.tile->getIndex() << '\n';
					if(UIMode == DO_KNIGHT)
					{

						if(knight_target != -1){
							doKnight(hit.tile->getIndex(), knight_target);
							knight_index = -1;
							knight_target = -1;

						}
						else
						{
							knight_index = hit.tile->getIndex();
						}

					}
				}
				break;
			default:
				break;
		}
	});
	PrepareMoveMenu();
	PreparePlayerMenu();
	PrepareCardMenu();
	PrepareChatMenu();
	Widget::CreateInfo gameExitButtonTextInfo{
		.name = "game-exit-button",
		.anchor = Widget::LayoutOrigin::TOP_LEFT,
		.pivot = Widget::LayoutOrigin::TOP_LEFT,
		.position{ 0, 0 },
		.size{},
		.bgColor = mainMenuButtonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto gameExitButton= TextBox::Create(gameExitButtonTextInfo);
	sceneInGame->AddChild(gameExitButton);
	gameExitButton->SetText("Exit");
	gameExitButton->SetFontSize(36);
	gameExitButton->SetPressFunction(exitFn);
	
	Widget::CreateInfo startButtonTextInfo{
		.name = "game-start-button",
		.anchor = Widget::LayoutOrigin::TOP_LEFT,
		.pivot = Widget::LayoutOrigin::TOP_LEFT,
		.position{ 0, 50 },
		.size{},
		.bgColor = mainMenuButtonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto startButton= TextBox::Create(startButtonTextInfo);
	sceneInGame->AddChild(startButton);
	startButton->SetText("");
	startButton->SetFontSize(36);
	startButton->SetPressFunction([this](Button&){startGame();});//function checks if there is a local server
}

void Client::PreparePlayerMenu()
{
	Widget::CreateInfo playerMenuInfo {
		.name = "player-menu-board",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0 },
		.size{ 400, 60},
		.bgColor = {0,0,0,0.5},
		.cornerRounding = 0.1f
	};
	playerMenu = Pane::Create(playerMenuInfo);
	sceneInGame->AddChild(playerMenu);
	for ( int i = 0; i < 4; i++)
	{
		Widget::CreateInfo playerInfo {
		.name = "player-"+std::to_string(i)+"-background",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ i * 100 + 10, 0 },
		.size{ 80, 40},
		.bgColor = {1,1,1,0},
		.cornerRounding = 0.1f
		};
		Widget::CreateInfo playerTextInfo {
		.name = "player-"+std::to_string(i)+"-text",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0 },
		.size{},
		.bgColor = {playerColors[i],1},
		.cornerRounding = 0.1f
		};
		auto playerDisplay = Pane::Create(playerInfo);
		auto playerText = TextBox::Create(playerTextInfo);
		playerMenu->AddChild(playerDisplay);
		playerDisplay->AddChild(playerText);
		playerText->SetText("P:"+std::to_string(i));
		playerText->SetPressFunction([=](Button&){ 
				if(UIMode == DO_KNIGHT)
				{
					if(knight_index == -1){
						knight_target = i;
					}
					else
					{
						doKnight(knight_index,i);
						knight_target = -1;
						knight_index = -1;
						UIMode = NORMAL;
					}
				}
				});
		playerText->SetFontSize(24);

		Widget::CreateInfo playerScoreInfo {
            .name = "player-"+std::to_string(i)+"-score",
            .anchor = Widget::LayoutOrigin::CENTER,
            .pivot = Widget::LayoutOrigin::CENTER,
            .position{ 0, 40 },
            .size{ 0, 0},
            .bgColor = {1,1,1,0},
		};
        auto scoreText = TextBox::Create(playerScoreInfo);
        scoreText->SetFontSize(24);
        scoreText->SetText("0");
        playerDisplay->AddChild(scoreText);
        playerVictoryPoints[i] = scoreText.get();
	}
}
void Client::PrepareCardMenu()
{
	Widget::CreateInfo cardMenuInfo {
		.name = "card-menu-board",
		.anchor = Widget::LayoutOrigin::BOTTOM_CENTER,
		.pivot = Widget::LayoutOrigin::BOTTOM_CENTER,
		.position{ 50, 0 },
		.size{ 500, 100},
		.bgColor = {0,0,0,0.5},
		.cornerRounding = 0.0f
	};

	glm::vec4 resourceBgColor = {1,1,0,0.8};
	glm::vec4 resourceTextColor = {0,0,0,1};

	cardMenu = Pane::Create(cardMenuInfo);
	sceneInGame->AddChild(cardMenu);
	Widget::CreateInfo ResourceMenuInfo {
		.name = "resource-menu-board",
		.anchor = Widget::LayoutOrigin::BOTTOM_LEFT,
		.pivot = Widget::LayoutOrigin::BOTTOM_LEFT,
		.position{ 0, 0 },
		.size{ 200, 150},
		.bgColor = {0,0,0,0.8},
		.cornerRounding = 0.1f
	};
	auto resourceMenu = Pane::Create(ResourceMenuInfo);
	sceneInGame->AddChild(resourceMenu);
	Widget::CreateInfo woodPaneInfo {
		.name = "resource-wood-pane",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 5 },
		.size{ 150, 25},
		.bgColor = resourceBgColor,
		.cornerRounding = 0.1f
	};
	auto woodPane = Pane::Create(woodPaneInfo);
	resourceMenu->AddChild(woodPane);
	Widget::CreateInfo brickPaneInfo {
		.name = "resource-brick-pane",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 35 },
		.size{ 150, 25},
		.bgColor = resourceBgColor,
		.cornerRounding = 0.1f
	};
	auto brickPane = Pane::Create(brickPaneInfo);
	resourceMenu->AddChild(brickPane);
	Widget::CreateInfo wheatPaneInfo {
		.name = "resource-wheat-pane",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 65 },
		.size{ 150, 25},
		.bgColor = resourceBgColor,
		.cornerRounding = 0.1f
	};
	auto wheatPane = Pane::Create(wheatPaneInfo);
	resourceMenu->AddChild(wheatPane);
	Widget::CreateInfo sheepPaneInfo {
		.name = "resource-sheep-pane",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 95 },
		.size{ 150, 25},
		.bgColor = resourceBgColor,
		.cornerRounding = 0.1f
	};
	auto sheepPane = Pane::Create(sheepPaneInfo);
	resourceMenu->AddChild(sheepPane);
	Widget::CreateInfo orePaneInfo {
		.name = "resource-ore-pane",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 125 },
		.size{ 150, 25},
		.bgColor = resourceBgColor,
		.cornerRounding = 0.1f
	};
	auto orePane = Pane::Create(orePaneInfo);
	resourceMenu->AddChild(orePane);

	Widget::CreateInfo woodTextInfo {
		.name = "resource-wood-pane",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = resourceTextColor,
		.cornerRounding = 0.1f
	};
	auto woodText = TextBox::Create(woodTextInfo);
	woodPane->AddChild(woodText);
	Widget::CreateInfo brickTextInfo {
		.name = "resource-brick-text",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = resourceTextColor,
		.cornerRounding = 0.1f
	};
	auto brickText = TextBox::Create(brickTextInfo);
	brickPane->AddChild(brickText);
	Widget::CreateInfo wheatTextInfo {
		.name = "resource-wheat-text",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = resourceTextColor,
		.cornerRounding = 0.1f
	};
	auto wheatText = TextBox::Create(wheatTextInfo);
	wheatPane->AddChild(wheatText);
	Widget::CreateInfo sheepTextInfo {
		.name = "resource-sheep-text",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = resourceTextColor,
		.cornerRounding = 0.1f
	};
	auto sheepText = TextBox::Create(sheepTextInfo);
	sheepPane->AddChild(sheepText);
	Widget::CreateInfo oreTextInfo {
		.name = "resource-ore-text",
		.anchor = Widget::LayoutOrigin::CENTER,
		.pivot = Widget::LayoutOrigin::CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = resourceTextColor,
		.cornerRounding = 0.1f
	};
	auto oreText = TextBox::Create(oreTextInfo);
	orePane->AddChild(oreText);
	woodText->SetText("Wood: "+std::to_string(playerState.getResource(Tile::Resource::LUMBER)));
	sheepText->SetText("Wool: "+std::to_string(playerState.getResource(Tile::Resource::WOOL)));
	wheatText->SetText("Grain: "+std::to_string(playerState.getResource(Tile::Resource::GRAIN)));
	brickText->SetText("Brick: "+std::to_string(playerState.getResource(Tile::Resource::BRICK)));
	oreText->SetText("Ore: "+std::to_string(playerState.getResource(Tile::Resource::ORE)));

	woodText->SetPressFunction([this](Button&){resourceSelect(Tile::Resource::LUMBER);});
	sheepText->SetPressFunction([this](Button&){resourceSelect(Tile::Resource::WOOL);});
	wheatText->SetPressFunction([this](Button&){resourceSelect(Tile::Resource::GRAIN);});
	brickText->SetPressFunction([this](Button&){resourceSelect(Tile::Resource::BRICK);});
	oreText->SetPressFunction([this](Button&){resourceSelect(Tile::Resource::ORE);});


	glm::vec4 cardTextColor = {0,0,0,1};
	glm::vec4 cardBgColor = {1,1,1,0.5};

	Widget::CreateInfo inventionPaneInfo {
		.name = "invention-card-pane",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 0, 0 },
		.size{ 100, 100},
		.bgColor = cardBgColor,
		.cornerRounding = 0.1f
	};
	auto inventionPane = Pane::Create(inventionPaneInfo);
	cardMenu->AddChild(inventionPane);
	Widget::CreateInfo inventionTextInfo {
		.name = "invention-card-text",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = cardTextColor,
		.cornerRounding = 0.1f
	};
	auto inventionText = TextBox::Create(inventionTextInfo);
	inventionTextInfo.name = "invention-count";
	inventionTextInfo.anchor = Widget::LayoutOrigin::BOTTOM_RIGHT;
	inventionTextInfo.pivot = Widget::LayoutOrigin::BOTTOM_RIGHT;
	auto inventionCount = TextBox::Create(inventionTextInfo);
	inventionPane->AddChild(inventionText);
	inventionPane->AddChild(inventionCount);
	inventionText->SetText("Invention");
	inventionText->SetFontSize(22);
	inventionText->SetPressFunction([this](Button&) {UIMode = DO_INVENTION;});
	inventionCount->SetFontSize(30);
	inventionCount->SetText("x"+std::to_string(playerState.getDevCardCount(Card::Action::YEAR_OF_PLENTY)));

	Widget::CreateInfo knightPaneInfo {
		.name = "knight-card-pane",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 100, 0 },
		.size{ 100, 100},
		.bgColor = cardBgColor,
		.cornerRounding = 0.1f
	};
	auto knightPane = Pane::Create(knightPaneInfo);
	cardMenu->AddChild(knightPane);
	Widget::CreateInfo knightTextInfo {
		.name = "knight-card-text",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = cardTextColor,
		.cornerRounding = 0.1f
	};
	auto knightText = TextBox::Create(knightTextInfo);
	knightTextInfo.name = "knight-count";
	knightTextInfo.anchor = Widget::LayoutOrigin::BOTTOM_RIGHT;
	knightTextInfo.pivot = Widget::LayoutOrigin::BOTTOM_RIGHT;
	auto knightCount = TextBox::Create(knightTextInfo);
	knightPane->AddChild(knightText);
	knightPane->AddChild(knightCount);
	knightText->SetText("Knight");
	knightText->SetFontSize(22);
	knightText->SetPressFunction([this](Button&) {UIMode = DO_KNIGHT;});
	knightCount->SetFontSize(30);
	knightCount->SetText("x"+std::to_string(playerState.getDevCardCount(Card::Action::KNIGHT)));

	Widget::CreateInfo roadPaneInfo {
		.name = "road-card-pane",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 200, 0 },
		.size{ 100, 100},
		.bgColor = cardBgColor,
		.cornerRounding = 0.1f
	};
	auto roadPane = Pane::Create(roadPaneInfo);
	cardMenu->AddChild(roadPane);
	Widget::CreateInfo roadTextInfo {
		.name = "road-card-text",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = cardTextColor,
		.cornerRounding = 0.1f
	};
	auto roadText = TextBox::Create(roadTextInfo);
	roadTextInfo.name = "road-count";
	roadTextInfo.anchor = Widget::LayoutOrigin::BOTTOM_RIGHT;
	roadTextInfo.pivot = Widget::LayoutOrigin::BOTTOM_RIGHT;
	auto roadCount = TextBox::Create(roadTextInfo);
	roadPane->AddChild(roadText);
	roadPane->AddChild(roadCount);
	roadText->SetText("Road");
	roadText->SetFontSize(22);
	roadText->SetPressFunction([this](Button&) {UIMode = ROAD_CARD;});
	roadCount->SetFontSize(30);
	roadCount->SetText("x"+std::to_string(playerState.getDevCardCount(Card::Action::ROAD_BUILDING)));

	Widget::CreateInfo monopolyPaneInfo {
		.name = "monopoly-card-pane",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 300, 0 },
		.size{ 100, 100},
		.bgColor = cardBgColor,
		.cornerRounding = 0.1f
	};
	auto monopolyPane = Pane::Create(monopolyPaneInfo);
	cardMenu->AddChild(monopolyPane);
	Widget::CreateInfo monopolyTextInfo {
		.name = "monopoly-card-text",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = cardTextColor,
		.cornerRounding = 0.1f
	};
	auto monopolyText = TextBox::Create(monopolyTextInfo);
	monopolyTextInfo.name = "monopoly-count";
	monopolyTextInfo.anchor = Widget::LayoutOrigin::BOTTOM_RIGHT;
	monopolyTextInfo.pivot = Widget::LayoutOrigin::BOTTOM_RIGHT;
	auto monopolyCount = TextBox::Create(monopolyTextInfo);
	monopolyPane->AddChild(monopolyText);
	monopolyPane->AddChild(monopolyCount);
	monopolyText->SetText("Monopoly");
	monopolyText->SetFontSize(22);
	monopolyText->SetPressFunction([this](Button&) {UIMode = MONOPOLY;});

	monopolyCount->SetFontSize(30);
	monopolyCount->SetText("x"+std::to_string(playerState.getDevCardCount(Card::Action::MONOPOLY)));

	Widget::CreateInfo victoryPaneInfo {
		.name = "victory-card-pane",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 400, 0 },
		.size{ 100, 100},
		.bgColor = cardBgColor,
		.cornerRounding = 0.1f
	};
	auto victoryPane = Pane::Create(victoryPaneInfo);
	cardMenu->AddChild(victoryPane);
	Widget::CreateInfo victoryTextInfo {
		.name = "victory-card-text",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0},
		.size{ },
		.bgColor = cardTextColor,
		.cornerRounding = 0.1f
	};
	auto victoryText = TextBox::Create(victoryTextInfo);
	victoryTextInfo.name = "victory-count";
	victoryTextInfo.anchor = Widget::LayoutOrigin::BOTTOM_RIGHT;
	victoryTextInfo.pivot = Widget::LayoutOrigin::BOTTOM_RIGHT;
	auto victoryCount = TextBox::Create(victoryTextInfo);
	victoryPane->AddChild(victoryText);
	victoryPane->AddChild(victoryCount);
	victoryText->SetText("Victory");
	victoryText->SetFontSize(22);
	victoryText->SetPressFunction([this](Button&) {doVictoryCard();});
	victoryCount->SetFontSize(30);
	victoryCount->SetText("x"+std::to_string(playerState.getDevCardCount(Card::Action::VICTORY_POINT)));

}

void Client::PrepareChatMenu()
{
	Widget::CreateInfo chatMenuInfo {
		.name = "chat-menu-board",
		.anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
		.pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
		.position{ 0, 0 },
		.size{ 150, 100},
		.bgColor = {0,0,0,0.5},
		.cornerRounding = 0.0f
	};
	chatMenu = Pane::Create(chatMenuInfo);
	sceneInGame->AddChild(chatMenu);
}

void Client::PrepareMoveMenu()
{

	glm::vec4 buttonColor = {0.8,0.8,0,1};
	//glm::vec4 buttonUnavailColor = {0.1,0.2,1,1};
	glm::vec4 buttonHoverColor = {1,0,0,0.6};
	auto flashOnHover = [=](Widget& w) {
		Pane& self = static_cast<Pane&>(w);
		self.SetColor(buttonHoverColor);
	};

	auto disableFlash = [=](Widget& w) {
		Pane& self = static_cast<Pane&>(w);
		self.SetColor(buttonColor);
	};

	Widget::CreateInfo moveMenuInfo {
		.name = "move-menu-board",
		.anchor = Widget::LayoutOrigin::MIDDLE_RIGHT,
		.pivot = Widget::LayoutOrigin::MIDDLE_RIGHT,
		.position{ 0, 0 },
		.size{ 150, 250},
		.bgColor = {0,0,0,0.7},
		.cornerRounding = 0.1f
	};
	moveMenu = Pane::Create(moveMenuInfo);
	sceneInGame->AddChild(moveMenu);

    auto stayHighlighted = [=, this](Widget& w, float dt) {
        auto& p = static_cast<Pane&>(w);
        if (this->UIMode == PLACE_ROAD)
            p.SetColor(buttonHoverColor);
        else if (!w.hovered)
            p.SetColor(buttonColor);
    };

	Widget::CreateInfo buildRoadButtonTextInfo{
		.name = "main-menu-buildRoad-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 0 },
		.size{},
		.bgColor = buttonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash,
        .updateCb = stayHighlighted
	};
	auto buildRoadButton= TextBox::Create(buildRoadButtonTextInfo);
	moveMenu->AddChild(buildRoadButton);
	buildRoadButton->SetText("Build Road");
	buildRoadButton->SetFontSize(28);
	buildRoadButton->SetPressFunction([this](Button&) { UIMode=PLACE_ROAD;});

    auto stayHighlighted2 = [=, this](Widget& w, float dt) {
        auto& p = static_cast<Pane&>(w);
        if (this->UIMode == PLACE_SETTLEMENT)
            p.SetColor(buttonHoverColor);
        else if (!w.hovered)
            p.SetColor(buttonColor);
    };

	Widget::CreateInfo buildSettlementButtonTextInfo{
		.name = "build-settlement-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 40 },
		.size{},
		.bgColor = buttonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash,
        .updateCb = stayHighlighted2
	};
	auto buildSettlementButton= TextBox::Create(buildSettlementButtonTextInfo);
	moveMenu->AddChild(buildSettlementButton);
	buildSettlementButton->SetText("    Build\nSettlement");
	buildSettlementButton->SetFontSize(24);
	buildSettlementButton->SetPressFunction([this](Button&) { UIMode=PLACE_SETTLEMENT;});

    auto stayHighlighted3 = [=, this](Widget& w, float dt) {
        auto& p = static_cast<Pane&>(w);
        if (this->UIMode == PLACE_CITY)
            p.SetColor(buttonHoverColor);
        else if (!w.hovered)
            p.SetColor(buttonColor);
    };

	Widget::CreateInfo buildCityButtonTextInfo{
		.name = "build-city-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 100 },
		.size{},
		.bgColor = buttonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash,
        .updateCb = stayHighlighted3
	};
	auto buildCityButton= TextBox::Create(buildCityButtonTextInfo);
	moveMenu->AddChild(buildCityButton);
	buildCityButton->SetText("Build City");
	buildCityButton->SetFontSize(28);
	buildCityButton->SetPressFunction([this](Button&) { UIMode=PLACE_CITY;});

	Widget::CreateInfo buildDevelopmentCardButtonTextInfo{
		.name = "build-development-card-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 150 },
		.size{},
		.bgColor = buttonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto buildDevelopmentCardButton= TextBox::Create(buildDevelopmentCardButtonTextInfo);
	moveMenu->AddChild(buildDevelopmentCardButton);
	buildDevelopmentCardButton->SetText("Buy Card");
	buildDevelopmentCardButton->SetFontSize(28);
	buildDevelopmentCardButton->SetPressFunction([this](Button&) { UIMode=NORMAL;buildDevelopmentCard();});
	
	Widget::CreateInfo passButtonTextInfo{
		.name = "pass-button",
		.anchor = Widget::LayoutOrigin::TOP_CENTER,
		.pivot = Widget::LayoutOrigin::TOP_CENTER,
		.position{ 0, 200 },
		.size{},
		.bgColor = buttonColor,
		.cornerRounding = 0.0f,
		.hoverEnteredCb = flashOnHover,
		.hoverExitedCb = disableFlash
	};
	auto passButton= TextBox::Create(passButtonTextInfo);
	moveMenu->AddChild(passButton);
	passButton->SetText("Pass");
	passButton->SetFontSize(28);
	passButton->SetPressFunction([this](Button&) { passTurn();});
}


void Client::refreshCardMenu()
{

	auto children = sceneInGame->children;
	for(int i = 0; i<(int)children.size();i++){
		if(children.at(i)->name == "resource-menu-board")
		{
			children = children.at(i)->children;
		}
	}
	for(int i = 0; i<(int)children.size();i++){
		std::string text = "";
		if(children.at(i)->name == "resource-wood-pane")
		{
			text = "Wood: "+std::to_string(playerState.getResource(Tile::Resource::LUMBER));
		}
		else if(children.at(i)->name == "resource-brick-pane")
		{
			text = "Brick: "+std::to_string(playerState.getResource(Tile::Resource::BRICK));
		}
		else if(children.at(i)->name == "resource-sheep-pane")
		{
			text = "Wool: "+std::to_string(playerState.getResource(Tile::Resource::WOOL));
		}
		else if(children.at(i)->name == "resource-ore-pane")
		{
			text = "Ore: "+std::to_string(playerState.getResource(Tile::Resource::ORE));
		}
		else if(children.at(i)->name == "resource-wheat-pane")
		{
			text ="Grain: "+std::to_string(playerState.getResource(Tile::Resource::GRAIN));
		}

		if(text != "")
		{
			static_cast<TextBox*>(children.at(i)->children.at(0).get())->SetText(text);
		}
	}

	const Card::Action cardActions[] = {
		Card::Action::YEAR_OF_PLENTY,
		Card::Action::KNIGHT,
		Card::Action::ROAD_BUILDING,
		Card::Action::MONOPOLY,
		Card::Action::VICTORY_POINT
	};
	const char* countNames[] = {
		"invention-count",
		"knight-count",
		"road-count",
		"monopoly-count",
		"victory-count"
	};
	for (const auto& pane : cardMenu->children)
	{
		for (const auto& child : pane->children)
		{
			for (size_t i = 0; i < 5; ++i)
			{
				if (child->name == countNames[i])
				{
					static_cast<TextBox*>(child.get())->SetText(
						"x" + std::to_string(playerState.getDevCardCount(cardActions[i])));
				}
			}
		}
	}
}


void Client::resourceSelect(Tile::Resource r)
{
	if(UIMode == DO_INVENTION){
		if(invention_r1 != Tile::Resource::NONE){
			doYearOfPlenty(invention_r1, r);
			invention_r1 = Tile::Resource::NONE;
			UIMode = NORMAL;
		}
		else
		{
			invention_r1 = r;
		}
	}
	else if(UIMode == MONOPOLY){
		doMonopoly(r);
		UIMode = NORMAL;
	}
}

// TODO: show remaining structures in gui somewhere
void Client::refreshBoardDisplay()
{
	boardWidget->PopulateTiles();
	boardWidget->ClearStructures();
	boardWidget->RefreshTileNumbers();

	for (const auto& row : board.getEdges())
	{
		for (const auto& edge : row)
		{
			if (!edge.isOccupied())
				continue;

			const auto v1 = edge.getVertex1();
			const auto v2 = edge.getVertex2();

			const auto id = boardWidget->ToHexVertexId(v1->getRow(), v1->getColumn());
			const auto p1 = boardWidget->VertexPosition(id); // relative position from the center of the board

			const auto id2 = boardWidget->ToHexVertexId(v2->getRow(), v2->getColumn());
			const auto p2 = boardWidget->VertexPosition(id2); 

			const auto dir = p2 - p1;
			
			const auto pos = dir * 0.5f + p1;
			const auto rotationAngle = std::atan2(-dir.y, dir.x);

			const int myId = edge.getOwnerId();

			Widget::CreateInfo roadWidgetInfo {
				.name = std::format("road-widget-{}-{}-team:{}", edge.getRow(), edge.getColumn(), myId),
				.anchor = Widget::LayoutOrigin::CENTER, // it's relative from the center (coords can be negative)
				.pivot = Widget::LayoutOrigin::CENTER,
				.position = pos,
				.size{ glm::length(dir), 4 },
				.cornerRounding = 0.0f,
			    .rotation = rotationAngle
			};
			auto roadWidget = StructureWidget::Create(roadWidgetInfo, myId, BuildingType::ROAD);
			boardWidget->AddChild(roadWidget);
		}
	}

    for (const auto& row : board.getVertices())
    {
        for (const auto& vertex : row)
        {
			if (vertex->getOwnerId() == -1) // TODO: isOccupied currently doesn't work because the building type isn't set server side I think - Collin O
				continue;

            const auto id = boardWidget->ToHexVertexId(vertex->getRow(), vertex->getColumn());
            const auto pos = boardWidget->VertexPosition(id); // relative position from the center of the board

			const int myId = vertex->getOwnerId();
			auto type = vertex->getBuildingType();
			Widget::CreateInfo settlementWidgetInfo {
				.name = std::format("{}-widget-{}-{}-team:{}",type==BuildingType::SETTLEMENT?"settlement":"city", vertex->getRow(), vertex->getColumn(), myId),
				.anchor = Widget::LayoutOrigin::CENTER, // it's relative from the center (coords can be negative)
				.pivot = Widget::LayoutOrigin::CENTER,
				.position = pos,
				.size{ 10, 10 },
				.cornerRounding = 0.0f
			};
			auto settlementWidget = StructureWidget::Create(settlementWidgetInfo, myId, type);
			boardWidget->AddChild(settlementWidget);

        }
    }

	std::array<int,4> vps = board.getVictoryPoints();
	for(int i = 0; i<4;i++){
		std::cout<<vps[i]<<std::endl;
		playerVictoryPoints[i]->SetText(std::to_string(vps[i]));
	}
}

Client::~Client()
{
	std::cout << "Client Destructor" << std::endl;
	if(localServer)
	{
		// if the server is still running wait for it
		if(serverThread != NULL && serverThread->joinable())
		{
			serverThread->join();
			serverThread = NULL;
		}
		delete serverThread;
		if(localSocket != nullptr)
		{
			delete localSocket;
		}
		std::cout << "delete server thread" << std::endl;
	}
}

//int StartServer(Socket *adminSock, int port)
#ifdef linux
int StartServer(int adminSock, int port)
#endif
#ifdef _WIN32 
int StartServer(SOCKET adminSock, int port)
#endif
{
	std::cout << "thread running"<<adminSock<<port<<std::endl;
	std::cout << "========================================="<<std::endl;
	Server serverObj = Server();
	serverObj.setAdminSocket(adminSock);
	serverObj.init(std::to_string(port).c_str());
	serverObj.MainLoop();
	std::cout << "thread done"<<serverObj<<std::endl;

	return 0;
}

int Client::SpawnServer(int _hostPort)
{
	localServer = true;
	//set start button visible
	for(int i = 0; i< (int)sceneInGame->children.size(); ++i){
		if(sceneInGame->children.at(i)->name == "game-start-button")
		{
			static_cast<TextBox*>(sceneInGame->children.at(i).get())->SetText("Start");
		}
	}
	hostPort = _hostPort;
	std::cout << hostPort << '\n';
	std::cout << "Spawning Server" << std::endl;

	localSocket = new Socket();
	clientSocket = new Socket();

	localSocket->socketPair(clientSocket);

	serverThread = new std::thread(StartServer, clientSocket->getFD(), hostPort);
	std::cout << "=========================================" << std::endl;

	return 0;
}

int Client::ConnectToServer(const char* ip_, const char* port)
{
	
	if(server.Connected())
	{
	
		std::cout<<"ConnectToServer: already connected"<<std::endl;
		return 1;
	}
	int ret = server.socket();
	if(ret == -1)
	{
		std::cout<<"ConnectToServer: socket creation failed"<<std::endl;
		return 1;
	}
	ret = server.connect(ip_, port);
	if(ret != 0)
	{
		server.close();
		std::cout<<"ConnectToServer: connect failed"<<std::endl;
		return 1;
	}
	//handshake
	char buff[1025];
	std::memset(buff,0,1025);
	int revent = 0;
	ret = server.poll(POLLRDNORM, &revent, 60000);// one minute timeout
	if( ret == 1 && revent == POLLRDNORM)
	{
		int read = server.recv(buff,1024);
		std::string message = buff;
		if((int)message.size() != read || message.compare("ACCEPTED\n")!=0)
		{
			std::cout<<"recieved:"<<buff<<"\n expected: ACCEPTED"<<std::endl;
			server.close();
			return 1;
		}
	}
	else
	{
		std::cout<<"recieved:"<<buff<<"\n expected: ACCEPTED"<<std::endl;
		server.close();
		return 1;
	}
	//send player name
	
	requiredDiscardCount = 0;
	robberPlayerId = -1;
	std::string msg = "PLAYER: "+playerState.getPlayerName()+"\n";
	msg[7] = (uint8_t)playerState.getPlayerName().size();
	server.send(msg);
	
	return 0;
}

std::atomic<bool> inputReady = false;

int asyncReadCin(std::mutex* mut, std::string* output)
{
	std::lock_guard<std::mutex> guard(*mut);
	char buff[257];
	buff[256]=0;
	std::cin.getline(buff,256,'\n');
	*output = buff;
	size_t i = output->find('\r');
	while(i != std::string::npos)
	{
		i = output->find('\r');
		output->erase(i);
	}

	inputReady.store(true, std::memory_order::release);

	// cast to get it to compile double check this maybe - Collin O
	return static_cast<int>(output->size());
}

int Client::init()
{
	// Keep stdin-driven connections working while letting the GUI field
	// override the name as soon as the user edits/submits it.
	if (playerNameField)
		playerState.setPlayerName(playerNameField->GetText());
	else
		playerState.setPlayerName("test Client");

	return 0;
}
int Client::init(int _hostPort)
{
	SpawnServer(_hostPort);
	return init();
}

int Client::handleInput()
{
	if (!inputReady.load(std::memory_order::acquire))
		return 0;

	if(inputMut.try_lock())
	{
		inputReady.store(false, std::memory_order::relaxed);
		std::cout<<input<<std::endl;
		if(input.compare("q\r") == 0 || input.compare("q") == 0)
		{
			if(server.Connected())
			{
				std::string discon = "DISCON:";
				discon += static_cast<char>(playerState.getPlayerId());
				server.send(discon);
				server.close();
				std::cout<<"disconnected"<<std::endl;
			}
			std::cout << "quiting" <<std::endl;

			Stop();
		}
		else if(!server.Connected() &&input.substr(0,8).compare("connect ") == 0 && input.size() >= 23)
		{
			//127.0.0.1 12874
			size_t addressEnd = input.find(" ",8);
			std::string ip_ = input.substr(8,addressEnd-8);
			std::string port = input.substr(addressEnd+1,input.size());
			int ret = ConnectToServer(ip_.c_str(), port.c_str());
			if(ret==0)
			{
				std::cout<<"connected"<<std::endl;
			}
			else
			{
				std::cout<<"connection failed"<<std::endl;
			}
		}
		else if(localServer && input.compare("i") == 0)
		{
			localSocket->send("test message\n");
		}
		else if(server.Connected() && input.compare("d") == 0)
		{
			std::cout<<server.Connected()<<std::endl;
			std::string msg = "DISCON: ";
			msg[7] = (uint8_t)playerState.getPlayerId();
			server.send(msg);
			server.close();
			std::cout<<"disconnected"<<std::endl;
		}
		else if(input.substr(0,4).compare("msg ") == 0)
		{
			std::string msg = "MSG: "+input.substr(4,input.size()-4);
			msg[4]=(uint8_t)(input.size()-4);
			server.send(msg);
		}
		inputMut.unlock();
		inputThread.join();
		if(isRunning)
		{
			inputThread = std::thread(asyncReadCin,&inputMut,&input);
		}
	}
	return 0;
}
int Client::buildSetupRoad(const Edge& edge)
{
	//send playerId and edge
	// edge has col and row
	std::cout<<"build setup road"<<std::endl;
	char buff[20];
	std::memcpy(buff,"BUILD_SETUP_ROAD:   ",20);
	buff[17] = (char)playerState.getPlayerId();
	buff[18] = (char)edge.getRow();
	buff[19] = (char)edge.getColumn();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}
int Client::buildRoad(const Edge& edge)
{
	//send playerId and edge
	// edge has col and row
	std::cout<<"build road"<<std::endl;
	char buff[14];
	std::memcpy(buff,"BUILD_ROAD:   ",14);
	buff[11] = (char)playerState.getPlayerId();
	buff[12] = (char)edge.getRow();
	buff[13] = (char)edge.getColumn();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}
int Client::buildSetupSettlement(const Vertex& vertex)
{
	//send playerId vertex i,j
	//each edge is two indexes for the position in the vertex array
	char buff[26];
	std::memcpy(buff,"BUILD_SETUP_SETTLEMENT:   ",26);
	buff[23] = (uint8_t)playerState.getPlayerId();
	buff[24] = (uint8_t)vertex.getRow();
	buff[25] = (uint8_t)vertex.getColumn();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}
int Client::buildSettlement(const Vertex& vertex)
{
	//send playerId vertex i,j
	//each edge is two indexes for the position in the vertex array
	char buff[20];
	std::memcpy(buff,"BUILD_SETTLEMENT:   ",20);
	buff[17] = (uint8_t)playerState.getPlayerId();
	buff[18] = (uint8_t)vertex.getRow();
	buff[19] = (uint8_t)vertex.getColumn();
	int ret = server.send(buff,sizeof(buff));
	//we could stall for server response?
	//seems too complicated
	return ret;
}
int Client::buildCity(const Vertex& vertex)
{
	//send playerId vertex i,j
	//each edge is two indexes for the position in the vertex array
	char buff[14];
	std::memcpy(buff,"BUILD_CITY:   ",14);
	buff[11] = (uint8_t)playerState.getPlayerId();
	buff[12] = (uint8_t)vertex.getRow();
	buff[13] = (uint8_t)vertex.getColumn();

	int ret = server.send(buff,sizeof(buff));
	return ret;
}
int Client::buildDevelopmentCard()
{
	if (!isMyTurn)
		return -1;
	char buff[18];
	std::memcpy(buff,"BUILD_DEVEL_CARD:",17);
	buff[17] = (uint8_t)playerState.getPlayerId();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}
int Client::startGame()
{
	if(!localServer)
		return -1;
	char buff[6];
	std::memcpy(buff,"START\n",6);
	int ret = localSocket->send(buff,sizeof(buff));
	return ret;
}
int Client::passTurn()
{
	char buff[11];
	std::memcpy(buff,"TURN_DONE: ",11);
	buff[10] = (uint8_t)playerState.getPlayerId();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}

int Client::doKnight(int tileIndex, int targetPlayerId)
{
	char buff[15];
	std::memcpy(buff,"PLAY_KNIGHT:   ",15);
	buff[12] = (uint8_t)playerState.getPlayerId();
	buff[13] = (uint8_t)tileIndex;
	buff[14] = (uint8_t)targetPlayerId;
	int ret = server.send(buff,sizeof(buff));
	return ret;
}

int Client::discardResources(const std::array<int, 5>& resources)
{
    if (requiredDiscardCount == 0) {
        return 1;
    }

    char buff[14];
    std::memcpy(buff, "DISCARD:", 8);
    buff[8] = static_cast<char>(playerState.getPlayerId());
    int total = 0;
    for (std::size_t i = 0; i < resources.size(); ++i) {
        if (resources[i] < 0 || resources[i] > 255) {
            return 1;
        }
        total += resources[i];
        buff[9 + i] = static_cast<char>(resources[i]);
    }
    if (total != requiredDiscardCount) {
        return 1;
    }

    const int result = server.send(buff, sizeof(buff));
    if (result == 0) {
        requiredDiscardCount = 0;
    }
    return result;
}

int Client::moveRobber(int tileIndex, int targetPlayerId)
{
    if (!canMoveRobber() || tileIndex < 0 ||
        tileIndex >= static_cast<int>(board.getTiles().size()) ||
        targetPlayerId < -1 || targetPlayerId >= MAX_PLAYERS) {
        return 1;
    }

    char buff[10];
    std::memcpy(buff, "ROBBER:", 7);
    buff[7] = static_cast<char>(playerState.getPlayerId());
    buff[8] = static_cast<char>(tileIndex);
    buff[9] = static_cast<char>(targetPlayerId == -1 ? 255 : targetPlayerId);
    return server.send(buff, sizeof(buff));
}

int Client::doYearOfPlenty(Tile::Resource resource1, Tile::Resource resource2)
{
	char buff[18];
	std::memcpy(buff,"YEAR_OF_PLENTY:   ",18);
	buff[15] = (uint8_t)playerState.getPlayerId();
	buff[16] = (uint8_t)resource1;
	buff[17] = (uint8_t)resource2;
	int ret = server.send(buff,sizeof(buff));
	return ret;
}

int Client::doMonopoly(Tile::Resource resource)
{
	char buff[11];
	std::memcpy(buff,"MONOPOLY:  ",11);
	buff[9] = (uint8_t)playerState.getPlayerId();
	buff[10] = (uint8_t)resource;
	int ret = server.send(buff,sizeof(buff));
	return ret;
}


int Client::doRoadBuilding(Edge& edge1, Edge& edge2)
{
	//send playerId and edge
	// edge has col and row
	char buff[19];
	std::memcpy(buff,"DO_BUILD_ROAD:     ",19);
	buff[14] = (char)playerState.getPlayerId();
	buff[15] = (char)edge1.getRow();
	buff[16] = (char)edge1.getColumn();
	buff[17] = (char)edge2.getRow();
	buff[18] = (char)edge2.getColumn();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}

int Client::doVictoryCard()
{
	//send playerId
	char buff[14];
	std::memcpy(buff,"VICTORY_CARD: ",14);
	buff[13] = (uint8_t)playerState.getPlayerId();
	int ret = server.send(buff,sizeof(buff));
	return ret;
}

int Client::HandleMessage()
{
	//do server parsing
	// sync
	// turn:<id>
	// we play a move
	// sync
	// we play a move or done
	// or receive turn:<other id> which means our turn timed out
	// we wait and update with states until 
	// turn<id>
	// or
	// GAME_OVER:scores?
	int revent = 0;
	int ret = server.poll(POLLRDNORM, &revent,0);
	if(ret == 1){
		if((revent & POLLRDNORM) != 0)
		{
			char buff[1024];
			int read = server.recv(buff,1024);
			int used = 0;
			while(used<read){
				if(std::memcmp("PLAYER_STATE:",&buff[used],13) == 0 && read-used >= (int)(14+sizeof(struct PlayerStateData)))
				{
					std::cout<<"player data received"<<std::endl;
					struct PlayerStateData data;
					std::memcpy(&data,&buff[used+13],sizeof(struct PlayerStateData));
					playerState.setData(data);
					auto widget = playerMenu->children.at(playerState.getPlayerId())->children.at(0).get();
					auto textBox =static_cast<TextBox*>(widget);
					textBox->SetText("You");
					refreshCardMenu();
					used += 14+sizeof(struct PlayerStateData);
				}
				else if(std::memcmp("BOARD_STATE:",&buff[used],12) == 0 && read-used >= (int)(13+sizeof(struct BoardData)))
				{
					std::cout<<"board data received"<<std::endl;
					struct BoardData data;
					std::memcpy(&data,&buff[used+12],sizeof(struct BoardData));
					board.setData(data);
					refreshBoardDisplay();
					used += 13+sizeof(struct BoardData);
				}
				else if (read - used >= 9 && std::memcmp("DISCARD:", &buff[used], 8) == 0)
				{
    				requiredDiscardCount = static_cast<uint8_t>(buff[used + 8]);
    				robberPlayerId = -1;
    				used += 9;
				}
				else if (read - used >= 8 && std::memcmp("ROBBER:", &buff[used], 7) == 0)
				{
    				requiredDiscardCount = 0;
    				robberPlayerId = static_cast<uint8_t>(buff[used + 7]);
    				used += 8;
				}
				else if(std::memcmp("TURN:",&buff[used],5) == 0 && read-used >= (int)(5+sizeof(uint8_t)))
				{
					requiredDiscardCount = 0;
					robberPlayerId = -1;
					//TURN:<uint8_t id>
					//notify that its your turn
					uint8_t id = buff[used+5];
					std::cout<<"turn:"<<(int)id<<std::endl;
					if(id == playerState.getPlayerId()){
						isMyTurn = true;
					}
					else
					{
						isMyTurn = false;
					}
					for(int i = 0; i<4; ++i)
					{
						auto widget = playerMenu->children.at(i).get();
						auto pane =static_cast<Pane*>(widget);
						if(i==id)
						{
							pane->SetColor({1,1,1,1});
						}
						else
						{
							pane->SetColor({1,1,1,0});
						}
					}
					used += 5+sizeof(uint8_t);
				}
				else if(std::memcmp("GAME_OVER:",&buff[used],10) == 0 && read-used >= (int)(10+4*sizeof(uint8_t)))
				{
					requiredDiscardCount = 0;
					robberPlayerId = -1;
					std::cout<<"Game Over"<<std::endl;
					isMyTurn = false;
					used += 10+4*sizeof(uint8_t);
				}
				else if(std::memcmp("SETUP_ROAD:",&buff[used],11) == 0 && read-used >= (int)(12))
				{
				
					for(int i = 0; i<12; ++i){
						std::cout<<(char)buff[used+i]<<":";
						std::cout<<(int)buff[used+i]<<std::endl;
					}
					uint8_t id = buff[used+11];

					if(id == playerState.getPlayerId()){
						setupSettlement = false;
						setupRoad = true;
					}
					//TODO: write a message that they need to do setup placement
					std::cout<<"road turn:"<<(int)id<<std::endl;
					for(int i = 0; i<4; ++i)
					{
						auto widget = playerMenu->children.at(i).get();
						auto pane =static_cast<Pane*>(widget);
						if(i==id)
						{
							pane->SetColor({1,1,1,1});
						}
						else
						{
							pane->SetColor({1,1,1,0});
						}
					}
					isMyTurn = true;
					used += 12;
				}
				else if(std::memcmp("SETUP_SETTLEMENT:",&buff[used],17) == 0 && read-used >= (int)(18))
				{
				
					uint8_t id = buff[used+17];
					if(id == playerState.getPlayerId()){
						setupSettlement = true;
						setupRoad = false;
					}
					std::cout<<"settle turn:"<<(int)id<<std::endl;
					//TODO: write a message that they need to do setup placement
					for(int i = 0; i<4; ++i)
					{
						auto widget = playerMenu->children.at(i).get();
						auto pane =static_cast<Pane*>(widget);
						if(i==id)
						{
							pane->SetColor({1,1,1,1});
						}
						else
						{
							pane->SetColor({1,1,1,0});
						}
					}
					isMyTurn = true;
					used += 18;
				}
				else if(read == 1024)
				{
					//read more data
					
					std::cout<<"re-read socket needed"<<std::endl;
					std::memcpy(buff,&buff[used],read-used);
					read -= used;
					read += server.recv(buff,1024 - read);
					used = 0;
				}
				else
				{
					std::cout<<"Nonsense recieved from server"<<std::endl;
					std::cout<<buff<<std::endl;
					std::string discon = "DISCON:";
					discon += static_cast<char>(playerState.getPlayerId());
					server.send(discon);
					server.close();
					std::cout<<"disconnected"<<std::endl;
					return 1;
				}
			}
		}
		else if((revent & (POLLRDHUP | POLLHUP)) !=0)
		{
			server.close();
            // TODO: why is this closing on clicking vertices
			// gui->root = sceneMainMenu;
			std::cout<<"disconnected"<<std::endl;
		}
		else if((revent & POLLNVAL) !=0)
		{
			std::cout<<"POLLNVAL "<<POLLNVAL<<std::endl;
			return 1;
		}
		else if(revent !=0)
		{
			
			std::cout<<"revent:"<<revent<<std::endl;
			std::cout<<"POLLERR"<<POLLERR<<std::endl;
			return 1;
		}
	}
	return 0;
}

void Client::HandleEvent(const SDL_Event& event)
{
    switch(event.type)
    {
        case SDL_EVENT_KEY_DOWN:
        {
            auto& key = event.key;
            if (key.mod & SDL_KMOD_ALT && key.key == SDLK_RETURN)
            {
                bool isFullscreen = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN;
                SDL_SetWindowFullscreen(window, !isFullscreen);
            }
			break;
        }
    }
}

int Client::MainLoop()
{
	std::cout << "Client Main" << std::endl;
	isRunning = true;
	
	inputThread = std::thread(asyncReadCin,&inputMut,&input);
	//inputThread.detach(); // make it stop at program exit automatically

	uint64_t t0 = SDL_GetPerformanceCounter();
	uint64_t perfFreq = SDL_GetPerformanceFrequency();
	while(isRunning)
	{
		// TODO: maybe don't sleep for so long lol
		// UPDATE: should be fixed with vsync now
		// std::this_thread::sleep_for(std::chrono::milliseconds(100));
		handleInput();

		if(server.Connected())
		{
			HandleMessage();
		}
		Render(t0, perfFreq);

		// if(++i>=10000){
		// 	Stop();
		// }
	}
	// TODO: signal this to stop, std::jthread probably
	// inputThread.join();
	return 0;
}

int Client::Stop()
{
	std::cout << "Client stop" << std::endl;
	if(localServer)
	{
		localSocket->send("QUIT\n");
		// if the server is still running wait for it
		if(serverThread->joinable())
		{
			std::cout<<"stopping server"<<std::endl;
			serverThread->join();
			serverThread = NULL;
		}
		delete serverThread;
		
	}
	/*
	std::ostringstream sb;
	std::cin.rdbuf(sb.rdbuf());
	sb<<"this is injected\n"<<std::endl;
	std::cout<<"hi"<<std::endl;
	std::string test;
	std::cin>>test;
	std::cout <<test<<std::endl;
	*/
	//inputThread.join();
	
	isRunning = false;
	SDL_DestroyWindow(window);
	SDL_Quit();
	return isRunning;
}

void Client::Render(uint64_t& t0, uint64_t& perfFreq)
{
	uint64_t t1 = SDL_GetPerformanceCounter();
	// Important: use this to make continuous animations, calculations etc,
	// independent of frame rate
	float deltaTime = static_cast<float>(t1 - t0) / static_cast<float>(perfFreq);
	t0 = t1;

	renderer->BeginFrame();

	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
		{
			std::cout<<"window quit"<<std::endl;
			Stop();
		}
        HandleEvent(event);
		gui->HandleEvent(event);
	}

	gui->Update(deltaTime);
	gui->Render();

	renderer->EndFrame();
}

std::string Client::ToString() const
{
	return "Client";
}

std::ostream & operator<<(std::ostream & _stream, const Client &client)
{
	_stream << client.ToString();
	return _stream;
}

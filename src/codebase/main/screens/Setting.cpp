#include "stdafx.h"
#include "screens/Setting.h"

sf::Clock fpsClock;
int fps = 0;

Setting::Setting(RenderWindow* window_, double screen_w, double screen_h): window(window_) {
	
	Box& win = ui.createWindow("demo", { 800.f, 600.f });
	win.padding(1).gap(1);

	Box& header = win.add<Box>();
	header.height(Size::px(50)).background(sf::Color::Red);

	Box& body = win.add<Box>(Box::Dir::Row);
	body.height(Size::fill(3)).gap(10);

	Box& left = body.add<Box>();
	left.width(Size::fill(1)).margin(Insets(40, 0)).align(Align::Start).justify(Justify::Center).background(sf::Color::Green);

	Box& badge = left.add<Box>();
	badge.padding(5).gap(4).background(sf::Color::White);

	badge.add<Box>().width(Size::px(40)).height(Size::px(20)).background(sf::Color::Black);
	badge.add<Box>().width(Size::px(60)).height(Size::px(20)).background(sf::Color::Black);

	Box& right = body.add<Box>();
	right.width(Size::fill(2)).background(sf::Color::Blue).gap(10);

	Box& footer = win.add<Box>();
	footer.height(Size::fill(1)).background(sf::Color::Yellow).align(Align::Center).justify(Justify::Center);
	
	//button test
	Texture* t =  new Texture();
	t->loadFromFile("Textures/GUI/buttons/arrowBack.png");
	Font* font =new  Font("Fonts/Pixel.ttf");
	footer.add<GButton>()
		.text("CLOSE", 20, font)
		.img(*t)
		.iconPosition(GButton::IconPos::Right)
		.iconSize(Vector2f(50, 50))
		.background(sf::Color(212, 24, 22))
		.borderRadius(8)
		.width(Size::px(200))
		.border(5, sf::Color::Black)
		.hoverTextOutline(true)
		.onClick([this] { ui.toggleWindow("demo"); });
	
	//image test
	Texture* t1 = new Texture();
	t1->loadFromFile("Textures/GUI/resources/redSplinter.png");
	right.add<GImage>(*t1)
		.scale(5)
		.tint(Color(42, 2, 222));


	//text field
	right.add<GTextField>()
		.font(*font)
		.multiline(true).rows(6)
		.readOnly(true)
		.background(Color::Transparent)
		.width(Size::px(260))
		.border(2, sf::Color(120, 120, 120))
		.focusBorderColor(sf::Color(255, 17, 0))
		.text("Hello sef sefg s segfsg argreag argrgr  arega gara kjrbvquerk weorvb oqiwervbeoi qreoivub qv qeoriubvoiue werioubvr reg");

	right.add<GTextField>()
		.font(*font)
		.inputMode(GTextField::InputMode::Decimal)
		//.multiline(true).rows(6)
		.width(Size::px(260))
		.border(2, sf::Color(120, 120, 120))
		.focusBorderColor(sf::Color(255, 17, 0))
		.text("Hello ");

	right.add<GSeparator>()
		.thickness(4)
		.orientation(GSeparator::Orientation::Vertical)
		//.color(sf::Color(90, 90, 90))
		.length(40);
		//.borderRadius(2);

	right.add<GTextField>()
		.font(*font)
		.maskChar('0')
		.inputMode(GTextField::InputMode::Digits)
		//.multiline(true).rows(6)
		.width(Size::px(260))
		.border(2, sf::Color(120, 120, 120))
		.focusBorderColor(sf::Color(255, 17, 0))
		.text("Hello ");

	//checkbox
	right.add<GCheckBox>()
		//.text("Запомнить меня")
		.text("hello", 20, font)
		.labelSide(GCheckBox::LabelSide::Right)
		.checkedColor(sf::Color(40, 160, 80))
		.checked(true);

	left.add<GLabel>()
		.font(*font)
		.bind([this] { 
			std::time_t now = std::time(nullptr);
			std::tm localTime{};
			localtime_s(&localTime, &now);
			int seconds = localTime.tm_sec;
			return "Seconds: " + std::to_string(seconds); }, 0.1f)
		.text("Hello");

	left.add<GLabel>()
		.font(*font)
		.bind([this] {return "FPS: " + std::to_string(fps); }, 0.1f)
		.text("Hello");

	//right.add<GCheckBox>()
	//	.text("Запомнить меня", 20, font)
	//	.labelSide(GCheckBox::LabelSide::Right)
	//	.checked(true)
	//	.readOnly(true);


	//slider
	right.add<GSlider>()
		//.orientation(GSlider::Orientation::Vertical)
		.thumbSize(70)
		.width(Size::px(150));


	//label
	left.add<GLabel>()
		.multiline(true).rows(6)
		.font(*font)
		.text("Hello sef sefg s segfsg argreag argrgr  arega gara kjrbvquerk weorvb oqiwervbeoi qreoivub qv qeoriubvoiue werioubvr reg");

	ui.openWindow("demo");
}

void Setting::update() {
	float dt = clock.restart().asSeconds();
	ui.update(dt);
}

void Setting::render() {
	//window->setFramerateLimit(0);
	window->clear();
	ui.draw(*window);
	window->display();


	window->clear();

	//window->setView(gameView);          // камера игры
	// ваш код: рисование мира

	//window->setView(uiView);            // UI рисуется в пикселях экрана, камера его не двигает
	ui.draw(*window);

	window->display();
}

void Setting::handleEvents() {
	while (const std::optional event = window->pollEvent()) {
		// for debugging - ui tree
		//std::cout << ui.size().x << "x" << ui.size().y << "  window: "
		//	<< window->getSize().x << "x" << window->getSize().y << "\n";
		//ui.root().dump(std::cout);
		if (event->is<sf::Event::Closed>()) {
			window->close();
			state = PAGE_STATE::PAGE_CLOSED;
			return;
		}
		if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
			if (key->code == sf::Keyboard::Key::E) {
				// ваш код: взаимодействие
			}
			if (key->code == sf::Keyboard::Key::P) {
				ui.toggleWindow("demo");
			}
			if (key->code == sf::Keyboard::Key::O) {
				ui.toggleDebug();
			}
		}
		if (const auto* rs = event->getIf<sf::Event::Resized>()) {
			window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(rs->size))));
			ui.resize(static_cast<float>(rs->size.x), static_cast<float>(rs->size.y));
		}

		if (ui.handleEvent(*event)) continue;   // UI съел событие: дальше оно не идёт
		// if (ui.anyOpen()) continue;
		// !ui.anyOpen() && !GTextField::anyFocused()
		


		// сюда: события самой страницы, если они нужны


	}
}

	void Setting::enter(RenderWindow* window){
		state = PAGE_STATE::PAGE_OPENED;
		clock.restart();                                    // первый dt не включает время загрузки
		while (state == PAGE_STATE::PAGE_OPENED && window->isOpen()) {
			handleEvents();
			update();
			render();

			++fps;

			if (fpsClock.getElapsedTime().asSeconds() >= 1.0f) {

				fps = 0;
				fpsClock.restart();
			}
		}
	}

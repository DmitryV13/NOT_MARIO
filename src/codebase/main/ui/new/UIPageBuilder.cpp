#include "stdafx.h"
#include "ui/new/UIPageBuilder.h"

void buildTestScreen(UIManager& ui) {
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
	Texture* t = new Texture();
	t->loadFromFile("Textures/GUI/buttons/arrowBack.png");
	Font* font = new  Font("Fonts/Pixel.ttf");
	footer.add<GButton>()
		.text("CLOSE", 20, font)
		.id("close")
		.img(*t)
		.iconPosition(GButton::IconPos::Right)
		.iconSize(Vector2f(50, 50))
		.background(sf::Color(212, 24, 22))
		.borderRadius(8)
		.width(Size::px(200))
		.border(5, sf::Color::Black)
		.hoverTextOutline(true);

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
		.id("time")
		.text("Hello");

	left.add<GLabel>()
		.font(*font)
		.id("fps")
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

}

void buildLobbyScreen(UIManager& ui) {
	ui.setBackground(GTextureManager::getTexture("GUI/lobby0"));

	Box& w_inventory = ui.createWindow("inventory", { 800.f, 600.f });
	w_inventory.padding(1)
		.gap(10);

	Box& w_levels = ui.createWindow("levels", { 800.f, 600.f });

	//ui.toggleWindow("levels");

	Box& page = ui.root().add<Box>()
		.width(Size::percent(100))
		.height(Size::percent(100))
		.justify(Justify::SpaceBetween);

	//---------------------------------------------------------------
	Box& header = page.add<Box>(Box::Dir::Row)
		.gap(40)
		.justify(Justify::SpaceBetween);

	header.add<GButton>()
		.text("SHOP", 40, &FontManager::getFont("Pixel"))
		.id("shop_b")
		.background(Color(29, 209, 161))
		.borderRadius(4)
		.width(Size::px(240))
		.height(Size::px(80))
		.margin(Insets(30))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	Box& resources = header.add<Box>(Box::Dir::Row)
		.gap(45);
	
	//coins
	Box& coins = resources.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	coins.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/coin"))
		.scale(5);

	coins.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("coins_t")
		.text("1000/1000");

	//red mana
	Box& rmana = resources.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	rmana.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/redSplinter"))
		.scale(5);

	rmana.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("rmana_t")
		.text("1000/1000");

	//blue mana
	Box& bmana = resources.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	bmana.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/blueSplinter"))
		.scale(5);

	bmana.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("fps")
		.text("1000/1000");

	header.add<GButton>()
		.text("BACK", 40, &FontManager::getFont("Pixel"))
		.id("back_b")
		.background(Color(255, 159, 67))
		.borderRadius(4)
		.width(Size::px(240))
		.height(Size::px(80))
		.margin(Insets(30))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	//---------------------------------------------------------------
	Box& body = page.add<Box>(Box::Dir::Row)
		.justify(Justify::Center)
		.align(Align::Center);

	body.add<GButton>()
		.img(GTextureManager::getTexture("GUI/buttons/arrowL"))
		.id("previous_b")
		.background(Color(255, 159, 67))
		.borderRadius(4)
		.width(Size::px(100))
		.height(Size::px(100))
		.iconSize({ 80, 80 })
		//.margin(Insets(30))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	Gallery& g = body.add<Gallery>()
		.id("gal");
		//.width(Size::px(400))
		//.height(Size::px(300));

	g.addImage(GTextureManager::getTexture("Heroes/hero1"))
		.region(sf::IntRect({ 0, 0 }, { 54, 70 }))
		.multiframe(true, 6)
		.frequency(0.2)
		.scale(10);

	g.addImage(GTextureManager::getTexture("Heroes/hero2"))
		.region(sf::IntRect({ 0, 0 }, { 63, 68 }))
		.frequency(0.2)
		.scale(10);

	body.add<GButton>()
		.img(GTextureManager::getTexture("GUI/buttons/arrowR"))
		.id("next_b")
		.background(Color(255, 159, 67))
		.borderRadius(4)
		.width(Size::px(100))
		.height(Size::px(100))
		.iconSize({80, 80})
		//.margin(Insets(30))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	//nextBtn.onClick([this] { ui.findAs<Gallery>("gal")->nextImg(); });


	//---------------------------------------------------------------
	Box& footer = page.add<Box>(Box::Dir::Row)
		.justify(Justify::SpaceBetween);

	footer.add<GButton>()
		.text("INVENTORY", 40, &FontManager::getFont("Pixel"))
		.id("inventory_b")
		.background(Color(238, 82, 83))
		.borderRadius(4)
		.width(Size::px(400))
		.height(Size::px(80))
		.margin(Insets(130))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	footer.add<GButton>()
		.text("PLAY", 40, &FontManager::getFont("Pixel"))
		.id("play_b")
		.background(Color(46, 134, 222))
		.borderRadius(4)
		.width(Size::px(240))
		.height(Size::px(80))
		.margin(Insets(130))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	//-----------------------------------------------------------------
	w_levels.justify(Justify::SpaceBetween)
		.align(Align::Center)
		.background(Color(28, 26, 47));

	w_levels.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(50)
		.text("OPEN LEVELS")
		.margin(Insets(0, 15));

	// static levels
	w_levels.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(30)
		.text("Static levels");

	Box& static_container = w_levels.add<Box>(Box::Dir::Row);

	static_container.add<GButton>()
		.text("1", 40, &FontManager::getFont("Pixel"))
		.id("static_level_button1")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(80))
		.height(Size::px(80))
		.margin(Insets(10))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	static_container.add<GButton>()
		.text("2", 40, &FontManager::getFont("Pixel"))
		.id("static_level_button2")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(80))
		.height(Size::px(80))
		.margin(Insets(10))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	// infinite levels
	w_levels.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(30)
		.text("Infinite levels");

	Box& inf_container = w_levels.add<Box>(Box::Dir::Row);

	inf_container.add<GButton>()
		.text("1", 40, &FontManager::getFont("Pixel"))
		.id("infinite_level_button1")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(80))
		.height(Size::px(80))
		.margin(Insets(10))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	inf_container.add<GButton>()
		.text("2", 40, &FontManager::getFont("Pixel"))
		.id("infinite_level_button2")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(80))
		.height(Size::px(80))
		.margin(Insets(10))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	inf_container.add<GButton>()
		.text("3", 40, &FontManager::getFont("Pixel"))
		.id("infinite_level_button3")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(80))
		.height(Size::px(80))
		.margin(Insets(10))
		.border(2, Color::Black)
		.hoverTextOutline(true);

	w_levels.add<GButton>()
		.text("CLOSE", 40, &FontManager::getFont("Pixel"))
		.id("levels_close_b")
		.background(Color(43, 43, 120))
		.borderRadius(4)
		.width(Size::px(240))
		.height(Size::px(80))
		.margin(Insets(50))
		.border(2, Color::Black)
		.hoverTextOutline(true);
}

void buildHomeScreen(UIManager& ui) {
	// random ui theme
	auto seed = std::chrono::steady_clock::now().time_since_epoch().count();
	std::mt19937 gen(seed);
	std::uniform_int_distribution<int> menuDist(0, 2);
	short r = menuDist(gen);
	int calc_h = r * 71;
	string bg_img = "GUI/background0";
	switch (r) {
		case 1:
			bg_img = "GUI/background1";
			break;
		case 2:
			bg_img = "GUI/background2";
			break;
		default:
			break;
	}

	// page
	ui.setBackground(GTextureManager::getTexture(bg_img));

	Box& page = ui.root().add<Box>()
		.width(Size::percent(100))
		.height(Size::percent(100))
		.justify(Justify::Center)
		.align(Align::Start)
		.padding(Insets(50, 0));

	// button 1
	Box& button_container1 = page.add<Box>(Box::Dir::Row)
		.justify(Justify::Center);

	GButton& button1 = button_container1.add<GButton>()
		.img(GTextureManager::getTexture("GUI/menu1"))
		.id("menu1_b")
		.background(Color(0, 0, 0, 0))
		.padding(Insets(0, 0))
		.margin(Insets(20, 20, 50, 20));

	button1.icon()->region(sf::IntRect({ 0, calc_h }, { 70, 20 }))
		.scale(5);

	button_container1.add<GImage>()
		.id("menu1_img")
		.img(GTextureManager::getTexture("GUI/menu1"))
		.region(sf::IntRect({ 0, calc_h + 60 }, { 11, 11 }))
		.scale(5);

	// button 2
	Box& button_container2 = page.add<Box>(Box::Dir::Row)
		.justify(Justify::Center);

	GButton& button2 = button_container2.add<GButton>()
		.img(GTextureManager::getTexture("GUI/menu1"))
		.id("menu2_b")
		.background(Color(0, 0, 0, 0))
		.padding(Insets(0, 0))
		.margin(Insets(20, 20, 50, 20));

	button2.icon()->region(sf::IntRect({ 0, calc_h + 20 }, { 112, 20 }))
		.scale(5);

	button_container2.add<GImage>()
		.id("menu2_img")
		.img(GTextureManager::getTexture("GUI/menu1"))
		.region(sf::IntRect({ 0, calc_h + 60 }, { 11, 11 }))
		.scale(5)
		.visible(false);

	// button 3
	Box& button_container3 = page.add<Box>(Box::Dir::Row)
		.justify(Justify::Center);

	GButton& button3 = button_container3.add<GButton>()
		.img(GTextureManager::getTexture("GUI/menu1"))
		.id("menu3_b")
		.background(Color(0, 0, 0, 0))
		.padding(Insets(0, 0))
		.margin(Insets(20, 20, 50, 20));

	button3.icon()->region(sf::IntRect({ 0, calc_h + 40 }, { 56, 20 }))
		.scale(5);

	button_container3.add<GImage>()
		.id("menu3_img")
		.img(GTextureManager::getTexture("GUI/menu1"))
		.region(sf::IntRect({ 0, calc_h + 60 }, { 11, 11 }))
		.scale(5)
		.visible(false);
}

void buildGameScreen(UIManager& ui){
	Box& menuWindow = ui.createWindow("menu", { 800.f, 600.f });

	Box& page = ui.root().add<Box>()
		.width(Size::percent(100))
		.height(Size::percent(100))
		.justify(Justify::SpaceBetween);

	//---------------------------------------------------------------
	Box& header = page.add<Box>(Box::Dir::Row)
		.justify(Justify::SpaceBetween);

	Box& bars = header.add<Box>(Box::Dir::Column)
		.margin(Insets(20))
		.gap(5);

	bars.add<GBar>()
		.backImg(GTextureManager::getTexture("GUI/scales/redScale"), IntRect({ 0, 40 }, { 158, 20 }))
		.fillImg(GTextureManager::getTexture("GUI/scales/redScale"), IntRect({ 6, 26 }, { 146, 8 }))
		.frontImg(GTextureManager::getTexture("GUI/scales/redScale"), IntRect({ 0, 0 }, { 158, 20 }))
		.range(0, 100)
		.scale(4)
		.fillOffset({ 6, 6 })
		//.bind([this] { return player.hp; })
		.value(57)
		.id("hp_bar");

	bars.add<GBar>()
		.backImg(GTextureManager::getTexture("GUI/scales/blueScale"), IntRect({ 0, 40 }, { 158, 20 }))
		.fillImg(GTextureManager::getTexture("GUI/scales/blueScale"), IntRect({ 6, 26 }, { 146, 8 }))
		.frontImg(GTextureManager::getTexture("GUI/scales/blueScale"), IntRect({ 0, 0 }, { 158, 20 }))
		.range(0, 100)
		.scale(3)
		.fillOffset({ 6, 6 })
		//.bind([this] { return player.hp; })
		.value(57)
		.id("mana_bar");

	Box& resources = header.add<Box>(Box::Dir::Row)
		.align(Align::Start)
		.padding(Insets(0, 30));

	Box& resourcesWrapper = resources.add<Box>(Box::Dir::Row)
		.gap(45);

	//coins
	Box& coins = resourcesWrapper.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	coins.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/coin"))
		.scale(5);

	coins.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("coins_t")
		.text("1000/1000");

	//red mana
	Box& rmana = resourcesWrapper.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	rmana.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/redSplinter"))
		.scale(5);

	rmana.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("rmana_t")
		.text("1000/1000");

	//blue mana
	Box& bmana = resourcesWrapper.add<Box>(Box::Dir::Row)
		.align(Align::Center);

	bmana.add<GImage>()
		.img(GTextureManager::getTexture("GUI/resources/blueSplinter"))
		.scale(5);

	bmana.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(25)
		.id("bmana_t")
		.text("1000/1000");

	GButton& menuButton = header.add<GButton>()
		.alignSelf(Align::Start)
		.img(GTextureManager::getTexture("GUI/buttons/menuShortcut"))
		.id("open_menu")
		.height(Size::content())
		.margin(Insets(30))
		.background(Color(0, 0, 0, 0))
		.padding(Insets(0, 0));

	menuButton.icon()->region(sf::IntRect({ 0, 0 }, { 16, 16 }))
		.scale(5);

	// menu window

	menuWindow.justify(Justify::Start)
		.align(Align::Center)
		.gap(20)
		.background(Color(28, 26, 47));

	menuWindow.add<GLabel>()
		.font(FontManager::getFont("Pixel"))
		.textSize(50)
		.text("MENU")
		.margin(Insets(0, 30));

	menuWindow.add<GButton>()
		.text("Return to lobby", 40, &FontManager::getFont("Pixel"))
		.id("return_to_lobby")
		.padding(Insets(0))
		.colors(Color::Transparent, Color::Transparent, Color::Transparent)
		.hoverTextOutline(true, 6, Color::Black);

	menuWindow.add<GButton>()
		.text("Close", 40, &FontManager::getFont("Pixel"))
		.id("close")
		.padding(Insets(0))
		.colors(Color::Transparent, Color::Transparent, Color::Transparent)
		.hoverTextOutline(true, 6, Color::Black);
}
#include "stdafx.h"
#include "screens/HomeScreen.h"

HomeScreen::HomeScreen(RenderWindow& window_, double screen_w, double screen_h) 
	: window(window_), ui({ static_cast<float>(screen_w), static_cast<float>(screen_h) }) {
	
	t_manager = new TextureManager();

	road_map_screen = new RoadMap(
		&window, 
		Environment::getScreenWidth(), 
		Environment::getScreenHeight(), 
		Environment::getDefaultColor(), 
		t_manager
	);
	setting_screen = new Setting(
		&window, 
		Environment::getScreenWidth(), 
		Environment::getScreenHeight()
	);

	buildHomeScreen(ui);
	addUICallbacks();
}

void HomeScreen::addUICallbacks() {
	ui.findAs<GButton>("menu1_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(true);
		ui.findAs<GImage>("menu2_img")->visible(false);
		ui.findAs<GImage>("menu3_img")->visible(false);
		});
	ui.findAs<GButton>("menu2_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(false);
		ui.findAs<GImage>("menu2_img")->visible(true);
		ui.findAs<GImage>("menu3_img")->visible(false);
		});
	ui.findAs<GButton>("menu3_b")->onHover([this] {
		ui.findAs<GImage>("menu1_img")->visible(false);
		ui.findAs<GImage>("menu2_img")->visible(false);
		ui.findAs<GImage>("menu3_img")->visible(true);
		});

	ui.findAs<GButton>("menu1_b")->onClick([this] { road_map_screen->enter(&window); });
	ui.findAs<GButton>("menu2_b")->onClick([this] { setting_screen->enter(&window); });
	ui.findAs<GButton>("menu3_b")->onClick([this] { window.close(); });
}

void HomeScreen::update() {
	float dt = clock.restart().asSeconds();
	ui.update(dt);
}

void HomeScreen::render() {
	window.clear();
	ui.draw(window);
	window.display();
}

void HomeScreen::handleEvents() {
	while (const std::optional event = window.pollEvent()) {
		// for debugging - ui tree
		//std::cout << ui.size().x << "x" << ui.size().y << "  window: "
		//	<< window->getSize().x << "x" << window->getSize().y << "\n";
		//ui.root().dump(std::cout);
		if (event->is<sf::Event::Closed>()) {
			window.close();
			return;
		}
		if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
			if (key->code == sf::Keyboard::Key::P) {
				ui.toggleWindow("demo");
			}
			if (key->code == sf::Keyboard::Key::O) {
				ui.toggleDebug();
			}
		}
		if (const auto* rs = event->getIf<sf::Event::Resized>()) {
			window.setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(rs->size))));
			ui.resize(static_cast<float>(rs->size.x), static_cast<float>(rs->size.y));
		}

		if (ui.handleEvent(*event)) continue;
	}
}

void HomeScreen::open() {
	state = PAGE_STATE::PAGE_OPENED;
	clock.restart();
	while (state == PAGE_STATE::PAGE_OPENED && window.isOpen()) {
		handleEvents();
		update();
		render();
	}
}
#include "stdafx.h"
#include "screens/Setting.h"

sf::Clock fpsClock;
int fps = 0;

Setting::Setting(RenderWindow* window_, double screen_w, double screen_h): window(window_), ui({ static_cast<float>(screen_w), static_cast<float>(screen_h) }) {
	
	buildHomeScreen(ui);
	
	//if (auto* b_close = ui.findAs<GButton>("close")) {
	//	b_close->onClick([this] { ui.toggleWindow("demo"); });
	//}
	//if (auto* b_time = ui.findAs<GLabel>("time")) {
	//	b_time->bind([this] {
	//			std::time_t now = std::time(nullptr);
	//			std::tm localTime{};
	//			localtime_s(&localTime, &now);
	//			int seconds = localTime.tm_sec;
	//			return "Seconds: " + std::to_string(seconds);
	//		}, 0.1f);
	//}
	//if (auto* b_fps = ui.findAs<GLabel>("fps")) {
	//	b_fps->bind([this] {return "FPS: " + std::to_string(fps); }, 0.1f);
	//}

	////////////////////////////////////////////// LOBBY
	//ui.findAs<GButton>("back_b")->onClick([this] { state = PAGE_STATE::PAGE_CLOSED; });

	//ui.findAs<GButton>("next_b")->onClick([this] { ui.findAs<Gallery>("gal")->nextImg(); });
	//ui.findAs<GButton>("previous_b")->onClick([this] { ui.findAs<Gallery>("gal")->previousImg(); });
	//ui.findAs<GButton>("play_b")->onClick([this] { ui.openWindow("levels"); });
	//ui.findAs<GButton>("levels_close_b")->onClick([this] { ui.hideWindow("levels"); });

	//ui.setBackground(GTextureManager::getTexture("GUI/lobby0"));
	//////////////////////////////////////////////// HOME
	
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

	//ui.findAs<GButton>("menu1_b")->onClick([this] {
	//	});
	//ui.findAs<GButton>("menu2_b")->onClick([this] {
	//	});
	ui.findAs<GButton>("menu3_b")->onClick([this] { window->close(); });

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

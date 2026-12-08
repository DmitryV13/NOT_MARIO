#include "stdafx.h"
#include "common/Environment.h"

namespace Environment {
    sf::Texture dummyTexture("Textures/dummy.png");
    sf::Font defaultFont("Fonts/Pixel.ttf");
    sf::Color defaultColor;
    double screen_width = 0;
    double screen_height = 0;

    // getters
    sf::Texture& getDummyTexture() { return dummyTexture; }
    sf::Font& getDefaultFont() { return defaultFont; }
    double getScreenWidth() { return screen_width; }
    double getScreenHeight() { return screen_height; }
    sf::Color& getDefaultColor() { return defaultColor; }

    // setters
    void setScreenSize(double w, double h) {
        screen_width = w;
        screen_height = h;
    }

    void setDefaultColor(sf::Color& c) {
        defaultColor = c;
    }
}
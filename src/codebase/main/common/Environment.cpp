#include "stdafx.h"
#include "common/Environment.h"

namespace Environment {
    sf::Texture dummyTexture("Textures/dummy.png");
    sf::Font defaultFont("Fonts/Pixel.ttf");
    sf::Color defaultColor;
    double screenWidth = 0;
    double screenHeight = 0;

    // getters
    sf::Texture& getDummyTexture() { return dummyTexture; }
    sf::Font& getDefaultFont() { return defaultFont; }
    double getScreenWidth() { return screenWidth; }
    double getScreenHeight() { return screenHeight; }
    sf::Color& getDefaultColor() { return defaultColor; }

    // setters
    void setScreenSize(double w, double h) {
        screenWidth = w;
        screenHeight = h;
    }

    void setDefaultColor(sf::Color& c) {
        defaultColor = c;
    }
}
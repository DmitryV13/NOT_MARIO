#pragma once

#include <SFML/Graphics.hpp>

namespace Environment {
    extern sf::Texture dummyTexture;
    extern sf::Font defaultFont;
    extern sf::Color defaultColor;
    extern double screen_width;
    extern double screen_height;
    
    // getters
    sf::Texture& getDummyTexture();
    sf::Font& getDefaultFont();
    double getScreenWidth();
    double getScreenHeight();
    sf::Color& getDefaultColor();

    // setters
    void setScreenSize(double w, double h);
    void setDefaultColor(sf::Color& c);
}
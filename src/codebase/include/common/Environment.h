#pragma once

using namespace sf;

namespace Environment {
    extern sf::Texture dummyTexture;
    extern sf::Font defaultFont;
    extern sf::Color defaultColor;
    extern double screen_width;
    extern double screen_height;

    // fro removal
    extern short regime;
    extern short level;
    
    // getters
    sf::Texture& getDummyTexture();
    sf::Font& getDefaultFont();
    double getScreenWidth();
    double getScreenHeight();
    sf::Color& getDefaultColor();
    short getLevel();
    short getRegime();

    // setters
    void setScreenSize(double w, double h);
    void setDefaultColor(sf::Color& c);
    void setLevel(short l);
    void setRegime(short r);
}
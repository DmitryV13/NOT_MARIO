#pragma once

using namespace sf;

namespace ui
{
    // One visual line = the range [begin, end) of the original string.
    struct TextLine {
        std::size_t begin;
        std::size_t end;
        bool hardEnd;      // true for the last visual line of a logical line (ends with '\n' or at the end of text)
    };

    // Width of a string as sf::Text draws it (so it matches the drawn glyphs).
    float measureTextWidth(const sf::Font& font, unsigned size, const sf::String& s);

    // Splits `text` into visual lines.
    //  - '\n' always starts a new line;
    //  - maxWidth > 0: long lines are wrapped by words (a word wider than the line is cut inside);
    //  - maxWidth <= 0: no wrapping.
    // Always returns at least one line (an empty one for an empty text).
    std::vector<TextLine> wrapText(const sf::String& text, const sf::Font& font, unsigned size, float maxWidth);

}
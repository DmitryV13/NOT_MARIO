#include "stdafx.h"
#include "ui/widgets/TextLine.h"

namespace ui
{
    float measureTextWidth(const sf::Font& font, unsigned size, const sf::String& s) {
        if (s.isEmpty()) return 0.f;
        const sf::Text t(font, s, size);
        const sf::FloatRect b = t.getLocalBounds();
        return b.position.x + b.size.x;
    }

    std::vector<TextLine> wrapText(const sf::String& text, const sf::Font& font, unsigned size, float maxWidth) {
        std::vector<TextLine> lines;
        const bool wrap = maxWidth > 0.f;
        const std::size_t n = text.getSize();

        auto width = [&](std::size_t b, std::size_t e) {
            return measureTextWidth(font, size, text.substring(b, e - b));
            };

        std::size_t b = 0;
        while (true) {
            std::size_t e = b;
            while (e < n && text[e] != U'\n') ++e;              // logical line = up to '\n'

            if (!wrap || b == e || width(b, e) <= maxWidth) {
                lines.push_back({ b, e, true });                // fits (or no wrapping): one visual line
            }
            else {
                std::size_t start = b;
                while (start < e) {
                    if (width(start, e) <= maxWidth) {          // the rest fits on one line
                        lines.push_back({ start, e, true });
                        break;
                    }

                    // greedy: take whole words (with the spaces after them) while they fit
                    std::size_t pos = start;
                    std::size_t split = start;
                    while (pos < e) {
                        std::size_t wordEnd = pos;
                        while (wordEnd < e && text[wordEnd] != U' ') ++wordEnd;
                        std::size_t spacesEnd = wordEnd;
                        while (spacesEnd < e && text[spacesEnd] == U' ') ++spacesEnd;

                        if (width(start, wordEnd) > maxWidth) break;    // trailing spaces may hang over the edge
                        split = spacesEnd;
                        pos = spacesEnd;
                    }

                    if (split == start) {                       // one word is wider than the line: cut inside it
                        split = start + 1;
                        while (split < e && width(start, split + 1) <= maxWidth) ++split;
                    }

                    lines.push_back({ start, split, split == e });
                    start = split;
                }
            }

            if (e >= n) break;
            b = e + 1;                                          // skip the '\n'
        }
        return lines;
    }
}
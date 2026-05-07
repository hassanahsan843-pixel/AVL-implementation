#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

// ─────────────────────────────────────────────
//  TextBox  –  SFML 2.6 custom input widget
// ─────────────────────────────────────────────
class TextBox {
public:
    TextBox(const sf::Font& font, sf::FloatRect bounds,
            const std::string& placeholder = "");

    void handleEvent(const sf::Event& event);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    std::string getText() const { return m_text; }
    void        clear()         { m_text.clear(); }

    void        setFocus(bool f) { m_focused = f; }
    bool        isFocused() const { return m_focused; }
    bool        contains(sf::Vector2f p) const { return m_bg.getGlobalBounds().contains(p); }

    // Called when user presses Enter
    std::function<void(const std::string&)> onSubmit;

private:
    sf::RectangleShape  m_bg;
    sf::Text            m_displayText;
    sf::Text            m_placeholder;
    sf::RectangleShape  m_cursor;

    std::string         m_text;
    bool                m_focused{ false };
    float               m_cursorTimer{ 0.f };
    bool                m_cursorVisible{ true };
};

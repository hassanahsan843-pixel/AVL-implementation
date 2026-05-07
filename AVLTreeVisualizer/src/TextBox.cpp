#include "TextBox.hpp"
#include <cctype>

TextBox::TextBox(const sf::Font& font, sf::FloatRect bounds,
                 const std::string& placeholder) {
    m_bg.setPosition(bounds.left, bounds.top);
    m_bg.setSize({ bounds.width, bounds.height });
    m_bg.setFillColor(sf::Color(20, 22, 35));
    m_bg.setOutlineThickness(2.f);
    m_bg.setOutlineColor(sf::Color(80, 90, 130));

    float textY = bounds.top + (bounds.height - 18.f) * 0.5f;

    m_displayText.setFont(font);
    m_displayText.setCharacterSize(18);
    m_displayText.setFillColor(sf::Color(230, 230, 255));
    m_displayText.setPosition(bounds.left + 10.f, textY);

    m_placeholder.setFont(font);
    m_placeholder.setString(placeholder);
    m_placeholder.setCharacterSize(18);
    m_placeholder.setFillColor(sf::Color(90, 95, 130));
    m_placeholder.setPosition(bounds.left + 10.f, textY);

    m_cursor.setSize({ 2.f, 20.f });
    m_cursor.setFillColor(sf::Color(160, 180, 255));
}

void TextBox::handleEvent(const sf::Event& event) {
    if (!m_focused) return;

    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == '\b') {           // backspace
            if (!m_text.empty()) m_text.pop_back();
        } else if (event.text.unicode == '\r' ||
                   event.text.unicode == '\n') {    // enter
            if (onSubmit) onSubmit(m_text);
        } else if (event.text.unicode < 128 &&
                   std::isprint(static_cast<int>(event.text.unicode)) &&
                   m_text.size() < 8) {
            m_text += static_cast<char>(event.text.unicode);
        }
        m_displayText.setString(m_text);
    }
}

void TextBox::update(float dt) {
    m_cursorTimer += dt;
    if (m_cursorTimer >= 0.5f) {
        m_cursorTimer = 0.f;
        m_cursorVisible = !m_cursorVisible;
    }

    // Update outline color for focus
    m_bg.setOutlineColor(m_focused
        ? sf::Color(120, 160, 255)
        : sf::Color(60, 70, 110));

    // Position cursor after text
    sf::FloatRect tb = m_displayText.getGlobalBounds();
    m_cursor.setPosition(tb.left + tb.width + 3.f,
                         m_displayText.getPosition().y);
}

void TextBox::draw(sf::RenderTarget& target) const {
    target.draw(m_bg);
    if (m_text.empty())
        target.draw(m_placeholder);
    else
        target.draw(m_displayText);
    if (m_focused && m_cursorVisible)
        target.draw(m_cursor);
}

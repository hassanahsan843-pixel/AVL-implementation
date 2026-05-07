#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

// ─────────────────────────────────────────────
//  Slider  –  speed multiplier control
// ─────────────────────────────────────────────
class Slider {
public:
    Slider(const sf::Font& font, float x, float y, float width,
           float minVal = 0.2f, float maxVal = 4.f, float initial = 1.f,
           const std::string& label = "Speed");

    void handleEvent(const sf::Event& event, sf::Vector2f mousePos);
    void update(sf::Vector2f mousePos);
    void draw(sf::RenderTarget& target) const;

    float getValue() const { return m_value; }

private:
    sf::RectangleShape  m_track;
    sf::RectangleShape  m_fill;
    sf::CircleShape     m_thumb;
    sf::Text            m_label;
    sf::Text            m_valueText;

    float m_x, m_y, m_width;
    float m_minVal, m_maxVal, m_value;
    bool  m_dragging{ false };
    const sf::Font* m_fontPtr;
};

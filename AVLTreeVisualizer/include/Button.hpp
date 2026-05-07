#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

// ─────────────────────────────────────────────
//  Button  –  hover + click effects via
//  sf::FloatRect::contains
// ─────────────────────────────────────────────
class Button {
public:
    Button(const sf::Font& font, sf::FloatRect bounds,
           const std::string& label,
           sf::Color normal  = sf::Color(40, 50, 80),
           sf::Color hover   = sf::Color(70, 100, 170),
           sf::Color pressed = sf::Color(30, 40, 60));

    void handleEvent(const sf::Event& event, sf::Vector2f mousePos);
    void update(float dt, sf::Vector2f mousePos);
    void draw(sf::RenderTarget& target) const;

    std::function<void()> onClick;

    bool contains(sf::Vector2f p) const {
        return m_bg.getGlobalBounds().contains(p);
    }

    void setEnabled(bool e) { m_enabled = e; }

private:
    sf::RoundedRectangleShape m_bg;   // fallback: RectangleShape
    sf::RectangleShape        m_bgRect;
    sf::Text                  m_label;

    sf::Color m_normal, m_hover, m_pressed;
    bool      m_isHovered{ false };
    bool      m_isPressed{ false };
    bool      m_enabled{ true };
    float     m_animT{ 0.f };

    static sf::Color lerpColor(sf::Color a, sf::Color b, float t);
};

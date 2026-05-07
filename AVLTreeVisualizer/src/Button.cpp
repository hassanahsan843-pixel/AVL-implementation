#include "Button.hpp"
#include <algorithm>

sf::Color Button::lerpColor(sf::Color a, sf::Color b, float t) {
    t = std::clamp(t, 0.f, 1.f);
    return {
        static_cast<sf::Uint8>(a.r + (b.r - a.r) * t),
        static_cast<sf::Uint8>(a.g + (b.g - a.g) * t),
        static_cast<sf::Uint8>(a.b + (b.b - a.b) * t),
        255
    };
}

Button::Button(const sf::Font& font, sf::FloatRect bounds,
               const std::string& label,
               sf::Color normal, sf::Color hover, sf::Color pressed)
    : m_normal(normal), m_hover(hover), m_pressed(pressed)
{
    m_bgRect.setPosition(bounds.left, bounds.top);
    m_bgRect.setSize({ bounds.width, bounds.height });
    m_bgRect.setFillColor(normal);
    m_bgRect.setOutlineThickness(1.5f);
    m_bgRect.setOutlineColor(sf::Color(100, 120, 200, 180));

    m_label.setFont(font);
    m_label.setString(label);
    m_label.setCharacterSize(15);
    m_label.setFillColor(sf::Color(220, 230, 255));

    sf::FloatRect lb = m_label.getLocalBounds();
    m_label.setOrigin(lb.left + lb.width / 2.f, lb.top + lb.height / 2.f);
    m_label.setPosition(bounds.left + bounds.width / 2.f,
                        bounds.top  + bounds.height / 2.f);
}

void Button::handleEvent(const sf::Event& event, sf::Vector2f mousePos) {
    if (!m_enabled) return;

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
        if (contains(mousePos)) { m_isPressed = true; }
    }
    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left) {
        if (m_isPressed && contains(mousePos)) {
            if (onClick) onClick();
        }
        m_isPressed = false;
    }
}

void Button::update(float dt, sf::Vector2f mousePos) {
    m_isHovered = contains(mousePos);
    sf::Color target = m_normal;
    if (!m_enabled)        target = sf::Color(30, 35, 50);
    else if (m_isPressed)  target = m_pressed;
    else if (m_isHovered)  target = m_hover;

    float speed = 10.f * dt;
    sf::Color cur = m_bgRect.getFillColor();
    m_bgRect.setFillColor(lerpColor(cur, target, speed));

    m_label.setFillColor(m_enabled ? sf::Color(220, 230, 255)
                                   : sf::Color(80, 85, 110));
}

void Button::draw(sf::RenderTarget& target) const {
    target.draw(m_bgRect);
    target.draw(m_label);
}

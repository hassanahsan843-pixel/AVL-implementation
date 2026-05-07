#include "Slider.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>

Slider::Slider(const sf::Font& font, float x, float y, float width,
               float minVal, float maxVal, float initial,
               const std::string& label)
    : m_x(x), m_y(y), m_width(width),
      m_minVal(minVal), m_maxVal(maxVal), m_value(initial),
      m_fontPtr(&font)
{
    m_track.setSize({ width, 6.f });
    m_track.setPosition(x, y + 14.f);
    m_track.setFillColor(sf::Color(40, 50, 80));
    m_track.setOutlineThickness(1.f);
    m_track.setOutlineColor(sf::Color(70, 80, 120));

    m_fill.setSize({ 0.f, 6.f });
    m_fill.setPosition(x, y + 14.f);
    m_fill.setFillColor(sf::Color(80, 130, 255));

    m_thumb.setRadius(8.f);
    m_thumb.setOrigin(8.f, 8.f);
    m_thumb.setFillColor(sf::Color(160, 200, 255));
    m_thumb.setOutlineThickness(2.f);
    m_thumb.setOutlineColor(sf::Color(80, 120, 200));

    m_label.setFont(font);
    m_label.setString(label);
    m_label.setCharacterSize(13);
    m_label.setFillColor(sf::Color(150, 160, 200));
    m_label.setPosition(x, y - 4.f);

    m_valueText.setFont(font);
    m_valueText.setCharacterSize(13);
    m_valueText.setFillColor(sf::Color(200, 220, 255));

    // init thumb position
    float t = (initial - minVal) / (maxVal - minVal);
    m_thumb.setPosition(x + t * width, y + 17.f);
    m_fill.setSize({ t * width, 6.f });
}

void Slider::handleEvent(const sf::Event& event, sf::Vector2f mousePos) {
    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
        if (m_thumb.getGlobalBounds().contains(mousePos))
            m_dragging = true;
    }
    if (event.type == sf::Event::MouseButtonReleased)
        m_dragging = false;
}

void Slider::update(sf::Vector2f mousePos) {
    if (m_dragging) {
        float t = std::clamp((mousePos.x - m_x) / m_width, 0.f, 1.f);
        m_value = m_minVal + t * (m_maxVal - m_minVal);
        m_thumb.setPosition(m_x + t * m_width, m_y + 17.f);
        m_fill.setSize({ t * m_width, 6.f });
    }

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << m_value << "x";
    m_valueText.setString(ss.str());
    m_valueText.setPosition(m_x + m_width + 8.f, m_y - 2.f);
}

void Slider::draw(sf::RenderTarget& target) const {
    target.draw(m_label);
    target.draw(m_track);
    target.draw(m_fill);
    target.draw(m_thumb);
    target.draw(m_valueText);
}

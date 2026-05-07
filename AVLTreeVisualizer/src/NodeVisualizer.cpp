#include "NodeVisualizer.hpp"
#include <cmath>

static sf::Color lerpColor(sf::Color a, sf::Color b, float t) {
    return {
        static_cast<sf::Uint8>(a.r + (b.r - a.r) * t),
        static_cast<sf::Uint8>(a.g + (b.g - a.g) * t),
        static_cast<sf::Uint8>(a.b + (b.b - a.b) * t),
        255
    };
}

NodeVisualizer::NodeVisualizer(const sf::Font& font, float x, float y, int value) {
    m_circle.setRadius(NODE_RADIUS);
    m_circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
    m_circle.setPosition(x, y);
    m_circle.setOutlineThickness(3.f);
    m_circle.setOutlineColor(sf::Color(80, 80, 100));

    m_targetX = x;
    m_targetY = y;

    m_text.setFont(font);
    m_text.setString(std::to_string(value));
    m_text.setCharacterSize(16);
    m_text.setFillColor(sf::Color::White);

    sf::FloatRect tb = m_text.getLocalBounds();
    m_text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    m_text.setPosition(x, y);
}

sf::Color NodeVisualizer::stateColor() const {
    switch (m_state) {
        case NodeState::COMPARING:   return sf::Color(255, 190,  60);
        case NodeState::REBALANCING: return sf::Color(255,  80,  80);
        case NodeState::MOVING:      return sf::Color( 80, 160, 255);
        case NodeState::FOUND:       return sf::Color( 60, 220, 100);
        case NodeState::NEW_INSERT:  return sf::Color(140,  80, 255);
        default:                     return sf::Color( 50,  60,  90);
    }
}

void NodeVisualizer::update(float dt, float speedMult) {
    m_pulseTimer += dt;

    // Lerp position
    sf::Vector2f cur = m_circle.getPosition();
    float speed = LERP_SPEED * speedMult;
    float nx = cur.x + (m_targetX - cur.x) * std::min(1.f, speed * dt);
    float ny = cur.y + (m_targetY - cur.y) * std::min(1.f, speed * dt);
    m_circle.setPosition(nx, ny);
    m_text.setPosition(nx, ny);

    // Color lerp to target state color
    sf::Color target = stateColor();
    sf::Color current = m_circle.getFillColor();
    float ct = std::min(1.f, 8.f * dt);
    m_circle.setFillColor(lerpColor(current, target, ct));

    // Outline pulse for selection
    if (m_selected) {
        float pulse = (std::sin(m_pulseTimer * 4.f) + 1.f) * 0.5f;
        m_circle.setOutlineColor(lerpColor(sf::Color(255,220,80), sf::Color(255,140,0), pulse));
        m_circle.setOutlineThickness(4.f);
    } else {
        m_circle.setOutlineColor(sf::Color(120, 130, 160));
        m_circle.setOutlineThickness(2.5f);
    }
}

void NodeVisualizer::draw(sf::RenderTarget& target) const {
    target.draw(m_circle);
    target.draw(m_text);
}

void NodeVisualizer::setTarget(float x, float y) {
    m_targetX = x;
    m_targetY = y;
    m_state = NodeState::MOVING;
}

void NodeVisualizer::setState(NodeState s) {
    m_state = s;
}

bool NodeVisualizer::isMoving() const {
    sf::Vector2f cur = m_circle.getPosition();
    return std::abs(cur.x - m_targetX) > 0.5f || std::abs(cur.y - m_targetY) > 0.5f;
}

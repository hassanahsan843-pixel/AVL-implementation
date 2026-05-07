#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "AVLTree.hpp"

// ─────────────────────────────────────────────
//  NodeVisualizer
//  Wraps an AVLNode<int> with SFML drawables.
// ─────────────────────────────────────────────
class NodeVisualizer {
public:
    static constexpr float NODE_RADIUS   = 26.f;
    static constexpr float LERP_SPEED    = 6.f;   // multiplied by dt * speedMult

    NodeVisualizer(const sf::Font& font, float x, float y, int value);

    void update(float dt, float speedMult);
    void draw(sf::RenderTarget& target) const;

    void setTarget(float x, float y);
    void setState(NodeState s);
    void setSelected(bool sel) { m_selected = sel; }

    bool isMoving() const;
    sf::Vector2f position() const { return { m_circle.getPosition().x + NODE_RADIUS,
                                              m_circle.getPosition().y + NODE_RADIUS }; }

private:
    sf::CircleShape m_circle;
    sf::Text        m_text;

    float       m_targetX{}, m_targetY{};
    NodeState   m_state{ NodeState::IDLE };
    bool        m_selected{ false };
    float       m_pulseTimer{ 0.f };

    sf::Color   stateColor() const;
};

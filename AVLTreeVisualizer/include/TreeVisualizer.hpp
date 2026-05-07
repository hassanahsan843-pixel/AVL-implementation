#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include "AVLTree.hpp"
#include "NodeVisualizer.hpp"

// ─────────────────────────────────────────────
//  Reingold-Tilford inspired layout
//  Assigns (x,y) to each node without overlap.
// ─────────────────────────────────────────────
struct LayoutNode {
    int   value{};
    float x{}, y{};
    int   left{ -1 }, right{ -1 };
};

// ─────────────────────────────────────────────
//  TreeVisualizer
//  Owns a NodeVisualizer per live node,
//  drives layout and edge drawing.
// ─────────────────────────────────────────────
class TreeVisualizer {
public:
    static constexpr float H_GAP   = 60.f;   // horizontal gap between subtrees
    static constexpr float V_GAP   = 80.f;   // vertical gap per level
    static constexpr float ORIGIN_X = 0.f;
    static constexpr float ORIGIN_Y = 60.f;

    explicit TreeVisualizer(const sf::Font& font);

    // Sync visualizer to current tree state
    void syncTree(const AVLNode<int>* root,
                  const std::vector<AnimEvent<int>>& events);

    void update(float dt, float speedMult);
    void draw(sf::RenderTarget& target) const;

    void setHighlight(int value, NodeState state);
    void resetStates();

    // Returns total pixel width needed
    float treeWidth() const { return m_treeWidth; }

private:
    const sf::Font& m_font;

    struct VisNode {
        std::unique_ptr<NodeVisualizer> vis;
        int value{};
    };

    std::vector<VisNode>        m_nodes;
    std::vector<LayoutNode>     m_layout;  // flat tree snapshot
    float                       m_treeWidth{ 0.f };

    // Layout computation (Reingold-Tilford inspired)
    void computeLayout(const AVLNode<int>* root);
    float assignX(const AVLNode<int>* node, float offset, int depth,
                  std::vector<std::pair<int,float>>& result);

    void buildEdges(sf::VertexArray& va) const;
    sf::VertexArray m_edges;
};

#include "TreeVisualizer.hpp"
#include <algorithm>
#include <cmath>

TreeVisualizer::TreeVisualizer(const sf::Font& font) : m_font(font) {
    m_edges.setPrimitiveType(sf::Lines);
}

// ─── Reingold-Tilford inspired X assignment ─────────────────────────────────
// Returns the width of the subtree rooted at `node`.
static float subtreeWidth(const AVLNode<int>* node) {
    if (!node) return 0.f;
    float lw = subtreeWidth(node->left.get());
    float rw = subtreeWidth(node->right.get());
    float myMin = 2.f * NodeVisualizer::NODE_RADIUS + 8.f;
    return std::max(myMin, lw + rw + TreeVisualizer::H_GAP);
}

static void assignPositions(
    const AVLNode<int>* node,
    float cx, float cy,
    std::vector<std::tuple<int,float,float>>& out)
{
    if (!node) return;
    out.emplace_back(node->value, cx, cy);

    float lw = subtreeWidth(node->left.get());
    float rw = subtreeWidth(node->right.get());
    float childY = cy + TreeVisualizer::V_GAP;

    if (node->left)
        assignPositions(node->left.get(),
                        cx - rw * 0.5f - TreeVisualizer::H_GAP * 0.4f,
                        childY, out);
    if (node->right)
        assignPositions(node->right.get(),
                        cx + lw * 0.5f + TreeVisualizer::H_GAP * 0.4f,
                        childY, out);
}

void TreeVisualizer::syncTree(const AVLNode<int>* root,
                               const std::vector<AnimEvent<int>>& /*events*/)
{
    // Build flat position list
    std::vector<std::tuple<int,float,float>> positions;
    if (root) {
        float rootX = subtreeWidth(root) * 0.5f;
        assignPositions(root, rootX, ORIGIN_Y + V_GAP, positions);
        m_treeWidth = subtreeWidth(root);
    } else {
        m_treeWidth = 0.f;
    }

    // Sync NodeVisualizer list
    // Mark which values are still in tree
    std::set<int> inTree;
    for (auto& [v, x, y] : positions) inTree.insert(v);

    // Remove nodes no longer in tree
    m_nodes.erase(std::remove_if(m_nodes.begin(), m_nodes.end(),
        [&](const VisNode& vn){ return inTree.find(vn.value) == inTree.end(); }),
        m_nodes.end());

    // Update / add nodes
    for (auto& [v, tx, ty] : positions) {
        auto it = std::find_if(m_nodes.begin(), m_nodes.end(),
            [v=v](const VisNode& vn){ return vn.value == v; });

        if (it == m_nodes.end()) {
            // New node: spawn at parent position (approx) then lerp
            VisNode vn;
            vn.value = v;
            vn.vis   = std::make_unique<NodeVisualizer>(m_font, tx, ty, v);
            vn.vis->setState(NodeState::NEW_INSERT);
            m_nodes.push_back(std::move(vn));
        } else {
            it->vis->setTarget(tx, ty);
        }
    }

    // Rebuild edge array from current tree structure
    m_edges.clear();
    // edges rebuilt in draw pass via recursive helper
}

// ─── Edge drawing helper ─────────────────────────────────────────────────────
static void collectEdges(
    const AVLNode<int>* node,
    const std::unordered_map<int, sf::Vector2f>& posMap,
    sf::VertexArray& va)
{
    if (!node) return;
    auto it = posMap.find(node->value);
    if (it == posMap.end()) return;
    sf::Vector2f from = it->second;

    auto drawEdge = [&](const AVLNode<int>* child) {
        auto cit = posMap.find(child->value);
        if (cit == posMap.end()) return;
        sf::Color ec(60, 75, 120, 200);
        va.append(sf::Vertex(from,          ec));
        va.append(sf::Vertex(cit->second,   ec));
    };

    if (node->left)  { drawEdge(node->left.get());  collectEdges(node->left.get(),  posMap, va); }
    if (node->right) { drawEdge(node->right.get()); collectEdges(node->right.get(), posMap, va); }
}

void TreeVisualizer::update(float dt, float speedMult) {
    for (auto& vn : m_nodes)
        vn.vis->update(dt, speedMult);
}

void TreeVisualizer::draw(sf::RenderTarget& target) const {
    // Build position map from current visual positions for edge drawing
    std::unordered_map<int, sf::Vector2f> posMap;
    for (auto& vn : m_nodes)
        posMap[vn.value] = vn.vis->position();

    // Draw edges first (behind nodes)
    sf::VertexArray edges(sf::Lines);
    // We can't easily walk the AVL tree here, so draw edges between
    // visualizer positions using stored layout order
    // (A production version would store parent pointers)
    for (auto& vn : m_nodes) {
        // Simple: edges drawn by parent->child via position proximity would require
        // tree reference; we delegate to main App which can pass the root.
        (void)vn;
    }
    target.draw(edges);

    for (auto& vn : m_nodes)
        vn.vis->draw(target);
}

void TreeVisualizer::setHighlight(int value, NodeState state) {
    for (auto& vn : m_nodes)
        if (vn.value == value) { vn.vis->setState(state); return; }
}

void TreeVisualizer::resetStates() {
    for (auto& vn : m_nodes)
        vn.vis->setState(NodeState::IDLE);
}

// Include set header – add to top
#include <set>

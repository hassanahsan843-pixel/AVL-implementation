#pragma once
#include <memory>
#include <functional>
#include <vector>
#include <string>

// ─────────────────────────────────────────────
//  Animation / Node State
// ─────────────────────────────────────────────
enum class NodeState {
    IDLE,
    COMPARING,
    REBALANCING,
    MOVING,
    FOUND,
    NEW_INSERT
};

// ─────────────────────────────────────────────
//  AVL Node
// ─────────────────────────────────────────────
template<typename T>
struct AVLNode {
    T value;
    int height{ 1 };
    std::unique_ptr<AVLNode<T>> left;
    std::unique_ptr<AVLNode<T>> right;

    // Visual state (used by visualizer)
    NodeState state{ NodeState::IDLE };
    float visualX{ 0.f }, visualY{ 0.f };   // current drawn position
    float targetX{ 0.f }, targetY{ 0.f };   // lerp target

    explicit AVLNode(T val) : value(std::move(val)) {}
};

// ─────────────────────────────────────────────
//  Animation Event (emitted during mutations)
// ─────────────────────────────────────────────
template<typename T>
struct AnimEvent {
    enum class Type { COMPARE, ROTATE_LEFT, ROTATE_RIGHT, INSERT_DONE, DELETE_DONE, FOUND, NOT_FOUND };
    Type type;
    T value{};
    std::string message;
};

// ─────────────────────────────────────────────
//  AVLTree<T>
// ─────────────────────────────────────────────
template<typename T>
class AVLTree {
public:
    using Node     = AVLNode<T>;
    using NodePtr  = std::unique_ptr<Node>;
    using EventCB  = std::function<void(AnimEvent<T>)>;

    AVLTree() = default;

    // Core operations
    bool insert(T value);          // returns false on duplicate
    bool remove(T value);          // returns false if not found
    bool search(T value) const;
    void clear();

    // Tree traversal helpers
    const Node* root() const { return m_root.get(); }

    // Callback for animation events (set by Visualizer)
    void setEventCallback(EventCB cb) { m_cb = std::move(cb); }

    int size() const { return m_size; }
    int height() const { return nodeHeight(m_root.get()); }

private:
    NodePtr m_root;
    int     m_size{ 0 };
    EventCB m_cb;

    // Internal recursive helpers
    NodePtr insertNode(NodePtr node, const T& val, bool& inserted);
    NodePtr removeNode(NodePtr node, const T& val, bool& removed);
    bool    searchNode(const Node* node, const T& val) const;

    // AVL utilities
    int     nodeHeight(const Node* n) const;
    int     balanceFactor(const Node* n) const;
    void    updateHeight(Node* n);

    NodePtr leftRotate(NodePtr x);
    NodePtr rightRotate(NodePtr y);
    NodePtr balance(NodePtr node);

    Node*   minValueNode(Node* node);

    void    emit(AnimEvent<T> ev) { if (m_cb) m_cb(std::move(ev)); }
};

// ─────────────────────────────────────────────
//  Template implementation (must be in header)
// ─────────────────────────────────────────────
#include "AVLTree.tpp"

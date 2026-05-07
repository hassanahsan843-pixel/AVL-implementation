// AVLTree.tpp  –  included by AVLTree.hpp, not compiled directly
#pragma once

template<typename T>
int AVLTree<T>::nodeHeight(const Node* n) const {
    return n ? n->height : 0;
}

template<typename T>
int AVLTree<T>::balanceFactor(const Node* n) const {
    return n ? nodeHeight(n->left.get()) - nodeHeight(n->right.get()) : 0;
}

template<typename T>
void AVLTree<T>::updateHeight(Node* n) {
    if (n)
        n->height = 1 + std::max(nodeHeight(n->left.get()), nodeHeight(n->right.get()));
}

template<typename T>
typename AVLTree<T>::NodePtr AVLTree<T>::leftRotate(NodePtr x) {
    emit({ AnimEvent<T>::Type::ROTATE_LEFT, x->value, "Left Rotate on " + std::to_string(x->value) });
    NodePtr y  = std::move(x->right);
    x->right   = std::move(y->left);
    updateHeight(x.get());
    y->left    = std::move(x);
    updateHeight(y.get());
    y->state   = NodeState::REBALANCING;
    return y;
}

template<typename T>
typename AVLTree<T>::NodePtr AVLTree<T>::rightRotate(NodePtr y) {
    emit({ AnimEvent<T>::Type::ROTATE_RIGHT, y->value, "Right Rotate on " + std::to_string(y->value) });
    NodePtr x  = std::move(y->left);
    y->left    = std::move(x->right);
    updateHeight(y.get());
    x->right   = std::move(y);
    updateHeight(x.get());
    x->state   = NodeState::REBALANCING;
    return x;
}

template<typename T>
typename AVLTree<T>::NodePtr AVLTree<T>::balance(NodePtr node) {
    updateHeight(node.get());
    int bf = balanceFactor(node.get());

    // Left-Left
    if (bf > 1 && balanceFactor(node->left.get()) >= 0)
        return rightRotate(std::move(node));

    // Left-Right
    if (bf > 1 && balanceFactor(node->left.get()) < 0) {
        node->left = leftRotate(std::move(node->left));
        return rightRotate(std::move(node));
    }

    // Right-Right
    if (bf < -1 && balanceFactor(node->right.get()) <= 0)
        return leftRotate(std::move(node));

    // Right-Left
    if (bf < -1 && balanceFactor(node->right.get()) > 0) {
        node->right = rightRotate(std::move(node->right));
        return leftRotate(std::move(node));
    }
    return node;
}

template<typename T>
typename AVLTree<T>::NodePtr AVLTree<T>::insertNode(NodePtr node, const T& val, bool& inserted) {
    if (!node) {
        inserted = true;
        ++m_size;
        auto n  = std::make_unique<Node>(val);
        n->state = NodeState::NEW_INSERT;
        emit({ AnimEvent<T>::Type::INSERT_DONE, val, "Inserted " + std::to_string(val) });
        return n;
    }
    emit({ AnimEvent<T>::Type::COMPARE, node->value, "Comparing with " + std::to_string(node->value) });
    node->state = NodeState::COMPARING;

    if (val < node->value)
        node->left  = insertNode(std::move(node->left),  val, inserted);
    else if (val > node->value)
        node->right = insertNode(std::move(node->right), val, inserted);
    else {
        inserted = false;   // duplicate
        return node;
    }
    return balance(std::move(node));
}

template<typename T>
typename AVLTree<T>::Node* AVLTree<T>::minValueNode(Node* node) {
    Node* cur = node;
    while (cur->left) cur = cur->left.get();
    return cur;
}

template<typename T>
typename AVLTree<T>::NodePtr AVLTree<T>::removeNode(NodePtr node, const T& val, bool& removed) {
    if (!node) { removed = false; return nullptr; }

    emit({ AnimEvent<T>::Type::COMPARE, node->value, "Checking " + std::to_string(node->value) });
    node->state = NodeState::COMPARING;

    if (val < node->value)
        node->left  = removeNode(std::move(node->left),  val, removed);
    else if (val > node->value)
        node->right = removeNode(std::move(node->right), val, removed);
    else {
        removed = true;
        --m_size;
        if (!node->left) return std::move(node->right);
        if (!node->right) return std::move(node->left);

        Node* minN    = minValueNode(node->right.get());
        node->value   = minN->value;
        bool dummy    = false;
        node->right   = removeNode(std::move(node->right), minN->value, dummy);
    }
    return balance(std::move(node));
}

template<typename T>
bool AVLTree<T>::searchNode(const Node* node, const T& val) const {
    if (!node) return false;
    if (val == node->value) return true;
    if (val < node->value)  return searchNode(node->left.get(),  val);
    return searchNode(node->right.get(), val);
}

template<typename T>
bool AVLTree<T>::insert(T value) {
    bool inserted = false;
    m_root = insertNode(std::move(m_root), value, inserted);
    if (!inserted)
        emit({ AnimEvent<T>::Type::NOT_FOUND, value, "Duplicate: " + std::to_string(value) });
    return inserted;
}

template<typename T>
bool AVLTree<T>::remove(T value) {
    bool removed = false;
    m_root = removeNode(std::move(m_root), value, removed);
    if (removed)
        emit({ AnimEvent<T>::Type::DELETE_DONE, value, "Deleted " + std::to_string(value) });
    return removed;
}

template<typename T>
bool AVLTree<T>::search(T value) const {
    return searchNode(m_root.get(), value);
}

template<typename T>
void AVLTree<T>::clear() {
    m_root.reset();
    m_size = 0;
}

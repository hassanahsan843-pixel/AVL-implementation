#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include <deque>

#include "AVLTree.hpp"
#include "TreeVisualizer.hpp"
#include "TextBox.hpp"
#include "Button.hpp"
#include "Slider.hpp"

// ─────────────────────────────────────────────
//  Application state machine
// ─────────────────────────────────────────────
enum class AppState { IDLE, ANIMATING };

// ─────────────────────────────────────────────
//  App  –  ties everything together
// ─────────────────────────────────────────────
class App {
public:
    static constexpr unsigned WIN_W = 1280;
    static constexpr unsigned WIN_H = 800;

    App();
    void run();

private:
    // SFML core
    sf::RenderWindow        m_window;
    sf::Font                m_font;
    sf::View                m_treeView;   // scrollable tree canvas
    sf::View                m_uiView;     // fixed HUD

    // Data model
    AVLTree<int>            m_tree;
    std::vector<AnimEvent<int>> m_pendingEvents;

    // Visualizers
    std::unique_ptr<TreeVisualizer> m_treeVis;

    // UI widgets
    std::unique_ptr<TextBox> m_inputBox;
    std::unique_ptr<Button>  m_btnInsert;
    std::unique_ptr<Button>  m_btnDelete;
    std::unique_ptr<Button>  m_btnSearch;
    std::unique_ptr<Button>  m_btnClear;
    std::unique_ptr<Button>  m_btnExport;
    std::unique_ptr<Slider>  m_speedSlider;

    // Status / log
    std::deque<std::string>  m_statusLog;
    std::vector<sf::Text>    m_statusTexts;
    void pushStatus(const std::string& msg);

    // State
    AppState   m_state{ AppState::IDLE };
    sf::Vector2f m_panOffset{ 0.f, 0.f };
    bool         m_panning{ false };
    sf::Vector2i m_lastMouse;

    // Helpers
    void handleEvents();
    void update(float dt);
    void render();

    void doInsert(const std::string& s);
    void doDelete(const std::string& s);
    void doSearch(const std::string& s);
    void doClear();
    void doExport();

    void drawEdgesRecursive(sf::RenderTarget& t,
                            const AVLNode<int>* node,
                            const std::unordered_map<int,sf::Vector2f>& pm) const;

    void drawGrid(sf::RenderTarget& t) const;
    void drawInfoPanel(sf::RenderTarget& t) const;

    std::unordered_map<int, sf::Vector2f> buildPosMap() const;
};

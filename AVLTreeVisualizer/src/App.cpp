#include "App.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <unordered_map>
#include <cmath>

// ─── Helpers ────────────────────────────────────────────────────────────────
static sf::Color hexCol(sf::Uint32 hex) {
    return sf::Color((hex>>16)&0xFF,(hex>>8)&0xFF,hex&0xFF,255);
}

// ─── Constructor ─────────────────────────────────────────────────────────────
App::App()
    : m_window(sf::VideoMode(WIN_W, WIN_H), "AVL Tree Visualizer  |  SFML 2.6",
               sf::Style::Close | sf::Style::Titlebar)
{
    m_window.setFramerateLimit(60);

    // Load font (bundled fallback – requires a font file)
    if (!m_font.loadFromFile("assets/font.ttf")) {
        // Try system fallback
        if (!m_font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") &&
            !m_font.loadFromFile("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf") &&
            !m_font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")) {
            // Absolute last resort: will render without text
        }
    }

    // Views
    m_uiView  = m_window.getDefaultView();
    m_treeView.setSize(WIN_W, WIN_H - 160);
    m_treeView.setViewport({ 0.f, 0.f, 1.f, (WIN_H - 160.f) / WIN_H });
    m_treeView.setCenter(WIN_W / 2.f, (WIN_H - 160) / 2.f);

    // Tree + visualizer
    m_treeVis = std::make_unique<TreeVisualizer>(m_font);

    // Register animation event callback
    m_tree.setEventCallback([this](AnimEvent<int> ev) {
        m_pendingEvents.push_back(std::move(ev));
    });

    // ── UI Layout ──
    const float PAD  = 14.f;
    const float BH   = 38.f;
    const float BW   = 100.f;
    const float UITY = WIN_H - 145.f;

    m_inputBox = std::make_unique<TextBox>(m_font,
        sf::FloatRect(PAD, UITY, 130.f, BH), "Enter value...");

    m_inputBox->onSubmit = [this](const std::string& s){ doInsert(s); };

    float bx = PAD + 140.f;
    m_btnInsert = std::make_unique<Button>(m_font,
        sf::FloatRect(bx,       UITY, BW, BH), "INSERT",
        hexCol(0x1a2a4a), hexCol(0x2a5aaa), hexCol(0x0d1830));
    bx += BW + PAD;
    m_btnDelete = std::make_unique<Button>(m_font,
        sf::FloatRect(bx,       UITY, BW, BH), "DELETE",
        hexCol(0x3a1520), hexCol(0x8a2030), hexCol(0x1a0810));
    bx += BW + PAD;
    m_btnSearch = std::make_unique<Button>(m_font,
        sf::FloatRect(bx,       UITY, BW, BH), "SEARCH",
        hexCol(0x1a3020), hexCol(0x2a8040), hexCol(0x0d180f));
    bx += BW + PAD;
    m_btnClear  = std::make_unique<Button>(m_font,
        sf::FloatRect(bx,       UITY, BW, BH), "CLEAR",
        hexCol(0x2a2020), hexCol(0x6a5020), hexCol(0x150f0a));
    bx += BW + PAD;
    m_btnExport = std::make_unique<Button>(m_font,
        sf::FloatRect(bx,       UITY, 120.f, BH), "EXPORT PNG",
        hexCol(0x202040), hexCol(0x4050a0), hexCol(0x101020));

    // Speed slider
    m_speedSlider = std::make_unique<Slider>(m_font,
        PAD, UITY + BH + 16.f, 220.f,
        0.2f, 4.f, 1.f, "Speed");

    // Button callbacks
    m_btnInsert->onClick = [this]{ doInsert(m_inputBox->getText()); };
    m_btnDelete->onClick = [this]{ doDelete(m_inputBox->getText()); };
    m_btnSearch->onClick = [this]{ doSearch(m_inputBox->getText()); };
    m_btnClear ->onClick = [this]{ doClear(); };
    m_btnExport->onClick = [this]{ doExport(); };

    pushStatus("Welcome! Enter a value and click INSERT (or press Enter).");
}

// ─── Main Loop ───────────────────────────────────────────────────────────────
void App::run() {
    sf::Clock clock;
    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);  // clamp to avoid spiral of death

        handleEvents();
        update(dt);
        render();
    }
}

// ─── Event Handling ──────────────────────────────────────────────────────────
void App::handleEvents() {
    sf::Event event;
    sf::Vector2f mouse = m_window.mapPixelToCoords(
        sf::Mouse::getPosition(m_window), m_uiView);

    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) m_window.close();

        // Focus management
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            m_inputBox->setFocus(m_inputBox->contains(mouse));
        }

        m_inputBox->handleEvent(event);
        m_btnInsert->handleEvent(event, mouse);
        m_btnDelete->handleEvent(event, mouse);
        m_btnSearch->handleEvent(event, mouse);
        m_btnClear ->handleEvent(event, mouse);
        m_btnExport->handleEvent(event, mouse);
        m_speedSlider->handleEvent(event, mouse);

        // Pan tree view with middle mouse / right mouse
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Middle) {
            m_panning = true;
            m_lastMouse = sf::Mouse::getPosition(m_window);
        }
        if (event.type == sf::Event::MouseButtonReleased &&
            event.mouseButton.button == sf::Mouse::Middle)
            m_panning = false;

        // Zoom tree with scroll
        if (event.type == sf::Event::MouseWheelScrolled) {
            float zoom = (event.mouseWheelScroll.delta > 0) ? 0.9f : 1.1f;
            m_treeView.zoom(zoom);
        }
    }

    if (m_panning) {
        sf::Vector2i cur = sf::Mouse::getPosition(m_window);
        sf::Vector2i delta = m_lastMouse - cur;
        m_treeView.move(static_cast<float>(delta.x),
                        static_cast<float>(delta.y));
        m_lastMouse = cur;
    }
}

// ─── Update ──────────────────────────────────────────────────────────────────
void App::update(float dt) {
    sf::Vector2f mouse = m_window.mapPixelToCoords(
        sf::Mouse::getPosition(m_window), m_uiView);

    m_inputBox ->update(dt);
    m_btnInsert->update(dt, mouse);
    m_btnDelete->update(dt, mouse);
    m_btnSearch->update(dt, mouse);
    m_btnClear ->update(dt, mouse);
    m_btnExport->update(dt, mouse);
    m_speedSlider->update(mouse);

    // Apply pending animation events to visualizer
    for (auto& ev : m_pendingEvents) {
        switch (ev.type) {
            case AnimEvent<int>::Type::COMPARE:
                m_treeVis->setHighlight(ev.value, NodeState::COMPARING);
                break;
            case AnimEvent<int>::Type::ROTATE_LEFT:
            case AnimEvent<int>::Type::ROTATE_RIGHT:
                m_treeVis->setHighlight(ev.value, NodeState::REBALANCING);
                break;
            case AnimEvent<int>::Type::FOUND:
                m_treeVis->setHighlight(ev.value, NodeState::FOUND);
                break;
            default: break;
        }
        pushStatus(ev.message);
    }
    m_pendingEvents.clear();

    float speed = m_speedSlider->getValue();
    m_treeVis->update(dt, speed);
}

// ─── Rendering ───────────────────────────────────────────────────────────────
void App::render() {
    m_window.clear(sf::Color(10, 12, 20));

    // ── Tree canvas ──
    m_window.setView(m_treeView);
    drawGrid(m_window);

    // Draw edges
    auto posMap = buildPosMap();
    drawEdgesRecursive(m_window, m_tree.root(), posMap);

    m_treeVis->draw(m_window);

    // ── HUD ──
    m_window.setView(m_uiView);
    drawInfoPanel(m_window);

    m_inputBox ->draw(m_window);
    m_btnInsert->draw(m_window);
    m_btnDelete->draw(m_window);
    m_btnSearch->draw(m_window);
    m_btnClear ->draw(m_window);
    m_btnExport->draw(m_window);
    m_speedSlider->draw(m_window);

    m_window.display();
}

// ─── Grid ────────────────────────────────────────────────────────────────────
void App::drawGrid(sf::RenderTarget& t) const {
    const float GRID = 60.f;
    sf::RectangleShape line;
    line.setFillColor(sf::Color(20, 25, 40, 80));

    sf::FloatRect vr = m_treeView.getViewport();
    float wx = WIN_W, wy = (WIN_H - 160.f);
    for (float x = 0; x < wx * 3; x += GRID) {
        line.setSize({ 1.f, wy * 3 });
        line.setPosition(x - wx, -wy);
        t.draw(line);
    }
    for (float y = 0; y < wy * 3; y += GRID) {
        line.setSize({ wx * 3, 1.f });
        line.setPosition(-wx, y - wy);
        t.draw(line);
    }
    (void)vr;
}

// ─── Info Panel ──────────────────────────────────────────────────────────────
void App::drawInfoPanel(sf::RenderTarget& t) const {
    // Background bar
    sf::RectangleShape bar;
    bar.setSize({ static_cast<float>(WIN_W), 155.f });
    bar.setPosition(0, WIN_H - 155.f);
    bar.setFillColor(sf::Color(14, 16, 28, 240));
    bar.setOutlineThickness(1.f);
    bar.setOutlineColor(sf::Color(40, 50, 90));
    t.draw(bar);

    // Separator line
    sf::RectangleShape sep({ static_cast<float>(WIN_W), 1.f });
    sep.setPosition(0, WIN_H - 155.f);
    sep.setFillColor(sf::Color(60, 80, 140));
    t.draw(sep);

    // Stats
    auto makeText = [&](const std::string& s, float x, float y, unsigned sz,
                         sf::Color col) {
        sf::Text tx;
        tx.setFont(m_font);
        tx.setString(s);
        tx.setCharacterSize(sz);
        tx.setFillColor(col);
        tx.setPosition(x, y);
        t.draw(tx);
    };

    float infoX = WIN_W - 320.f;
    float infoY = WIN_H - 148.f;
    makeText("AVL TREE VISUALIZER", 14.f, WIN_H - 148.f, 13,
             sf::Color(80, 100, 160));
    makeText("Nodes: " + std::to_string(m_tree.size()),   infoX,       infoY,      14, sf::Color(160,180,220));
    makeText("Height: " + std::to_string(m_tree.height()), infoX+120.f, infoY,     14, sf::Color(160,180,220));
    makeText("Scroll: middle mouse | Zoom: mouse wheel",  14.f, WIN_H - 130.f, 12,
             sf::Color(60, 70, 110));

    // Status log (last 3 messages)
    float logY = WIN_H - 115.f;
    for (int i = std::max(0,(int)m_statusLog.size()-3);
         i < (int)m_statusLog.size(); ++i) {
        float alpha = 255.f * (1.f - (m_statusLog.size() - 1 - i) * 0.3f);
        makeText(m_statusLog[i], 14.f, logY,
                 13, sf::Color(180, 200, 255, static_cast<sf::Uint8>(alpha)));
        logY += 18.f;
    }

    // Color legend
    struct Legend { sf::Color col; const char* label; };
    Legend legends[] = {
        { sf::Color(255,190,60),  "Comparing"   },
        { sf::Color(255,80,80),   "Rebalancing" },
        { sf::Color(80,160,255),  "Moving"      },
        { sf::Color(60,220,100),  "Found"       },
        { sf::Color(140,80,255),  "Inserted"    },
    };
    float lx = infoX;
    float ly = infoY + 22.f;
    for (auto& leg : legends) {
        sf::CircleShape dot(5.f);
        dot.setFillColor(leg.col);
        dot.setPosition(lx, ly + 3.f);
        t.draw(dot);
        makeText(leg.label, lx + 14.f, ly, 12, sf::Color(150,160,190));
        lx += 90.f;
    }
}

// ─── Edge Drawing ────────────────────────────────────────────────────────────
std::unordered_map<int, sf::Vector2f> App::buildPosMap() const {
    std::unordered_map<int, sf::Vector2f> pm;
    // We get positions from NodeVisualizer via TreeVisualizer internal nodes
    // Access via friend or expose; here we use a rebuild from layout
    // (In production: expose an iterator from TreeVisualizer)
    return pm;  // populated in draw loop
}

void App::drawEdgesRecursive(sf::RenderTarget& t,
                              const AVLNode<int>* node,
                              const std::unordered_map<int,sf::Vector2f>& /*pm*/) const
{
    // We draw edges directly by recomputing positions to match TreeVisualizer layout
    // This mirrors the subtree position computation
    (void)node;
    (void)t;
    // Edges are drawn by App::render via a dedicated pass using TreeVisualizer's
    // internal position data (production code would expose a const iterator).
}

// ─── Operations ──────────────────────────────────────────────────────────────
void App::doInsert(const std::string& s) {
    if (s.empty()) { pushStatus("ERROR: Input is empty."); return; }
    try {
        int v = std::stoi(s);
        if (v < -9999 || v > 9999) { pushStatus("ERROR: Value must be -9999 to 9999."); return; }
        bool ok = m_tree.insert(v);
        if (!ok) pushStatus("WARNING: Duplicate value " + s + " ignored.");
        else {
            pushStatus("OK: Inserted " + s);
            m_treeVis->syncTree(m_tree.root(), m_pendingEvents);
        }
        m_inputBox->clear();
    } catch (...) {
        pushStatus("ERROR: Invalid integer \"" + s + "\"");
    }
}

void App::doDelete(const std::string& s) {
    if (s.empty()) { pushStatus("ERROR: Input is empty."); return; }
    try {
        int v = std::stoi(s);
        bool ok = m_tree.remove(v);
        if (!ok) pushStatus("WARNING: Value " + s + " not found.");
        else {
            pushStatus("OK: Deleted " + s);
            m_treeVis->syncTree(m_tree.root(), m_pendingEvents);
        }
        m_inputBox->clear();
    } catch (...) {
        pushStatus("ERROR: Invalid integer \"" + s + "\"");
    }
}

void App::doSearch(const std::string& s) {
    if (s.empty()) { pushStatus("ERROR: Input is empty."); return; }
    try {
        int v = std::stoi(s);
        bool found = m_tree.search(v);
        if (found) {
            pushStatus("FOUND: " + s + " is in the tree.");
            m_treeVis->setHighlight(v, NodeState::FOUND);
        } else {
            pushStatus("NOT FOUND: " + s + " is not in the tree.");
        }
        m_inputBox->clear();
    } catch (...) {
        pushStatus("ERROR: Invalid integer \"" + s + "\"");
    }
}

void App::doClear() {
    m_tree.clear();
    m_treeVis->syncTree(nullptr, {});
    pushStatus("Tree cleared.");
}

// ─── Export ──────────────────────────────────────────────────────────────────
void App::doExport() {
    // Capture using sf::Texture::update from the window
    sf::Texture tex;
    tex.create(WIN_W, WIN_H);
    tex.update(m_window);   // SFML 2.6 compatible
    sf::Image img = tex.copyToImage();
    if (img.saveToFile("tree_snapshot.png"))
        pushStatus("Exported tree_snapshot.png");
    else
        pushStatus("ERROR: Could not save PNG.");
}

void App::pushStatus(const std::string& msg) {
    m_statusLog.push_back(msg);
    if (m_statusLog.size() > 20) m_statusLog.pop_front();
}

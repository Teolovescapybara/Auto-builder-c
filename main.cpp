#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <random>

using namespace geode::prelude;

class ExtremeGenPopup : public geode::Popup {
protected:
    int m_difficulty = 2; // 1 = Insane Demon, 2 = Extreme Demon, 3 = Impossible
    CCLabelBMFont* m_diffLabel = nullptr;

    bool init() override {
        if (!Popup::init(320.f, 210.f)) return false;
        this->setTitle("Extreme Level Generator");

        m_diffLabel = CCLabelBMFont::create("Difficulty: EXTREME DEMON", "goldFont.fnt");
        m_diffLabel->setScale(0.65f);
        m_diffLabel->setPosition({m_mainLayer->getContentSize().width / 2, 135.f});
        m_mainLayer->addChild(m_diffLabel);

        // Cycle Difficulty Button
        auto diffSpr = ButtonSprite::create("Change Difficulty", "goldFont.fnt", "GJ_button_04.png", 0.7f);
        auto diffBtn = CCMenuItemSpriteExtra::create(diffSpr, this, menu_selector(ExtremeGenPopup::onCycleDiff));
        diffBtn->setPosition({0.f, -5.f});

        // Generate Now Button
        auto genSpr = ButtonSprite::create("Generate Layout!", "goldFont.fnt", "GJ_button_01.png", 0.85f);
        auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(ExtremeGenPopup::onGenerate));
        genBtn->setPosition({0.f, -55.f});

        m_buttonMenu->addChild(diffBtn);
        m_buttonMenu->addChild(genBtn);

        return true;
    }

    void onCycleDiff(CCObject*) {
        m_difficulty = (m_difficulty % 3) + 1;
        if (m_difficulty == 1) m_diffLabel->setString("Difficulty: INSANE DEMON");
        else if (m_difficulty == 2) m_diffLabel->setString("Difficulty: EXTREME DEMON");
        else m_diffLabel->setString("Difficulty: IMPOSSIBLE / TOP 1");
    }

    void onGenerate(CCObject*) {
        auto editor = LevelEditorLayer::get();
        if (!editor) return;

        std::random_device rd;
        std::mt19937 rng(rd());
        std::uniform_int_distribution<int> patternDist(0, 3);
        std::uniform_int_distribution<int> coinFlip(0, 1);

        auto spawn = [&](int id, float x, float y, float rot = 0.f) {
            if (auto obj = editor->createObject(id, {x, y}, false)) {
                if (rot != 0.f) obj->setRotation(rot);
            }
        };

        float x = 360.f;
        const float grid = 30.f;

        // Speed scales with difficulty: 2x, 3x, or 4x
        int speedID = (m_difficulty == 1) ? 201 : (m_difficulty == 2 ? 202 : 203);
        spawn(speedID, x, 75.f);
        x += grid * 3;

        for (int section = 0; section < 16; ++section) {
            int mode = patternDist(rng);

            if (mode == 0) {
                // CUBE: Triple/Quad spikes + tight orb chains
                spawn(12, x, 15.f);
                x += grid * 3;

                int spikes = (m_difficulty == 3) ? 4 : 3;
                for (int s = 0; s < spikes; ++s) {
                    spawn(8, x + grid * s, 15.f);
                }
                x += grid * (spikes + 2.f);

                // Elevated orb timing
                spawn(1, x, 45.f);
                spawn(8, x + grid, 15.f);
                spawn(8, x + grid * 2, 15.f);
                spawn(36, x + grid * 2.1f, 95.f); // Yellow orb
                spawn(8, x + grid * 3, 15.f);
                spawn(8, x + grid * 4, 15.f);
                spawn(1, x + grid * 5, 75.f);
                if (m_difficulty >= 2) spawn(8, x + grid * 5, 105.f);
                x += grid * 8;
            }
            else if (mode == 1) {
                // SHIP: Straight-fly corridor (gap tightens with difficulty)
                spawn(13, x, 90.f);
                x += grid * 3;

                float floorY = 45.f;
                float gap = (m_difficulty == 1) ? 120.f : (m_difficulty == 2 ? 98.f : 82.f);

                for (int i = 0; i < 12; ++i) {
                    spawn(1, x, floorY);
                    spawn(8, x, floorY + grid, 0.f);

                    float ceilY = floorY + gap + grid;
                    spawn(1, x, ceilY);
                    spawn(8, x, ceilY - grid, 180.f);

                    floorY += (coinFlip(rng) == 0 ? 15.f : -15.f);
                    if (floorY < 15.f) floorY = 15.f;
                    if (floorY > 135.f) floorY = 135.f;
                    x += grid;
                }
                x += grid * 3;
            }
            else if (mode == 2) {
                // WAVE: Tight sawblade zig-zag corridor
                spawn(660, x, 90.f);
                x += grid * 3;

                float centerY = 120.f;
                float halfGap = (m_difficulty == 1) ? 78.f : (m_difficulty == 2 ? 64.f : 52.f);
                int dir = 1;

                for (int i = 0; i < 14; ++i) {
                    spawn(88, x, centerY - halfGap);
                    spawn(88, x, centerY + halfGap);

                    centerY += dir * 30.f;
                    if (centerY >= 195.f) dir = -1;
                    if (centerY <= 75.f) dir = 1;
                    x += grid * 1.15f;
                }
                x += grid * 3;
            }
            else {
                // BALL: Fast ceiling/floor spike switches
                spawn(47, x, 75.f);
                x += grid * 3;

                for (int i = 0; i < 7; ++i) {
                    spawn(1, x, 165.f);
                    spawn(1, x + grid, 165.f);
                    spawn(1, x + grid * 2, 165.f);

                    if (i % 2 == 0) {
                        spawn(8, x + grid, 15.f, 0.f);
                    } else {
                        spawn(8, x + grid, 135.f, 180.f);
                    }
                    x += grid * (m_difficulty == 3 ? 3.0f : 3.5f);
                }
                x += grid * 3;
            }
        }

        editor->updateButtons();
        this->onClose(nullptr);
    }

public:
    static ExtremeGenPopup* create() {
        auto ret = new ExtremeGenPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(ExtremeAutoBuilderUI, EditorUI) {
    void onOpenGenMenu(CCObject*) {
        if (auto popup = ExtremeGenPopup::create()) {
            popup->show();
        }
    }

    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto spr = ButtonSprite::create("EXTREME", "goldFont.fnt", "GJ_button_06.png", 0.55f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(ExtremeAutoBuilderUI::onOpenGenMenu)
        );
        // Place cleanly at top-center right below the slider bar
        btn->setPosition({winSize.width / 2.f, winSize.height - 52.f});

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->addChild(btn);
        this->addChild(menu, 100);

        return true;
    }
};

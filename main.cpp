#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <random>
#include <vector>

using namespace geode::prelude;

class $modify(ExtremeAutoBuilderUI, EditorUI) {
    void onGenerateExtreme(CCObject*) {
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

        // Ground base height in GD editor is y = 15 (center of first 30x30 grid block)
        float x = 360.f;
        const float grid = 30.f;

        // Start with 2x Speed Portal (201)
        spawn(201, x, 75.f);
        x += grid * 3;

        for (int section = 0; section < 14; ++section) {
            int mode = patternDist(rng);

            if (mode == 0) {
                // EXTREME CUBE: Triple spikes + elevated orb chain
                spawn(12, x, 15.f); // Cube portal
                x += grid * 3;

                // Triple spike on floor (ID 8 = standard spike)
                spawn(8, x, 15.f);
                spawn(8, x + grid, 15.f);
                spawn(8, x + grid * 2, 15.f);
                x += grid * 4.5f;

                // Elevated block + tight yellow orb jump over spikes
                spawn(1, x, 45.f);
                spawn(8, x + grid, 15.f);
                spawn(8, x + grid * 2, 15.f);
                spawn(36, x + grid * 2.2f, 95.f); // Yellow orb
                spawn(8, x + grid * 3, 15.f);
                spawn(8, x + grid * 4, 15.f);
                spawn(1, x + grid * 5, 75.f); // Landing block
                spawn(8, x + grid * 5, 105.f); // Top spike (must drop/jump cleanly)
                x += grid * 8;
            }
            else if (mode == 1) {
                // EXTREME SHIP: Tight straight-fly corridor
                spawn(13, x, 90.f); // Ship portal
                x += grid * 3;

                float floorY = 45.f;
                float gap = 105.f; // Tight 2.5-block vertical corridor

                for (int i = 0; i < 10; ++i) {
                    // Bottom block + upward spike
                    spawn(1, x, floorY);
                    spawn(8, x, floorY + grid, 0.f);

                    // Top block + downward spike
                    float ceilY = floorY + gap + grid;
                    spawn(1, x, ceilY);
                    spawn(8, x, ceilY - grid, 180.f);

                    // Slight vertical wave in corridor
                    floorY += (coinFlip(rng) == 0 ? 15.f : -15.f);
                    if (floorY < 15.f) floorY = 15.f;
                    if (floorY > 135.f) floorY = 135.f;

                    x += grid;
                }
                x += grid * 3;
            }
            else if (mode == 2) {
                // EXTREME WAVE: Narrow zig-zag spikes
                spawn(660, x, 90.f); // Wave portal
                x += grid * 3;

                float centerY = 120.f;
                int dir = 1;
                for (int i = 0; i < 12; ++i) {
                    // Sawblades (ID 88) forming a tight diagonal wave tunnel
                    spawn(88, x, centerY - 68.f);
                    spawn(88, x, centerY + 68.f);

                    centerY += dir * 30.f;
                    if (centerY >= 195.f) dir = -1;
                    if (centerY <= 75.f) dir = 1;
                    x += grid * 1.2f;
                }
                x += grid * 3;
            }
            else {
                // EXTREME BALL: Fast ceiling-to-floor spike switches
                spawn(47, x, 75.f); // Ball portal
                spawn(202, x, 135.f); // 3x Speed portal
                x += grid * 3;

                for (int i = 0; i < 6; ++i) {
                    // Ceiling platform
                    spawn(1, x, 165.f);
                    spawn(1, x + grid, 165.f);
                    spawn(1, x + grid * 2, 165.f);

                    if (i % 2 == 0) {
                        // Floor spike -> must switch to ceiling
                        spawn(8, x + grid, 15.f, 0.f);
                    } else {
                        // Ceiling spike -> must switch to floor
                        spawn(8, x + grid, 135.f, 180.f);
                    }
                    x += grid * 3.5f;
                }
                spawn(201, x, 75.f); // Back to 2x speed
                x += grid * 3;
            }
        }

        editor->updateButtons();
        FLAlertLayer::create(
            "Extreme Generator",
            "Generated an Extreme Demon layout! Use Playtest to verify.",
            "OK"
        )->show();
    }

    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto spr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
        if (!spr) spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        spr->setScale(0.45f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(ExtremeAutoBuilderUI::onGenerateExtreme)
        );

        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({45.f, 145.f});
        this->addChild(menu, 100);

        return true;
    }
};

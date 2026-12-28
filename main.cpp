#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

// Creates object data in Geometry Dash's normal editor object-string format.
// The layouts are intentionally starter layouts, not verified Demon-rated levels.
// Hard uses denser spike patterns and tighter gaps; real Extreme Demon gameplay
// still requires playtesting and balancing by a human.
static std::string makeLayout(int difficulty) {
    std::string out;
    auto add = [&](int id, int x, int y) {
        if (!out.empty()) out += ";";
        out += "1," + std::to_string(id) +
               ",2," + std::to_string(x) +
               ",3," + std::to_string(y);
    };

    // Ground-level starter runway and repeated obstacle patterns.
    add(1, 30, 15);
    add(1, 60, 15);
    add(1, 90, 15);
    add(1, 120, 15);
    add(1, 150, 15);
    add(1, 180, 15);

    int spacing = difficulty == 0 ? 150 : (difficulty == 1 ? 105 : 72);
    int spikeCount = difficulty == 0 ? 8 : (difficulty == 1 ? 13 : 20);

    for (int i = 0; i < spikeCount; ++i) {
        int x = 240 + i * spacing;
        add(8, x, 15); // spike
        if (difficulty >= 1 && i % 3 == 1) add(8, x + 30, 15);
        if (difficulty == 2 && i % 2 == 0) {
            add(1, x + 54, 45); // elevated block for a tighter jump sequence
        }
    }

    // A simple raised platform section near the end.
    int endX = 240 + spikeCount * spacing;
    for (int i = 0; i < 5; ++i) add(1, endX + i * 30, 45);
    return out;
}

class AutoLevelPopup : public FLAlertLayer {
protected:
    void keyBackClicked() override { onClose(nullptr); }

public:
    static AutoLevelPopup* create() {
        auto ret = new AutoLevelPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!FLAlertLayer::init(180.f)) return false;
        this->setTitle("AutoLevel Generator");
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto makeButton = [&](const char* label, int difficulty, float x) {
            auto text = CCLabelBMFont::create(label, "goldFont.fnt");
            auto button = CCMenuItemLabel::create(text, this, menu_selector(AutoLevelPopup::onDifficulty));
            button->setTag(difficulty);
            auto menu = CCMenu::create();
            menu->addChild(button);
            menu->setPosition({x, winSize.height / 2.f - 15.f});
            this->addChild(menu);
        };

        makeButton("Easy", 0, winSize.width / 2.f - 105.f);
        makeButton("Medium", 1, winSize.width / 2.f);
        makeButton("Hard", 2, winSize.width / 2.f + 105.f);
        return true;
    }

    void onDifficulty(CCObject* sender) {
        auto editor = LevelEditorLayer::get();
        if (!editor) {
            FLAlertLayer::create("AutoLevel", "Open a level in the editor first.", "OK")->show();
            return;
        }
        int difficulty = sender->getTag();
        auto objects = makeLayout(difficulty);
        auto created = editor->createObjectsFromString(objects, false, false);
        if (created) {
            FLAlertLayer::create(
                "AutoLevel",
                "Layout generated. Save the level, then playtest it. Hard is an Extreme Demon target, not a verified Extreme Demon.",
                "OK"
            )->show();
        } else {
            FLAlertLayer::create("AutoLevel", "Could not generate the layout.", "OK")->show();
        }
        this->keyBackClicked();
    }
};

class $modify(AutoLevelEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto label = CCLabelBMFont::create("AUTO", "goldFont.fnt");
        auto button = CCMenuItemLabel::create(label, this, menu_selector(AutoLevelEditorUI::onAutoLevel));
        auto menu = CCMenu::createWithItem(button);
        menu->setID("teo-autolevel-menu"_spr);
        menu->setPosition({CCDirector::sharedDirector()->getWinSize().width - 48.f, 45.f});
        this->addChild(menu, 1000);
        return true;
    }

    void onAutoLevel(CCObject*) {
        auto popup = AutoLevelPopup::create();
        if (popup) popup->show();
    }
};

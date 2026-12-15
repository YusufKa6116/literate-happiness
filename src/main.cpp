#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

struct Click { int frame; bool down; bool p1; };

static std::vector<Click> g_rec, g_play;
static size_t g_next = 0;
static bool g_enabled = false;
static bool g_replay = false, g_inject = false;
static int g_deathFrame = -1, g_baseDeath = -1;
static int g_idx = -1, g_rel = -1, g_try = 0;
static int g_tick = 2;

static std::string tickText() {
    return "T:" + std::to_string(g_tick);
}

// 1:+1, 2:-1, 3:+2, 4:-2 ... (tick ile carpilir)
static int offsetFor(int t) {
    int k = (t + 1) / 2;
    return ((t % 2) ? k : -k) * g_tick;
}

static void pickClick(int death) {
    g_idx = -1;
    g_rel = -1;
    for (int i = (int)g_rec.size() - 1; i >= 0; --i) {
        if (g_rec[i].down && g_rec[i].frame <= death) {
            g_idx = i;
            break;
        }
    }
    if (g_idx < 0) return;
    for (int j = g_idx + 1; j < (int)g_rec.size(); ++j) {
        if (!g_rec[j].down && g_rec[j].p1 == g_rec[g_idx].p1) {
            g_rel = j;
            break;
        }
    }
}

static void buildPlay() {
    g_play = g_rec;
    int off = offsetFor(g_try);
    g_play[g_idx].frame = std::max(0, g_play[g_idx].frame + off);
    if (g_rel >= 0) {
        g_play[g_rel].frame = std::max(0, g_play[g_rel].frame + off);
    }
    std::stable_sort(g_play.begin(), g_play.end(),
        [](const Click& a, const Click& b) { return a.frame < b.frame; });
}

class $modify(DynGame, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool p1) {
        if (g_enabled && !g_inject && !g_replay && button == 1) {
            g_rec.push_back({m_gameState.m_currentProgress, down, p1});
        }
        GJBaseGameLayer::handleButton(down, button, p1);
    }

    void processCommands(float dt) {
        if (g_enabled && g_replay) {
            int f = m_gameState.m_currentProgress;
            g_inject = true;
            while (g_next < g_play.size() && g_play[g_next].frame <= f) {
                GJBaseGameLayer::handleButton(
                    g_play[g_next].down, 1, g_play[g_next].p1);
                g_next++;
            }
            g_inject = false;
        }
        GJBaseGameLayer::processCommands(dt);
    }
};

class $modify(DynPlay, PlayLayer) {
    struct Fields {
        ButtonSprite* tog = nullptr;
        ButtonSprite* tk = nullptr;
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto menu = CCMenu::create();
        menu->setPosition({45.f, 130.f});
        menu->setZOrder(100);

        m_fields->tog = ButtonSprite::create(g_enabled ? "Dyn ON" : "Dyn OFF");
        m_fields->tog->setScale(.6f);
        auto b1 = CCMenuItemSpriteExtra::create(
            m_fields->tog, this, menu_selector(DynPlay::onToggle));

        m_fields->tk = ButtonSprite::create(tickText().c_str());
        m_fields->tk->setScale(.6f);
        auto b2 = CCMenuItemSpriteExtra::create(
            m_fields->tk, this, menu_selector(DynPlay::onTick));
        b2->setPosition({0.f, -30.f});

        menu->addChild(b1);
        menu->addChild(b2);
        this->addChild(menu);
    }

    void onToggle(CCObject*) {
        g_enabled = !g_enabled;
        if (!g_enabled) {
            g_replay = false;
            g_rec.clear();
            g_deathFrame = -1;
        }
        m_fields->tog->setString(g_enabled ? "Dyn ON" : "Dyn OFF");
    }

    void onTick(CCObject*) {
        g_tick = (g_tick == 1) ? 2 : (g_tick == 2) ? 4 : (g_tick == 4) ? 8 : 1;
        m_fields->tk->setString(tickText().c_str());
    }

    void destroyPlayer(PlayerObject* p, GameObject* o) {
        if (g_enabled && g_deathFrame < 0) {
            g_deathFrame = m_gameState.m_currentProgress;
        }
        PlayLayer::destroyPlayer(p, o);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (!g_enabled) return;

        int maxTry = (int)Mod::get()->getSettingValue<int64_t>("max-try");

        if (g_deathFrame >= 0) {
            int d = g_deathFrame;
            g_deathFrame = -1;

            if (!g_replay) {
                pickClick(d);
                if (g_idx >= 0) {
                    g_replay = true;
                    g_baseDeath = d;
                    g_try = 1;
                }
            } else if (d > g_baseDeath + 2) {
                g_rec = g_play;
                g_baseDeath = d;
                pickClick(d);
                if (g_idx >= 0) {
                    g_try = 1;
                } else {
                    g_replay = false;
                }
            } else if (++g_try > maxTry) {
                g_replay = false;
            }

            if (g_replay) buildPlay();
        }

        g_next = 0;
        if (!g_replay) g_rec.clear();
    }

    void levelComplete() {
        g_replay = false;
        g_rec.clear();
        PlayLayer::levelComplete();
    }
};#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

struct Click { int frame; bool down; bool p1; };

static std::vector<Click> g_rec, g_play;
static size_t g_next = 0;
static bool g_enabled = false;
static bool g_replay = false, g_inject = false;
static int g_deathFrame = -1, g_baseDeath = -1;
static int g_idx = -1, g_rel = -1, g_try = 0;
static int g_tick = 2;

static std::string tickText() {
    return "T:" + std::to_string(g_tick);
}

// 1:+1, 2:-1, 3:+2, 4:-2 ... (tick ile carpilir)
static int offsetFor(int t) {
    int k = (t + 1) / 2;
    return ((t % 2) ? k : -k) * g_tick;
}

static void pickClick(int death) {
    g_idx = -1;
    g_rel = -1;
    for (int i = (int)g_rec.size() - 1; i >= 0; --i) {
        if (g_rec[i].down && g_rec[i].frame <= death) {
            g_idx = i;
            break;
        }
    }
    if (g_idx < 0) return;
    for (int j = g_idx + 1; j < (int)g_rec.size(); ++j) {
        if (!g_rec[j].down && g_rec[j].p1 == g_rec[g_idx].p1) {
            g_rel = j;
            break;
        }
    }
}

static void buildPlay() {
    g_play = g_rec;
    int off = offsetFor(g_try);
    g_play[g_idx].frame = std::max(0, g_play[g_idx].frame + off);
    if (g_rel >= 0) {
        g_play[g_rel].frame = std::max(0, g_play[g_rel].frame + off);
    }
    std::stable_sort(g_play.begin(), g_play.end(),
        [](const Click& a, const Click& b) { return a.frame < b.frame; });
}

class $modify(DynGame, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool p1) {
        if (g_enabled && !g_inject && !g_replay && button == 1) {
            g_rec.push_back({m_gameState.m_currentProgress, down, p1});
        }
        GJBaseGameLayer::handleButton(down, button, p1);
    }

    void processCommands(float dt) {
        if (g_enabled && g_replay) {
            int f = m_gameState.m_currentProgress;
            g_inject = true;
            while (g_next < g_play.size() && g_play[g_next].frame <= f) {
                GJBaseGameLayer::handleButton(
                    g_play[g_next].down, 1, g_play[g_next].p1);
                g_next++;
            }
            g_inject = false;
        }
        GJBaseGameLayer::processCommands(dt);
    }
};

class $modify(DynPlay, PlayLayer) {
    struct Fields {
        ButtonSprite* tog = nullptr;
        ButtonSprite* tk = nullptr;
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto menu = CCMenu::create();
        menu->setPosition({45.f, 130.f});
        menu->setZOrder(100);

        m_fields->tog = ButtonSprite::create(g_enabled ? "Dyn ON" : "Dyn OFF");
        m_fields->tog->setScale(.6f);
        auto b1 = CCMenuItemSpriteExtra::create(
            m_fields->tog, this, menu_selector(DynPlay::onToggle));

        m_fields->tk = ButtonSprite::create(tickText().c_str());
        m_fields->tk->setScale(.6f);
        auto b2 = CCMenuItemSpriteExtra::create(
            m_fields->tk, this, menu_selector(DynPlay::onTick));
        b2->setPosition({0.f, -30.f});

        menu->addChild(b1);
        menu->addChild(b2);
        this->addChild(menu);
    }

    void onToggle(CCObject*) {
        g_enabled = !g_enabled;
        if (!g_enabled) {
            g_replay = false;
            g_rec.clear();
            g_deathFrame = -1;
        }
        m_fields->tog->setString(g_enabled ? "Dyn ON" : "Dyn OFF");
    }

    void onTick(CCObject*) {
        g_tick = (g_tick == 1) ? 2 : (g_tick == 2) ? 4 : (g_tick == 4) ? 8 : 1;
        m_fields->tk->setString(tickText().c_str());
    }

    void destroyPlayer(PlayerObject* p, GameObject* o) {
        if (g_enabled && g_deathFrame < 0) {
            g_deathFrame = m_gameState.m_currentProgress;
        }
        PlayLayer::destroyPlayer(p, o);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (!g_enabled) return;

        int maxTry = (int)Mod::get()->getSettingValue<int64_t>("max-try");

        if (g_deathFrame >= 0) {
            int d = g_deathFrame;
            g_deathFrame = -1;

            if (!g_replay) {
                pickClick(d);
                if (g_idx >= 0) {
                    g_replay = true;
                    g_baseDeath = d;
                    g_try = 1;
                }
            } else if (d > g_baseDeath + 2) {
                g_rec = g_play;
                g_baseDeath = d;
                pickClick(d);
                if (g_idx >= 0) {
                    g_try = 1;
                } else {
                    g_replay = false;
                }
            } else if (++g_try > maxTry) {
                g_replay = false;
            }

            if (g_replay) buildPlay();
        }

        g_next = 0;
        if (!g_replay) g_rec.clear();
    }

    void levelComplete() {
        g_replay = false;
        g_rec.clear();
        PlayLayer::levelComplete();
    }
};#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

struct Click { int frame; bool down; bool p1; };

static std::vector<Click> g_rec, g_play;
static size_t g_next = 0;
static bool g_enabled = false;
static bool g_replay = false, g_inject = false;
static int g_deathFrame = -1, g_baseDeath = -1;
static int g_idx = -1, g_rel = -1, g_try = 0;
static int g_tick = 2;

static std::string tickText() {
    return "T:" + std::to_string(g_tick);
}

// 1:+1, 2:-1, 3:+2, 4:-2 ... (tick ile carpilir)
static int offsetFor(int t) {
    int k = (t + 1) / 2;
    return ((t % 2) ? k : -k) * g_tick;
}

static void pickClick(int death) {
    g_idx = -1;
    g_rel = -1;
    for (int i = (int)g_rec.size() - 1; i >= 0; --i) {
        if (g_rec[i].down && g_rec[i].frame <= death) {
            g_idx = i;
            break;
        }
    }
    if (g_idx < 0) return;
    for (int j = g_idx + 1; j < (int)g_rec.size(); ++j) {
        if (!g_rec[j].down && g_rec[j].p1 == g_rec[g_idx].p1) {
            g_rel = j;
            break;
        }
    }
}

static void buildPlay() {
    g_play = g_rec;
    int off = offsetFor(g_try);
    g_play[g_idx].frame = std::max(0, g_play[g_idx].frame + off);
    if (g_rel >= 0) {
        g_play[g_rel].frame = std::max(0, g_play[g_rel].frame + off);
    }
    std::stable_sort(g_play.begin(), g_play.end(),
        [](const Click& a, const Click& b) { return a.frame < b.frame; });
}

class $modify(DynGame, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool p1) {
        if (g_enabled && !g_inject && !g_replay && button == 1) {
            g_rec.push_back({m_gameState.m_currentProgress, down, p1});
        }
        GJBaseGameLayer::handleButton(down, button, p1);
    }

    void processCommands(float dt) {
        if (g_enabled && g_replay) {
            int f = m_gameState.m_currentProgress;
            g_inject = true;
            while (g_next < g_play.size() && g_play[g_next].frame <= f) {
                GJBaseGameLayer::handleButton(
                    g_play[g_next].down, 1, g_play[g_next].p1);
                g_next++;
            }
            g_inject = false;
        }
        GJBaseGameLayer::processCommands(dt);
    }
};

class $modify(DynPlay, PlayLayer) {
    struct Fields {
        ButtonSprite* tog = nullptr;
        ButtonSprite* tk = nullptr;
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto menu = CCMenu::create();
        menu->setPosition({45.f, 130.f});
        menu->setZOrder(100);

        m_fields->tog = ButtonSprite::create(g_enabled ? "Dyn ON" : "Dyn OFF");
        m_fields->tog->setScale(.6f);
        auto b1 = CCMenuItemSpriteExtra::create(
            m_fields->tog, this, menu_selector(DynPlay::onToggle));

        m_fields->tk = ButtonSprite::create(tickText().c_str());
        m_fields->tk->setScale(.6f);
        auto b2 = CCMenuItemSpriteExtra::create(
            m_fields->tk, this, menu_selector(DynPlay::onTick));
        b2->setPosition({0.f, -30.f});

        menu->addChild(b1);
        menu->addChild(b2);
        this->addChild(menu);
    }

    void onToggle(CCObject*) {
        g_enabled = !g_enabled;
        if (!g_enabled) {
            g_replay = false;
            g_rec.clear();
            g_deathFrame = -1;
        }
        m_fields->tog->setString(g_enabled ? "Dyn ON" : "Dyn OFF");
    }

    void onTick(CCObject*) {
        g_tick = (g_tick == 1) ? 2 : (g_tick == 2) ? 4 : (g_tick == 4) ? 8 : 1;
        m_fields->tk->setString(tickText().c_str());
    }

    void destroyPlayer(PlayerObject* p, GameObject* o) {
        if (g_enabled && g_deathFrame < 0) {
            g_deathFrame = m_gameState.m_currentProgress;
        }
        PlayLayer::destroyPlayer(p, o);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (!g_enabled) return;

        int maxTry = (int)Mod::get()->getSettingValue<int64_t>("max-try");

        if (g_deathFrame >= 0) {
            int d = g_deathFrame;
            g_deathFrame = -1;

            if (!g_replay) {
                pickClick(d);
                if (g_idx >= 0) {
                    g_replay = true;
                    g_baseDeath = d;
                    g_try = 1;
                }
            } else if (d > g_baseDeath + 2) {
                g_rec = g_play;
                g_baseDeath = d;
                pickClick(d);
                if (g_idx >= 0) {
                    g_try = 1;
                } else {
                    g_replay = false;
                }
            } else if (++g_try > maxTry) {
                g_replay = false;
            }

            if (g_replay) buildPlay();
        }

        g_next = 0;
        if (!g_replay) g_rec.clear();
    }

    void levelComplete() {
        g_replay = false;
        g_rec.clear();
        PlayLayer::levelComplete();
    }
};

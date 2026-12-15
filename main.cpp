#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>

using namespace geode::prelude;

// Parçacık sayısını azalt (CPU + fill-rate yükü düşer)
class $modify(FastParticles, CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int n, bool useBatch) {
        float s = Mod::get()->getSettingValue<double>("particle-scale");
        n = std::max(1u, (unsigned int)(n * s));
        return CCParticleSystemQuad::initWithTotalParticles(n, useBatch);
    }
};

// Gereksiz GL işlemlerini kapat
class $modify(FastDirector, CCDirector) {
    void drawScene() {
        glDisable(GL_DITHER);
        glDisable(GL_DEPTH_TEST);
        CCDirector::drawScene();
    }
};

#include <hiimjustin000.icon_randomizer_api/IconRandomizer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <dankmeme.globed2/soft-link/API.hpp>

using namespace geode::prelude;

void randomize(bool dual = false)
{
    if (Mod::get()->getSettingValue<bool>("cube"))
        IconRandomizer::randomize(RandomizeType::Cube, dual);
    if (Mod::get()->getSettingValue<bool>("ship"))
        IconRandomizer::randomize(RandomizeType::Ship, dual);
    if (Mod::get()->getSettingValue<bool>("ball"))
        IconRandomizer::randomize(RandomizeType::Ball, dual);
    if (Mod::get()->getSettingValue<bool>("ufo"))
        IconRandomizer::randomize(RandomizeType::Ufo, dual);
    if (Mod::get()->getSettingValue<bool>("wave"))
        IconRandomizer::randomize(RandomizeType::Wave, dual);
    if (Mod::get()->getSettingValue<bool>("robot"))
        IconRandomizer::randomize(RandomizeType::Robot, dual);
    if (Mod::get()->getSettingValue<bool>("spider"))
        IconRandomizer::randomize(RandomizeType::Spider, dual);
    if (Mod::get()->getSettingValue<bool>("swing"))
        IconRandomizer::randomize(RandomizeType::Swing, dual);
    if (Mod::get()->getSettingValue<bool>("jetpack"))
        IconRandomizer::randomize(RandomizeType::Jetpack, dual);
    if (Mod::get()->getSettingValue<bool>("deathEffect"))
        IconRandomizer::randomize(RandomizeType::DeathEffect, dual);
    if (Mod::get()->getSettingValue<bool>("trail"))
        IconRandomizer::randomize(RandomizeType::Trail, dual);
    if (Mod::get()->getSettingValue<bool>("shipFire"))
        IconRandomizer::randomize(RandomizeType::ShipFire, dual);
    if (Mod::get()->getSettingValue<bool>("animation"))
        IconRandomizer::randomize(RandomizeType::Animation, dual);
    if (Mod::get()->getSettingValue<bool>("explode"))
        IconRandomizer::randomize(RandomizeType::Explode, dual);
    if (Mod::get()->getSettingValue<bool>("color1"))
        IconRandomizer::randomize(RandomizeType::Color1, dual);
    if (Mod::get()->getSettingValue<bool>("color2"))
        IconRandomizer::randomize(RandomizeType::Color2, dual);
    if (Mod::get()->getSettingValue<bool>("glowColor"))
        IconRandomizer::randomize(RandomizeType::GlowColor, dual);
    if (Mod::get()->getSettingValue<bool>("glow"))
        IconRandomizer::randomize(RandomizeType::Glow, dual);
}

class $modify(PlayLayer) {

    void resetLevel() {
        auto gameManager = GameManager::sharedState();
        auto gameStatsManager = GameStatsManager::sharedState();
        auto effectManager = PlayLayer::m_levelSettings->m_effectManager;

        IconRandomizer::init();

        randomize(false);

        if (Loader::get()->getLoadedMod("weebify.separate_dual_icons"))
        {
            IconRandomizer::init();
            randomize(true);
        }

        if (globed::api::available())
        {
            globed::api::net::invalidateIcons();
            globed::api::game::updateLocalIcons();
        }

        int color1 = gameManager->getPlayerColor();
        int color2 = gameManager->getPlayerColor2();
        int glowColor = gameManager->getPlayerGlowColor();

        m_player1->updatePlayerFrame(gameManager->getPlayerFrame());
        m_player2->updatePlayerFrame(gameManager->getPlayerFrame());
        m_player1->m_robotAnimation1Enabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 18);
        m_player2->m_robotAnimation1Enabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 18);
        m_player1->m_robotAnimation2Enabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 19);
        m_player2->m_robotAnimation2Enabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 19);
        m_player1->m_spiderAnimationEnabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 20);
        m_player2->m_spiderAnimationEnabled = gameStatsManager->isItemEnabled(UnlockType::GJItem, 20);

        m_player1->updatePlayerShipFrame(gameManager->getPlayerShip());
        m_player2->updatePlayerShipFrame(gameManager->getPlayerShip());

        m_player1->createRobot(gameManager->getPlayerRobot());
        m_player2->createRobot(gameManager->getPlayerRobot());
        m_player1->createSpider(gameManager->getPlayerSpider());
        m_player2->createSpider(gameManager->getPlayerSpider());

        m_player1->resetStreak();
        m_player2->resetStreak();
        m_player1->setupStreak();
        m_player2->setupStreak();

        m_player1->setColor(gameManager->colorForIdx(color1));
        m_player2->setColor(gameManager->colorForIdx(color2));
        m_player1->setSecondColor(gameManager->colorForIdx(color2));
        m_player2->setSecondColor(gameManager->colorForIdx(color1));
        if (glowColor > -1)
        {
            m_player1->enableCustomGlowColor(gameManager->colorForIdx(glowColor));
            m_player2->enableCustomGlowColor(gameManager->colorForIdx(glowColor));
        }
        m_player1->updateGlowColor();
        m_player2->updateGlowColor();

        if (effectManager)
        {
            cocos2d::CCObject* obj;
            auto colorActions = effectManager->getAllColorActions();

            if (colorActions)
            {
                cocos2d::CCObject* obj; 
                for (auto obj : CCArrayExt(colorActions))
                {
                    auto action = static_cast<ColorAction*>(obj);

                    if (action)
                    {
                        if (action->m_playerColor == 1)
                        {
                            action->m_fromColor = m_player1->m_playerColor1;
                        }
                        else if (action->m_playerColor == 2)
                        {
                            action->m_fromColor = m_player1->m_playerColor2;
                        }
                        
                        // of course the specific player color actions don't actually use player color
                        if (action == effectManager->getColorAction(1005))
                        {
                            action->m_duration = 0;
                            action->m_fromColor = m_player1->m_playerColor1;
                            action->m_blending = true;
                        }

                        if (action == effectManager->getColorAction(1006))
                        {
                            action->m_duration = 0;
                            action->m_fromColor = m_player1->m_playerColor2;
                            action->m_blending = true;
                        }
                    }
                }
            }
        }

        if (GJBaseGameLayer::m_endPortal)
             GJBaseGameLayer::m_endPortal->updateColors(m_player1->m_playerColor1);
         if (GJBaseGameLayer::m_glitterParticles)
             GJBaseGameLayer::m_glitterParticles->setStartColor({ m_player1->m_playerColor1.r / 255.f, m_player1->m_playerColor1.g / 255.f, m_player1->m_playerColor1.b / 255.f, 1.f });
        m_progressFill->setColor(m_player1->m_playerColor1);

        PlayLayer::resetLevel();
    }
};
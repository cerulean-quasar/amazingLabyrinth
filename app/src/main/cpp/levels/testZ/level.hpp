#ifndef AMAZING_LABYRINTH_TESTZ_LEVEL_HPP
#define AMAZING_LABYRINTH_TESTZ_LEVEL_HPP
#include <chrono>
#include <boost/math/constants/constants.hpp>
#include "levels/basic/level.hpp"
#include "levelDrawer/modelTable/modelLoader.hpp"
#include "renderDetails/dark/renderDetails.hpp"
#include "loadData.hpp"

namespace testZ {
    class Level : public basic::Level {
    public:
        static char constexpr const *m_name = "testz";

        // todo: provide a standard way for calculating ball radius.  Right now it is done by basic::level and here...
        static float ballRadiusEstimate(float maxCoverageX, float maxCoverageY) { return (maxCoverageX + maxCoverageY)/16.0f; }

        struct Request : public basic::Level::Request {
            Request(levelDrawer::Adaptor levelDrawer, float maxCoverageZ, bool shadowsEnabled)
                    : basic::Level::Request(std::move(levelDrawer), maxCoverageZ, shadowsEnabled)
            {}

            void defaultRD() override {
                renderDetails::Query query(
                        renderDetails::DrawingStyle::dark1light,
                        renderDetails::FeatureList(
                                {renderDetails::Features::chaining,
                                 renderDetails::Features::color,
                                 renderDetails::Features::texture}),
                                {});

                float inBallRadius = ballRadiusEstimate(m_maxCoverageX, m_maxCoverageY);
                std::vector<glm::vec3> lightSources{glm::vec3(0.0f, 0.0f, m_maxCoverageZ + inBallRadius)};
                auto parameters = std::make_shared<renderDetails::ParametersDark>(
                        m_maxCoverageZ, m_maxCoverageX, m_maxCoverageY,
                        inBallRadius,
                        lightSources);

                /*
                renderDetails::Query query(
                        renderDetails::DrawingStyle::standard,
                        renderDetails::FeatureList(
                                {renderDetails::Features::color,
                                 renderDetails::Features::texture}),
                                {});

                auto parameters = gameConstants::getPerspectiveParameters();
                */
                m_levelDrawer.requestRenderDetails(query, parameters);
            }
        };

        Level(
                levelDrawer::Adaptor inLevelDrawer,
                std::shared_ptr<basic::LevelConfigData> const &lcd,
                std::shared_ptr<LevelSaveData> const &levelRestoreData,
                float maxZ,
                Request &request)
                : basic::Level(std::move(inLevelDrawer), lcd, maxZ, true, request),
                m_refreshedAfterStarter{false},
                m_ref1{},
                m_ref1data{},
                m_m1{1.0f},
                m_ref2{},
                m_ref2data{},
                m_m2{1.0f}
        {
            if (levelRestoreData == nullptr) {
                m_levelDrawer.setClearColor(glm::vec4{0.0f, 0.0f, 0.0f, 1.0f});
            } else {
                m_levelDrawer.setClearColor(glm::vec4{0.0f, 0.0f, 0.0f, 1.0f});
            }

            auto const &quad1Data = findModelsAndTextures("Quad1");
            m_ref1 = m_levelDrawer.addObject(quad1Data.models[0], getFirstTexture(quad1Data));

            m_m1 = glm::scale(glm::mat4(1.0f), glm::vec3{m_width/2, m_height/2, 1.0f});
            m_m1 = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, 0.0f, maxZ}) * m_m1;
            m_ref1data = m_levelDrawer.addModelMatrixForObject(m_ref1, m_m1);

            /*
            glm::mat4 mtemp = glm::scale(glm::mat4(1.0f), glm::vec3{m_width/2, m_height/2, 1.0f});
            mtemp = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, 0.0f, maxZ+m_height/60.0}) * mtemp;
            m_ref1data = m_levelDrawer.addModelMatrixForObject(m_ref1, mtemp);
             */

            auto const &quad2Data = findModelsAndTextures("Cube1");
            m_ref2 = m_levelDrawer.addObject(quad2Data.models[0], getFirstTexture(quad2Data));

            // +x
            m_m2 = glm::scale(glm::mat4(1.0f), glm::vec3{m_height/100.0f, m_height/20.0f, -m_mazeFloorZ/10.0});
            m_m2 = glm::translate(glm::mat4(1.0f), glm::vec3{m_width/6, 0.0f, -m_mazeFloorZ/10.0 + m_mazeFloorZ}) * m_m2;
            m_ref2data = m_levelDrawer.addModelMatrixForObject(m_ref2, m_m2);

            // +y
            m_m2 = glm::scale(glm::mat4(1.0f), glm::vec3{m_height/20.0, m_height/100.0f, -m_mazeFloorZ/10.0});
            m_m2 = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, m_width/6, -m_mazeFloorZ/10.0 + m_mazeFloorZ}) * m_m2;
            m_ref2data = m_levelDrawer.addModelMatrixForObject(m_ref2, m_m2);

            /* -x */
            //m_m2 = glm::scale(glm::mat4(1.0f), glm::vec3{m_height/100.0f, m_height/20.0f, (-m_mazeFloorZ)/2});
            //m_m2 = glm::translate(glm::mat4(1.0f), glm::vec3{-m_width/6, 0.0f, maxZ}) * m_m2;
            //m_ref2data = m_levelDrawer.addModelMatrixForObject(m_ref2, m_m2);

            /* -y */
            //m_m2 = glm::scale(glm::mat4(1.0f), glm::vec3{m_height/20.0f, m_height/100.0f, (-m_mazeFloorZ)/2});
            //m_m2 = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, -m_width/6, maxZ}) * m_m2;
            //m_ref2data = m_levelDrawer.addModelMatrixForObject(m_ref2, m_m2);

            /*
            auto const &quad3Data = findModelsAndTextures("Quad3");
            levelDrawer::DrawObjReference refq3 = m_levelDrawer.addObject(quad2Data.models[0], getFirstTexture(quad3Data));
             */

            //glm::mat4 mq3 = glm::scale(glm::mat4(1.0f), glm::vec3{m_width/4, m_height/4, 0.2f});
            //mq3 = glm::rotate(glm::mat4(1.0f), -boost::math::constants::pi<float>()/4.0f, glm::vec3{0.0f, 1.0f, 0.0f}) * mq3;
            //mq3 = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, 0.0f, maxZ+0.5f}) * mq3;
            //levelDrawer::DrawObjReference refq3data = m_levelDrawer.addModelMatrixForObject(refq3, mq3);

            /*
            renderDetails::Query standardQuery(renderDetails::DrawingStyle::standard,
                                               {renderDetails::Features::texture, renderDetails::Features::color},
                                               {});
            auto const &ballData = findModelsAndTextures(ModelNameBall);
            levelDrawer::DrawObjReference ref3 = m_levelDrawer.addObject(
                    ballData.models[0],
                    getFirstTexture(ballData),
                    standardQuery,
                    gameConstants::getPerspectiveParameters());

            glm::mat4 m3 = glm::scale(glm::mat4(1.0f), glm::vec3{m_height/40, m_height/40, m_height/40});
            m3 = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f, 0.0f, maxZ + m_height/40.0f}) * m3;
            m_levelDrawer.addModelMatrixForObject(ref3, m3);*/

            renderDetails::ParametersDark parameters(m_mazeFloorZ, m_width, m_height,
                                                     /*ballRadiusEstimate(m_width, m_height)*/ m_mazeFloorZ/80.0);

            parameters.pushBackLightSource(0.0f, 0.0f, true);

            m_levelDrawer.updateCommonObjectData(m_ref1, parameters);
        }

        bool updateData() override {
            if (m_refreshedAfterStarter >= 10) {
                return false;
            } else {
                m_refreshedAfterStarter++;
                return true;
            }
        }

        bool updateDrawObjects() override {
            m_levelDrawer.updateModelMatrixForObject(m_ref1, m_ref1data, m_m1);
            m_levelDrawer.updateModelMatrixForObject(m_ref2, m_ref2data, m_m2);
            return true;
        }

        void start() override {
            prevTime = std::chrono::high_resolution_clock::now();
        }

        void getLevelFinisherCenter(float &x, float &y, float &z) override {
            x = 0.0;
            y = 0.0;
            z = 0.0;
        }

        std::vector<uint8_t> saveData(levelTracker::GameSaveData const &gsd,
                                      char const *saveLevelDataKey) override;

        char const *name() override {
            return m_name;
        }

    private:
        static float ballRadius(float diagonal) { return diagonal/40.0f; }
        std::chrono::high_resolution_clock::time_point prevTime;

        uint32_t m_refreshedAfterStarter;
        levelDrawer::DrawObjReference m_ref1;
        levelDrawer::DrawObjDataReference m_ref1data;
        glm::mat4 m_m1;

        levelDrawer::DrawObjReference m_ref2;
        levelDrawer::DrawObjDataReference m_ref2data;
        glm::mat4 m_m2;
    };
}
#endif // AMAZING_LABYRINTH_TESTZ_LEVEL_HPP
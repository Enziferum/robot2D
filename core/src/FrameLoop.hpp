#pragma once

#include <robot2D/Application.hpp>
#include <robot2D/Core/Time.hpp>
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace robot2D::detail {
    class FrameLoop {
    public:
        FrameLoop(int fixedRate, unsigned maxSteps) :
            m_rate(fixedRate),
            m_budget(microsPerSecond * maxSteps) {
            if(fixedRate <= 0 || maxSteps == 0)
                throw std::invalid_argument("Fixed update rate and step limit must be positive");
        }

        template<typename Timer>
        void runFrame(Application& app, Timer& timer) {
            app.handleMessages();
            if(!app.isRunning())
                return;

            Time elapsed = timer.restart();
            if(consumeReset(app))
                elapsed = Time{};

            const auto micros = std::clamp<std::int64_t>(elapsed.asMicroSeconds(), 0, m_budget / m_rate + 1);
            m_phase += std::min(micros * m_rate, m_budget);
            while(m_phase >= microsPerSecond) {
                m_phase -= microsPerSecond;
                app.fixedUpdate(1.f / static_cast<float>(m_rate));
                if(!app.isRunning())
                    return;
                if(consumeReset(app)) {
                    timer.restart();
                    elapsed = Time{};
                    break;
                }
            }

            app.frameUpdate(elapsed.asSeconds());
            if(!app.isRunning())
                return;
            app.guiUpdate(app.m_resetFrameTime ? 0.f : elapsed.asSeconds());
            if(!app.isRunning())
                return;
            const auto alpha = static_cast<float>(m_phase) / static_cast<float>(microsPerSecond);
            app.render(app.m_resetFrameTime ? 0.f : alpha);
            if(consumeReset(app))
                timer.restart();
        }

    private:
        bool consumeReset(Application& app) {
            if(!std::exchange(app.m_resetFrameTime, false))
                return false;
            m_phase = 0;
            return true;
        }

        static constexpr std::int64_t microsPerSecond = 1000000;
        std::int64_t m_rate;
        std::int64_t m_budget;
        std::int64_t m_phase = 0;
    };
}

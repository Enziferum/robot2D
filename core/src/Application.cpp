/*********************************************************************
   (c) Alex Raag 2023
   https://github.com/Enziferum
   robot2D - Zlib license.
   This software is provided 'as-is', without any express or
   implied warranty. In no event will the authors be held
   liable for any damages arising from the use of this software.
   Permission is granted to anyone to use this software for any purpose,
   including commercial applications, and to alter it and redistribute
   it freely, subject to the following restrictions:
   1. The origin of this software must not be misrepresented;
   you must not claim that you wrote the original software.
   If you use this software in a product, an acknowledgment
   in the product documentation would be appreciated but
   is not required.
   2. Altered source versions must be plainly marked as such,
   and must not be misrepresented as being the original software.
   3. This notice may not be removed or altered from any
   source distribution.
*********************************************************************/

#include <robot2D/Application.hpp>

namespace robot2D {
    Application::Application() :
        m_running{true},
        m_window{nullptr} {
    }

    Application::~Application() {
    }

    void Application::destroy() {
    }

    void Application::handleEventFrame(const FrameEvents& events) {
        for(const auto& event : events.events) handleEvents(event);
    }

    void Application::handleEvents(const Event& event) {
        if(event.type() == Event::Type::Closed) m_running = false;
    }

    void Application::handleMessages() {
    }

    void Application::resetFrameTime() noexcept {
        m_resetFrameTime = true;
    }

    void Application::fixedUpdate(float stepSeconds) {
        update(stepSeconds);
    }

    void Application::frameUpdate(float) {
    }

    void Application::render(float) {
        render();
    }

    void Application::render() {
    }

    void Application::update(float deltaTime) {
        (void)deltaTime;
    }

    void Application::guiUpdate(float deltaTime) {
        (void)deltaTime;
    }

    void Application::setWindow(RenderWindow* window) {
        if(window == nullptr)
            return;
        m_window = window;
    }
}
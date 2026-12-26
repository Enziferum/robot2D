#pragma once

#include <memory>
#include <robot2D/Core/Event.hpp>
#include <robot2D/Graphics/RenderWindow.hpp>
#include <robot2D/Core/MessageBus.hpp>

namespace robot2D {

    namespace detail {
        class FrameLoop;
    }

    class Application {
    public:
        using Ptr = std::unique_ptr<Application>;
    public:
        Application();
        virtual ~Application() = 0;

        virtual void setup() = 0;
        /// Called once by Engine after attaching the window, including setup/loop failure.
        /// Must release partially initialized resources before the window/context dies.
        virtual void destroy();

        virtual void handleEventFrame(const FrameEvents& events);
        virtual void handleEvents(const robot2D::Event& event);
        virtual void handleMessages();
        virtual void fixedUpdate(float stepSeconds);
        virtual void frameUpdate(float elapsedSeconds);
        virtual void render(float alpha);

        virtual void update(float deltaTime);
        virtual void guiUpdate(float deltaTime);
        virtual void render();

        bool isRunning() const;
    protected:
        void resetFrameTime() noexcept;
        bool m_running;
        RenderWindow* m_window;
    private:
        friend class Engine;
        friend class detail::FrameLoop;
        bool m_resetFrameTime = false;
        void setWindow(RenderWindow* window);
    };

    inline bool Application::isRunning() const {
        return m_running;
    }
}
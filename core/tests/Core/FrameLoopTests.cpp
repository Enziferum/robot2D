#include <gtest/gtest.h>
#include "../../src/FrameLoop.hpp"
#include <limits>
#include <string>

namespace {
    struct TestClock {
        robot2D::Time next;

        robot2D::Time restart() {
            return std::exchange(next, robot2D::Time{});
        }
    };

    struct Probe : robot2D::Application {
        std::string calls;
        float step = 0.f;
        float elapsed = 0.f;
        float alpha = 0.f;
        TestClock timer;
        bool load = false;
        bool stop = false;

        void setup() override {
        }

        void handleMessages() override {
            calls += 'M';
        }

        void fixedUpdate(float dt) override {
            calls += 'F';
            step = dt;
            if(load) {
                timer.next = robot2D::Time{59000000};
                resetFrameTime();
                load = false;
            }
            if(stop)
                m_running = false;
        }

        void frameUpdate(float dt) override {
            calls += 'U';
            elapsed = dt;
        }

        void guiUpdate(float) override {
            calls += 'G';
        }

        void render(float fraction) override {
            calls += 'R';
            alpha = fraction;
        }

        void resume() {
            resetFrameTime();
        }
    };
}

TEST(FrameLoop, DeliversOneFrameAndInterpolatesBetweenTicks) {
    robot2D::detail::FrameLoop loop(60, 3);
    Probe app;
    app.timer.next = robot2D::Time{10000};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MUGR");
    EXPECT_FLOAT_EQ(app.alpha, .6f);
    app.timer.next = robot2D::Time{30000};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MUGRMFFUGR");
    EXPECT_FLOAT_EQ(app.alpha, .4f);
    EXPECT_FLOAT_EQ(app.step, 1.f / 60.f);
    EXPECT_FLOAT_EQ(app.elapsed, .03f);
}

TEST(FrameLoop, LongFrameDiscardsWholeExcessWithoutLeavingDebt) {
    robot2D::detail::FrameLoop loop(60, 3);
    Probe app;
    app.timer.next = robot2D::Time{59074005};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MFFFUGR");
    EXPECT_FLOAT_EQ(app.elapsed, 59.074005f);
    app.timer.next = robot2D::Time{16667};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MFFFUGRMFUGR");
}

TEST(FrameLoop, ResetDuringTickAbortsCatchUpAndRebasesTheClock) {
    robot2D::detail::FrameLoop loop(60, 3);
    Probe app;
    app.load = true;
    app.timer.next = robot2D::Time{50000};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MFUGR");
    EXPECT_FLOAT_EQ(app.elapsed, 0.f);
    EXPECT_FLOAT_EQ(app.alpha, 0.f);
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MFUGRMUGR");
    app.timer.next = robot2D::Time{16667};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MFUGRMUGRMFUGR");
}

TEST(FrameLoop, ResumeDropsBothPauseAndPreviousFraction) {
    robot2D::detail::FrameLoop loop(60, 3);
    Probe app;
    app.timer.next = robot2D::Time{15000};
    loop.runFrame(app, app.timer);
    app.resume();
    app.timer.next = robot2D::Time{std::numeric_limits<std::int64_t>::max()};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MUGRMUGR");
    EXPECT_FLOAT_EQ(app.alpha, 0.f);
    EXPECT_FLOAT_EQ(app.elapsed, 0.f);
}

TEST(FrameLoop, ShutdownStopsCatchUpBeforeMoreCallbacks) {
    robot2D::detail::FrameLoop loop(60, 3);
    Probe app;
    app.stop = true;
    app.timer.next = robot2D::Time{50000};
    loop.runFrame(app, app.timer);
    EXPECT_EQ(app.calls, "MF");
}

TEST(FrameLoop, LegacyCallbacksUseTheSameFixedStepAndOneRender) {
    struct Legacy : robot2D::Application {
        std::string calls;
        void setup() override {
        }
        void update(float) override {
            calls += 'U';
        }
        void render() override {
            calls += 'R';
        }
    } app;
    robot2D::detail::FrameLoop loop(100, 2);
    TestClock timer{robot2D::Time{90000}};
    loop.runFrame(app, timer);
    EXPECT_EQ(app.calls, "UUR");
}

TEST(FrameLoop, RejectsInvalidConfiguration) {
    EXPECT_THROW(robot2D::detail::FrameLoop(0, 3), std::invalid_argument);
    EXPECT_THROW(robot2D::detail::FrameLoop(-1, 3), std::invalid_argument);
    EXPECT_THROW(robot2D::detail::FrameLoop(60, 0), std::invalid_argument);
}

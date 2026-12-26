# Application and frame timing

An application owns game state. Engine owns the application's lifetime, the desktop event pump, the window and the simulation clock. All callbacks run on the engine thread. Keep graphics operations on the thread that owns the current context.

## One frame

After attaching the window, Engine calls `setup()` and restarts its monotonic clock. For each frame it runs these stages in order.

| Callback | Frequency | Purpose |
| --- | --- | --- |
| `handleEventFrame(const FrameEvents&)` | Once | Read the frame's input. The default dispatches each event to `handleEvents()`. |
| `handleMessages()` | Once | Dispatch pending application messages, including on frames with zero ticks. |
| `fixedUpdate(float stepSeconds)` | Zero to `maxFixedStepsPerFrame` | Advance authoritative state, including physics and combat. |
| `frameUpdate(float elapsedSeconds)` | Once | Update presentation or pump prepared resources. |
| `guiUpdate(float elapsedSeconds)` | Once | Run the GUI integration. |
| `render(float alpha)` | Once | Draw the current frame. The application still presents it with `m_window -> display()`. |

A close event can end the loop before dispatch. Setting `m_running` to false during messages or updates skips subsequent stages. Engine calls `destroy()` once after attaching the window, including on setup or loop failure, before releasing the application and its window.

## Clocks and overload

`EngineConfiguration::fixedUpdateRate` defaults to 60 Hz. The third positional constructor argument sets this rate. Rendering is paced separately by the window, presentation and available CPU/GPU time. The default `maxFixedStepsPerFrame` is 3. Both settings must be positive or Engine throws `std::invalid_argument` before setup.

The clock is sampled after input and messages. The accumulator adds at most one frame's step budget and preserves any earlier fractional step. At 60 Hz a 200 ms stall adds 50 ms with the default budget. The excess is discarded. Sustained overload slows simulation relative to real time. Frame and GUI callbacks still receive measured elapsed seconds. Bound any large animation deltas locally.

Keep held input across ticks. Queue one-shot actions until a fixed tick consumes them. Dispatching a message once per frame means a message produced during simulation waits until the next frame.

After a blocking load or when leaving pause, call the protected `resetFrameTime()` on the engine thread. A reset during input or messages drops elapsed time and the old fractional step. A reset inside a fixed tick lets that tick finish, cancels remaining ticks and restarts the clock. Remaining frame callbacks receive zero elapsed time and interpolation restarts at zero. During frame, GUI or render callbacks the reset takes effect for remaining callbacks and rebases the clock at frame end. Reset both visual snapshots when teleporting or switching levels.

## Example

`alpha` is the fractional progress to the next tick in [0, 1). Interpolating the previous and current snapshots adds up to one tick of visual latency. Keep the interpolated result out of the simulation.

```cpp
#include <robot2D/Engine.hpp>

class Game final : public robot2D::Application {
public:
    void setup() override {
        previous = position;
    }

    void fixedUpdate(float seconds) override {
        previous = position;
        position += velocity * seconds;
    }

    void frameUpdate(float seconds) override {
        elapsed += seconds;
    }

    void render(float alpha) override {
        const float x = previous + (position - previous) * alpha;
        draw(x, elapsed);
        m_window -> display();
    }

    void resumeAt(float x) {
        previous = position = x;
        resetFrameTime();
    }

private:
    void draw(float x, float seconds);
    float previous = 0.f;
    float position = 0.f;
    float velocity = 120.f;
    float elapsed = 0.f;
};
```

Supply the application's drawing function and run the game with `robot2D::runEngine`. If interpolation is unnecessary, draw current state in the existing parameterless `render()` override.

## Migration

* Rebuild the library and all C++ clients together. The virtual interface and configuration layout changed.
* Rename direct uses of `EngineConfiguration::maxFrameRate` to `fixedUpdateRate`. Positional construction keeps its old meaning.
* The default `fixedUpdate(step)` calls the legacy virtual `update(step)`. Move simulation into `fixedUpdate` and update any direct scripted calls at the same time. Override `frameUpdate` for work that runs once per frame.
* The default `render(alpha)` calls `render()`. Override one overload. Calling the default from the new override also invokes the legacy method.
* Message dispatch used to run per tick. Move tick-dependent work to `fixedUpdate`. Remove local catch-up counters and load-time debt once the engine owns these policies.

#pragma once
#include <Arduino.h>

typedef void (*SchedulerCallback)();

/**
 * @brief Manages non-blocking timers for scheduling automated sequence events.
 * Handles timers for Automatic Flip, Automatic Lift, Cooking Finished, and Buzzer alerts.
 */
class Scheduler {
public:
    /**
     * @brief Construct a new Scheduler object.
     */
    Scheduler();

    /**
     * @brief Initializes the scheduler.
     */
    void begin();

    /**
     * @brief Updates and checks active timers. Executed in the main loop.
     */
    void update();

    /**
     * @brief Schedules an automatic flip command.
     * @param delayMs Delay in milliseconds before executing the callback.
     * @param cb Callback function.
     */
    void scheduleFlip(uint32_t delayMs, SchedulerCallback cb);

    /**
     * @brief Schedules an automatic lift command.
     * @param delayMs Delay in milliseconds.
     * @param cb Callback function.
     */
    void scheduleLift(uint32_t delayMs, SchedulerCallback cb);

    /**
     * @brief Schedules a cooking finished sequence.
     * @param delayMs Delay in milliseconds.
     * @param cb Callback function.
     */
    void scheduleFinish(uint32_t delayMs, SchedulerCallback cb);

    /**
     * @brief Schedules a buzzer chirp or pattern sequence.
     * @param delayMs Delay in milliseconds.
     * @param cb Callback function.
     */
    void scheduleBuzzer(uint32_t delayMs, SchedulerCallback cb);

    /**
     * @brief Cancels all scheduled timers.
     */
    void cancelAll();

    /**
     * @brief Cancels the flip timer.
     */
    void cancelFlip();

    /**
     * @brief Cancels the lift timer.
     */
    void cancelLift();

    /**
     * @brief Cancels the cook finish timer.
     */
    void cancelFinish();

    /**
     * @brief Cancels the buzzer timer.
     */
    void cancelBuzzer();

    // Timer states
    bool isFlipTimerActive() const;
    bool isLiftTimerActive() const;
    bool isFinishTimerActive() const;
    bool isBuzzerTimerActive() const;

    // Remaining duration checks
    uint32_t getFlipTimeLeft() const;
    uint32_t getFinishTimeLeft() const;

private:
    struct Timer {
        uint32_t startTime;
        uint32_t duration;
        SchedulerCallback callback;
        bool active;
        const char* name;
    };

    Timer m_flipTimer;
    Timer m_liftTimer;
    Timer m_finishTimer;
    Timer m_buzzerTimer;

    /**
     * @brief Evaluates an individual timer struct, executing callback if timed out.
     */
    void updateTimer(Timer& timer);
};

extern Scheduler scheduler;

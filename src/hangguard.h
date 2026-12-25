// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QTimer>

#include <chrono>
#include <csignal>
#include <ctime>

// Kernel dead-man timer for as long as the overlays are on screen. They cover
// every output and take the keyboard, and only the GUI thread can dismiss them.
// If it stops running (a render thread stuck in the driver, a stopped process)
// the desktop would stay out of reach. The kernel then kills the process and
// the compositor removes its windows. A watcher thread could not do this for a
// stopped process.
class HangGuard final
{
public:
    explicit HangGuard(std::chrono::milliseconds limit)
        : m_limit(limit)
    {
        sigevent event {};
        event.sigev_notify = SIGEV_SIGNAL;
        event.sigev_signo = SIGKILL;
        m_valid = timer_create(CLOCK_MONOTONIC, &event, &m_timer) == 0;
        m_heartbeat.setInterval(limit / 8);
        QObject::connect(&m_heartbeat, &QTimer::timeout, &m_heartbeat, [this] { arm(m_limit); });
    }
    ~HangGuard()
    {
        if (m_valid) timer_delete(m_timer);
    }
    Q_DISABLE_COPY_MOVE(HangGuard)

    void start()
    {
        arm(m_limit);
        m_heartbeat.start();
    }
    void stop()
    {
        m_heartbeat.stop();
        arm(std::chrono::milliseconds::zero()); // Disarms.
    }
    bool isActive() const { return m_heartbeat.isActive(); }

private:
    void arm(std::chrono::milliseconds limit)
    {
        if (!m_valid) return;
        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(limit);
        itimerspec deadline {};
        deadline.it_value.tv_sec = seconds.count();
        deadline.it_value.tv_nsec = std::chrono::nanoseconds(limit - seconds).count();
        timer_settime(m_timer, 0, &deadline, nullptr);
    }

    const std::chrono::milliseconds m_limit;
    timer_t m_timer {};
    bool m_valid = false;
    QTimer m_heartbeat;
};

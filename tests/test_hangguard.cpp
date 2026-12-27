// SPDX-License-Identifier: GPL-3.0-or-later
#include "hangguard.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QTest>

#include <sys/wait.h>
#include <unistd.h>

using namespace std::chrono_literals;

// The guard kills its whole process, so each scenario runs in a child.
class HangGuardTest final : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void outcome_data()
    {
        QTest::addColumn<QByteArray>("scenario");
        QTest::addColumn<bool>("killed");
        QTest::newRow("blocked-gui-thread") << QByteArray("blocked") << true;
        QTest::newRow("stopped-process") << QByteArray("stopped") << true;
        QTest::newRow("running-event-loop") << QByteArray("running") << false;
        QTest::newRow("blocked-after-stop") << QByteArray("disarmed") << false;
        QTest::newRow("blocked-after-destruction") << QByteArray("destroyed") << false;
    }

    void outcome()
    {
        QFETCH(QByteArray, scenario);
        QFETCH(bool, killed);
        const auto executable = QCoreApplication::applicationFilePath().toLocal8Bit();
        const pid_t child = fork();
        QVERIFY(child >= 0);
        if (child == 0) {
            execl(executable.constData(), executable.constData(), "--scenario", scenario.constData(), nullptr);
            _exit(127);
        }
        int status = 0;
        QElapsedTimer timer;
        timer.start();
        pid_t reaped = 0;
        while (reaped == 0 && !timer.hasExpired(20000)) {
            reaped = waitpid(child, &status, WNOHANG);
            if (reaped == 0) QTest::qSleep(10);
        }
        if (reaped == 0) {
            kill(child, SIGKILL);
            waitpid(child, &status, 0);
            QFAIL("The scenario neither finished nor was killed by the guard");
        }
        if (killed) {
            QVERIFY(WIFSIGNALED(status));
            QCOMPARE(WTERMSIG(status), SIGKILL);
        } else {
            QVERIFY(WIFEXITED(status));
            QCOMPARE(WEXITSTATUS(status), 0);
        }
    }
};

static int runScenario(const QByteArray &scenario)
{
    // Only a healthy event loop depends on being scheduled in time. Give it room
    // for a loaded builder; the other outcomes hold for any limit.
    const auto limit = scenario == "running" ? 4000ms : 1000ms;
    const auto pastLimit = limit + 1000ms;
    {
        HangGuard guard(limit);
        guard.start();
        if (scenario == "blocked") {
            QTest::qSleep(30000);
        } else if (scenario == "stopped") {
            raise(SIGSTOP);
            pause();
        } else if (scenario == "running") {
            QTimer::singleShot(pastLimit, qApp, &QCoreApplication::quit);
            QCoreApplication::exec();
        } else if (scenario == "disarmed") {
            guard.stop();
            QTest::qSleep(int(pastLimit.count()));
        }
    }
    if (scenario == "destroyed") QTest::qSleep(int(pastLimit.count()));
    return 0;
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    if (argc == 3 && qstrcmp(argv[1], "--scenario") == 0) return runScenario(argv[2]);
    HangGuardTest test;
    return QTest::qExec(&test, argc, argv);
}
#include "test_hangguard.moc"

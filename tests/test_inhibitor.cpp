// SPDX-License-Identifier: GPL-3.0-or-later
#include "../src/inhibitor.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusContext>
#include <QDBusError>
#include <QDBusObjectPath>
#include <QDBusVirtualObject>
#include <QElapsedTimer>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTest>
#include <QThread>
#include <atomic>

class FakeScreenSaver final : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.ScreenSaver")

public:
    uint cookie = 0;
    bool reject = false;
    int inhibitCalls = 0;
    QList<uint> releasedCookies;
    QString appName;
    QString reason;

public Q_SLOTS:
    uint Inhibit(const QString &app, const QString &why)
    {
        ++inhibitCalls;
        appName = app;
        reason = why;
        if (reject) {
            sendErrorReply(QDBusError::Failed, QStringLiteral("ScreenSaver refused inhibition"));
        }
        return cookie;
    }

    void UnInhibit(uint value)
    {
        releasedCookies.append(value);
    }
};

class FakePowerManagement final : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.PowerManagement.Inhibit")

public:
    uint cookie = 42;
    bool reject = false;
    int inhibitCalls = 0;
    QList<uint> releasedCookies;
    QString appName;
    QString reason;

public Q_SLOTS:
    uint Inhibit(const QString &app, const QString &why)
    {
        ++inhibitCalls;
        appName = app;
        reason = why;
        if (reject) {
            sendErrorReply(QDBusError::Failed, QStringLiteral("PowerManagement refused inhibition"));
        }
        return cookie;
    }

    void UnInhibit(uint value)
    {
        releasedCookies.append(value);
    }
};

class FakePolicyAgent final : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.Solid.PowerManagement.PolicyAgent")

public:
    bool held = false;
    bool reject = false;
    QList<uint> queriedPolicies;

public Q_SLOTS:
    bool HasInhibition(uint policies)
    {
        queriedPolicies.append(policies);
        if (reject) sendErrorReply(QDBusError::Failed, QStringLiteral("PolicyAgent refused the query"));
        return held;
    }
};

// Grants an inhibition like a healthy portal, then never answers again. It has
// its own connection and thread because the inhibitor blocks on some calls.
class HungPortal final : public QDBusVirtualObject
{
public:
    std::atomic<int> closeCalls = 0;

    QString introspect(const QString &) const override { return {}; }
    bool handleMessage(const QDBusMessage &message, const QDBusConnection &connection) override
    {
        if (message.member() == QStringLiteral("Close")) ++closeCalls;
        if (message.member() != QStringLiteral("Inhibit")) return true; // Handled, but never replied to.
        QString sender = message.service().mid(1);
        sender.replace(QLatin1Char('.'), QLatin1Char('_'));
        const auto token = qdbus_cast<QVariantMap>(message.arguments().at(2)).value(QStringLiteral("handle_token"));
        const QString path = QStringLiteral("/org/freedesktop/portal/desktop/request/%1/%2").arg(sender, token.toString());
        connection.send(message.createReply(QVariant::fromValue(QDBusObjectPath(path))));
        auto response = QDBusMessage::createSignal(path, QStringLiteral("org.freedesktop.portal.Request"),
                                                   QStringLiteral("Response"));
        response << uint(0) << QVariantMap();
        return connection.send(response);
    }
};

class InhibitorTest final : public QObject
{
    Q_OBJECT

private:
    FakeScreenSaver m_screenSaver;
    FakePowerManagement m_power;

    bool registerScreenSaver()
    {
        auto bus = QDBusConnection::sessionBus();
        return bus.registerObject(QStringLiteral("/ScreenSaver"), &m_screenSaver, QDBusConnection::ExportAllSlots)
            && bus.registerService(QStringLiteral("org.freedesktop.ScreenSaver"));
    }

    bool registerPowerManagement()
    {
        auto bus = QDBusConnection::sessionBus();
        return bus.registerObject(QStringLiteral("/org/freedesktop/PowerManagement/Inhibit"),
                                  &m_power, QDBusConnection::ExportAllSlots)
            && bus.registerService(QStringLiteral("org.freedesktop.PowerManagement"));
    }

private Q_SLOTS:
    void initTestCase()
    {
        const auto bus = QDBusConnection::sessionBus();
        QVERIFY(bus.isConnected());
        const auto portal = bus.interface()->isServiceRegistered(QStringLiteral("org.freedesktop.portal.Desktop"));
        QVERIFY(portal.isValid());
        QVERIFY(!portal.value());
    }

    void init()
    {
        m_screenSaver.cookie = 0;
        m_screenSaver.reject = false;
        m_screenSaver.inhibitCalls = 0;
        m_screenSaver.releasedCookies.clear();
        m_screenSaver.appName.clear();
        m_screenSaver.reason.clear();
        m_power.cookie = 42;
        m_power.reject = false;
        m_power.inhibitCalls = 0;
        m_power.releasedCookies.clear();
        m_power.appName.clear();
        m_power.reason.clear();
    }

    void cleanup()
    {
        auto bus = QDBusConnection::sessionBus();
        bus.unregisterService(QStringLiteral("org.freedesktop.ScreenSaver"));
        bus.unregisterService(QStringLiteral("org.freedesktop.PowerManagement"));
        bus.unregisterObject(QStringLiteral("/ScreenSaver"));
        bus.unregisterObject(QStringLiteral("/org/freedesktop/PowerManagement/Inhibit"));
    }

    void acquireAndRelease_data()
    {
        QTest::addColumn<uint>("screenSaverCookie");
        QTest::addColumn<uint>("powerCookie");
        QTest::newRow("zero-screen-saver-cookie") << uint(0) << uint(42);
        QTest::newRow("zero-power-cookie") << uint(17) << uint(0);
    }

    void acquireAndRelease()
    {
        QFETCH(uint, screenSaverCookie);
        QFETCH(uint, powerCookie);
        m_screenSaver.cookie = screenSaverCookie;
        m_power.cookie = powerCookie;
        QVERIFY(registerScreenSaver());
        QVERIFY(registerPowerManagement());
        Inhibitor inhibitor;
        QSignalSpy acquired(&inhibitor, &Inhibitor::acquired);
        QSignalSpy failed(&inhibitor, &Inhibitor::failed);

        inhibitor.acquire();
        QCOMPARE(acquired.count(), 1);
        QCOMPARE(failed.count(), 0);
        QVERIFY(inhibitor.isHeld());
        QCOMPARE(m_screenSaver.inhibitCalls, 1);
        QCOMPARE(m_power.inhibitCalls, 1);
        QCOMPARE(m_screenSaver.appName, QStringLiteral("plasma-visual-screensaver"));
        QCOMPARE(m_power.appName, m_screenSaver.appName);
        QCOMPARE(m_screenSaver.reason, QStringLiteral("Visual screensaver is active"));
        QCOMPARE(m_power.reason, m_screenSaver.reason);

        inhibitor.acquire();
        QCOMPARE(acquired.count(), 2);
        QCOMPARE(m_screenSaver.inhibitCalls, 1);
        QCOMPARE(m_power.inhibitCalls, 1);
        inhibitor.release();
        QVERIFY(!inhibitor.isHeld());
        QTRY_COMPARE(m_screenSaver.releasedCookies, QList<uint>{screenSaverCookie});
        QTRY_COMPARE(m_power.releasedCookies, QList<uint>{powerCookie});

        // A second release must not reuse either cookie.
        inhibitor.release();
        inhibitor.acquire();
        QCOMPARE(acquired.count(), 3);
        QCOMPARE(m_screenSaver.inhibitCalls, 2);
        QCOMPARE(m_power.inhibitCalls, 2);
        inhibitor.release();
        QTRY_COMPARE(m_screenSaver.releasedCookies, (QList<uint>{screenSaverCookie, screenSaverCookie}));
        QTRY_COMPARE(m_power.releasedCookies, (QList<uint>{powerCookie, powerCookie}));
    }

    void screenSaverFailure_data()
    {
        QTest::addColumn<bool>("servicePresent");
        QTest::newRow("absent") << false;
        QTest::newRow("method-rejected") << true;
    }

    void screenSaverFailure()
    {
        QFETCH(bool, servicePresent);
        if (servicePresent) {
            m_screenSaver.reject = true;
            QVERIFY(registerScreenSaver());
        }
        m_power.cookie = 0;
        QVERIFY(registerPowerManagement());
        Inhibitor inhibitor;
        QSignalSpy acquired(&inhibitor, &Inhibitor::acquired);
        QSignalSpy failed(&inhibitor, &Inhibitor::failed);

        inhibitor.acquire();
        QCOMPARE(acquired.count(), 0);
        QCOMPARE(failed.count(), 1);
        QVERIFY(!inhibitor.isHeld());
        QCOMPARE(m_power.inhibitCalls, 1);
        QTRY_COMPARE(m_power.releasedCookies, QList<uint>{0});
        QVERIFY(m_screenSaver.releasedCookies.isEmpty());
        const auto error = failed.first().first().toString();
        QCOMPARE(error, inhibitor.lastError());
        QVERIFY(error.contains(QStringLiteral("ScreenSaver inhibition failed:")));
        QVERIFY(error.contains(QStringLiteral("; "))); // Includes the portal failure.
        if (servicePresent) {
            QCOMPARE(m_screenSaver.inhibitCalls, 1);
            QVERIFY(error.contains(QStringLiteral("ScreenSaver refused inhibition")));
            m_screenSaver.reject = false;
        } else {
            QVERIFY(registerScreenSaver());
        }

        // Failure must leave acquisition reusable, without releasing the
        // rolled-back suspend cookie again during the next release.
        inhibitor.acquire();
        QCOMPARE(acquired.count(), 1);
        QCOMPARE(failed.count(), 1);
        QVERIFY(inhibitor.isHeld());
        inhibitor.release();
        QTRY_COMPARE(m_screenSaver.releasedCookies, QList<uint>{0});
        QTRY_COMPARE(m_power.releasedCookies, (QList<uint>{0, 0}));
    }

    void powerManagementFailure_data()
    {
        QTest::addColumn<bool>("servicePresent");
        QTest::newRow("absent") << false;
        QTest::newRow("method-rejected") << true;
    }

    void powerManagementFailure()
    {
        QFETCH(bool, servicePresent);
        if (servicePresent) {
            m_power.reject = true;
            QVERIFY(registerPowerManagement());
        }
        QVERIFY(registerScreenSaver());
        Inhibitor inhibitor;
        QSignalSpy acquired(&inhibitor, &Inhibitor::acquired);
        QSignalSpy failed(&inhibitor, &Inhibitor::failed);

        inhibitor.acquire();
        QCOMPARE(acquired.count(), 1);
        QCOMPARE(failed.count(), 0);
        QVERIFY(inhibitor.isHeld());
        QCOMPARE(m_screenSaver.inhibitCalls, 1);
        QCOMPARE(m_power.inhibitCalls, servicePresent ? 1 : 0);
        inhibitor.release();
        QVERIFY(!inhibitor.isHeld());
        QTRY_COMPARE(m_screenSaver.releasedCookies, QList<uint>{0});
        QVERIFY(m_power.releasedCookies.isEmpty());
    }

    void destructionReleasesCookiesOnce_data()
    {
        QTest::addColumn<bool>("releaseFirst");
        QTest::addColumn<bool>("screenSaverRejects");
        QTest::newRow("held") << false << false;
        QTest::newRow("already-released") << true << false;
        QTest::newRow("partial-failure") << false << true;
    }

    void destructionReleasesCookiesOnce()
    {
        QFETCH(bool, releaseFirst);
        QFETCH(bool, screenSaverRejects);
        m_screenSaver.reject = screenSaverRejects;
        m_power.cookie = 0;
        QVERIFY(registerScreenSaver());
        QVERIFY(registerPowerManagement());
        {
            Inhibitor inhibitor;
            inhibitor.acquire();
            QCOMPARE(inhibitor.isHeld(), !screenSaverRejects);
            if (releaseFirst) inhibitor.release();
        }
        QTRY_COMPARE(m_power.releasedCookies, QList<uint>{0});
        if (screenSaverRejects) {
            QVERIFY(m_screenSaver.releasedCookies.isEmpty());
        } else {
            QTRY_COMPARE(m_screenSaver.releasedCookies, QList<uint>{0});
        }
    }

    void reportsOtherInhibitions_data()
    {
        QTest::addColumn<bool>("servicePresent");
        QTest::addColumn<bool>("held");
        QTest::addColumn<bool>("reject");
        QTest::addColumn<bool>("expected");
        QTest::newRow("held") << true << true << false << true;
        QTest::newRow("not-held") << true << false << false << false;
        // An unanswered query must not keep the screensaver from starting.
        QTest::newRow("absent") << false << true << false << false;
        QTest::newRow("method-rejected") << true << true << true << false;
    }

    void reportsOtherInhibitions()
    {
        QFETCH(bool, servicePresent);
        QFETCH(bool, held);
        QFETCH(bool, reject);
        QFETCH(bool, expected);
        const auto service = QStringLiteral("org.kde.Solid.PowerManagement");
        const auto path = QStringLiteral("/org/kde/Solid/PowerManagement/PolicyAgent");
        FakePolicyAgent agent;
        agent.held = held;
        agent.reject = reject;
        auto bus = QDBusConnection::sessionBus();
        const auto unregister = qScopeGuard([&] {
            bus.unregisterService(service);
            bus.unregisterObject(path);
        });
        if (servicePresent) {
            QVERIFY(bus.registerObject(path, &agent, QDBusConnection::ExportAllSlots));
            QVERIFY(bus.registerService(service));
        }
        QCOMPARE(Inhibitor::heldByOthers(), expected);
        // Only display inhibitions count, not applications blocking suspend.
        QCOMPARE(agent.queriedPolicies, servicePresent ? QList<uint>{4} : QList<uint>{});
    }

    void releaseDoesNotWaitForHungPortal()
    {
        HungPortal portal;
        QThread thread;
        portal.moveToThread(&thread);
        thread.start();
        const auto name = QStringLiteral("hung-portal");
        auto bus = QDBusConnection::connectToBus(QDBusConnection::SessionBus, name);
        const auto cleanUp = qScopeGuard([&] {
            QDBusConnection::disconnectFromBus(name);
            thread.quit();
            thread.wait();
        });
        QVERIFY(bus.registerVirtualObject(QStringLiteral("/org/freedesktop/portal/desktop"), &portal,
                                          QDBusConnection::SubPath));
        QVERIFY(bus.registerService(QStringLiteral("org.freedesktop.portal.Desktop")));
        Inhibitor inhibitor;
        QSignalSpy acquired(&inhibitor, &Inhibitor::acquired);
        inhibitor.acquire();
        QTRY_COMPARE(acquired.count(), 1);

        // The dismissal runs this while the overlays may still cover the desktop.
        QElapsedTimer timer;
        timer.start();
        inhibitor.release();
        QVERIFY2(timer.elapsed() < 1000, qPrintable(QString::number(timer.elapsed())));
        QVERIFY(!inhibitor.isHeld());
        QTRY_COMPARE(portal.closeCalls.load(), 1);
    }

    void bothServicesAbsent()
    {
        Inhibitor inhibitor;
        QSignalSpy acquired(&inhibitor, &Inhibitor::acquired);
        QSignalSpy failed(&inhibitor, &Inhibitor::failed);

        inhibitor.acquire();
        QCOMPARE(acquired.count(), 0);
        QCOMPARE(failed.count(), 1);
        QVERIFY(!inhibitor.isHeld());
        QVERIFY(inhibitor.lastError().contains(QStringLiteral("PowerManagement inhibition failed:")));
        QVERIFY(inhibitor.lastError().contains(QStringLiteral("ScreenSaver inhibition failed:")));
    }
};

QTEST_GUILESS_MAIN(InhibitorTest)
#include "test_inhibitor.moc"

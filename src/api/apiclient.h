#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

class QNetworkReply;

class ApiClient : public QObject {
    Q_OBJECT
    QML_ELEMENT

public:
    explicit ApiClient(QObject *parent = nullptr);

    Q_INVOKABLE void get(const QUrl &url);
    Q_INVOKABLE void postGraphQL(const QUrl &url, const QString &query);

    // Entur journey planner: trips between two NSR:StopPlace ids
    Q_INVOKABLE void fetchTrips(const QString &fromPlace, const QString &toPlace, int count = 5);

signals:
    void finished(const QUrl &url, const QVariant &json);
    void tripsReceived(const QVariantList &tripPatterns);
    void errorOccurred(const QUrl &url, const QString &message);

private:
    void handleReply(QNetworkReply *reply, const QUrl &url);

    QNetworkAccessManager m_manager;
};

#endif // APICLIENT_H

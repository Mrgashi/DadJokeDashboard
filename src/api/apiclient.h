#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

#include <functional>

class ApiClient : public QObject {
    Q_OBJECT
    QML_ELEMENT

public:
    explicit ApiClient(QObject *parent = nullptr);

    // Dagens strømpris fra hvakosterstrommen.no for prisområde NO1–NO5
    Q_INVOKABLE void fetchPrices(const QString &area = QStringLiteral("NO1"));

signals:
    void pricesReceived(const QVariantList &prices);
    void errorOccurred(const QString &message);

private:
    // Asynkron GET: parser JSON og kaller onJson, eller sender errorOccurred
    void getJson(const QUrl &url, std::function<void(const QVariant &)> onJson);

    QNetworkAccessManager m_manager;
};

#endif // APICLIENT_H

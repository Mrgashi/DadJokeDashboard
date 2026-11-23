#include "apiclient.h"

#include <QDate>
#include <QJsonDocument>
#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(QObject *parent)
    : QObject(parent)
{}

void ApiClient::getJson(const QUrl &url, std::function<void(const QVariant &)> onJson) {
    QNetworkReply *reply = m_manager.get(QNetworkRequest(url));

    connect(reply, &QNetworkReply::finished, this, [this, reply, onJson]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit errorOccurred(reply->errorString());
            return;
        }

        QJsonParseError parseError;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            emit errorOccurred(tr("Ugyldig JSON: %1").arg(parseError.errorString()));
            return;
        }

        onJson(doc.toVariant());
    });
}

void ApiClient::fetchPrices(const QString &area) {
    // Eksempel: https://www.hvakosterstrommen.no/api/v1/prices/2026/11-23_NO1.json
    const QUrl url(QStringLiteral("https://www.hvakosterstrommen.no/api/v1/prices/%1_%2.json")
                       .arg(QDate::currentDate().toString(QStringLiteral("yyyy/MM-dd")), area));

    getJson(url, [this](const QVariant &json) {
        const QVariantList prices = json.toList();
        if (prices.isEmpty())
            emit errorOccurred(tr("Ingen priser for valgt dag"));
        else
            emit pricesReceived(prices);
    });
}

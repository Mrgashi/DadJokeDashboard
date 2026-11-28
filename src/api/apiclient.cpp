#include "apiclient.h"

#include <QJsonParseError>
#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(QObject *parent)
    : QObject(parent) {}

void ApiClient::get(const QUrl &url) {
    if (m_reply)                       // én forespørsel om gangen
        return;

    QNetworkRequest req(url);
    req.setRawHeader("Accept", "application/json");
    req.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("testing_school_project"));
    req.setTransferTimeout(10000);     // avbryt etter 10 sekunder

    m_reply = m_nam.get(req);
    emit busyChanged();
    connect(m_reply, &QNetworkReply::finished, this, &ApiClient::onFinished);
}

void ApiClient::onFinished() {
    QNetworkReply *reply = m_reply;
    m_reply = nullptr;
    reply->deleteLater();              // aldri delete direkte i en slot
    emit busyChanged();

    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (status == 429) {
        emit failed(tr("For mange forespørsler. Prøv igjen om litt."));
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        emit failed(tr("Fikk ikke kontakt med tjenesten: %1").arg(reply->errorString()));
        return;
    }

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &err);
    if (err.error != QJsonParseError::NoError) {
        emit failed(tr("Tjenesten svarte med data appen ikke forstår."));
        return;
    }
    emit finished(doc);
}

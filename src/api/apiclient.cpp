#include "apiclient.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>

namespace {
const QUrl enturGraphQLUrl("https://api.entur.io/journey-planner/v3/graphql");
const QByteArray enturClientName = "mrgashi-pendlerdashboard";
}

ApiClient::ApiClient(QObject *parent)
    : QObject(parent)
{}

void ApiClient::get(const QUrl &url) {
    QNetworkRequest req(url);
    handleReply(m_manager.get(req), url);
}

void ApiClient::postGraphQL(const QUrl &url, const QString &query) {
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("ET-Client-Name", enturClientName);

    const QByteArray body = QJsonDocument(QJsonObject{{"query", query}}).toJson(QJsonDocument::Compact);
    handleReply(m_manager.post(req, body), url);
}

void ApiClient::fetchTrips(const QString &fromPlace, const QString &toPlace, int count) {
    const QString query = QStringLiteral(R"({
  trip(from: {place: "%1"}, to: {place: "%2"}, numTripPatterns: %3) {
    tripPatterns {
      duration
      expectedStartTime
      expectedEndTime
      legs {
        mode
        line { publicCode }
        platform { platform }
        fromPlace { name }
        toPlace { name }
        aimedStartTime
        expectedStartTime
      }
    }
  }
})").arg(fromPlace, toPlace).arg(count);

    postGraphQL(enturGraphQLUrl, query);
}

void ApiClient::handleReply(QNetworkReply *reply, const QUrl &url) {
    connect(reply, &QNetworkReply::finished, this, [this, reply, url]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit errorOccurred(url, reply->errorString());
            return;
        }

        QJsonParseError parseError;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            emit errorOccurred(url, parseError.errorString());
            return;
        }

        const QVariant json = doc.toVariant();
        emit finished(url, json);

        const QVariantMap root = json.toMap();
        if (root.contains("errors")) {
            const QVariantList errors = root.value("errors").toList();
            emit errorOccurred(url, errors.value(0).toMap().value("message").toString());
        } else if (root.contains("data")) {
            const QVariantMap trip = root.value("data").toMap().value("trip").toMap();
            if (trip.contains("tripPatterns"))
                emit tripsReceived(trip.value("tripPatterns").toList());
        }
    });
}

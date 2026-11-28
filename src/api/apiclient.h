#ifndef APICLIENT_H
#define APICLIENT_H

#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QObject>
#include <QUrl>

class QNetworkReply;

// Generell HTTP-klient: eier QNetworkAccessManager, sender GET og
// gjør nettverks-, HTTP- og JSON-feil om til en melding brukeren forstår.
class ApiClient : public QObject {
    Q_OBJECT

public:
    explicit ApiClient(QObject *parent = nullptr);

    void get(const QUrl &url);
    bool busy() const { return m_reply != nullptr; }

signals:
    void finished(const QJsonDocument &doc);
    void failed(const QString &message);
    void busyChanged();

private:
    void onFinished();

    QNetworkAccessManager m_nam;       // én manager, gjenbrukes
    QNetworkReply *m_reply = nullptr;  // forespørselen som kjører nå
};

#endif // APICLIENT_H

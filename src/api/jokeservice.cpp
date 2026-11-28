#include "jokeservice.h"

#include <QJsonObject>
#include <QUrlQuery>
#include <QUrl>
#include <QList>
#include <QJsonArray>

JokeService::JokeService(QObject *parent) : QObject(parent) {
    connect(&m_api, &ApiClient::finished, this, &JokeService::onFinished);
    connect(&m_api, &ApiClient::failed, this, [this](const QString &message){
        m_pending = Request::None;
        emit failed(message);
});
}


void JokeService::fetchRandom() {
    if (m_api.busy())
        return;
    m_pending = Request::Random;
    // https://httpbin.org/status/429
    //https://httpbin.org/html
    //"https://icanhazdadjoke.com/"
    m_api.get(QUrl(QStringLiteral("https://httpbin.org/status/429")));
}

void JokeService::search(const QString &term, int page, int limit) {
    if (m_api.busy())
        return;

    QUrlQuery q;
    q.addQueryItem(QStringLiteral("term"), term.trimmed());
    q.addQueryItem(QStringLiteral("page"), QString::number(page));
    q.addQueryItem(QStringLiteral("limit"), QString::number(qBound(1, limit, 30)));

    QUrl url(QStringLiteral("https://icanhazdadjoke.com/search"));
    url.setQuery(q);

    m_pending = Request::Search;
    m_api.get(url);
}

void JokeService::onFinished(const QJsonDocument &doc) {
    const Request request = m_pending;
    m_pending = Request::None;

    if (request == Request::Random) {
        if (const auto joke = parse(doc)){
            emit jokeReady(*joke);
        }
        else {
            emit failed(tr("Svar mangler en vits."));
        }
    } else if (request == Request::Search) {
        if ( const auto page = parseSearch(doc)){
            emit searchReady(*page);
        } else {
            emit failed(tr("Søksvaret manglet resultater. "));
        }
    }
}

std::optional<Joke> JokeService::parse (const QJsonDocument &doc) {
    return jokeFromObject(doc.object());
};

std::optional<SearchPage> JokeService::parseSearch(const QJsonDocument &doc) {
    const QJsonObject o = doc.object();
    const QJsonValue results = o.value(QStringLiteral("results"));

    if (!results.isArray())
        return std::nullopt;

    SearchPage page;
    page.page = o.value(QStringLiteral("current_page")).toInt(1);
    page.totalPages = o.value(QStringLiteral("total_pages")).toInt();
    page.totalJokes = o.value(QStringLiteral("total_jokes")).toInt();
    page.term = o.value(QStringLiteral("search_term")).toString();

    for (const QJsonValue &value : results.toArray()) {
        if (const auto joke = jokeFromObject(value.toObject()))
            page.jokes.append(*joke);
    }
    return page;
}

std::optional<Joke> JokeService::jokeFromObject(const QJsonObject &o) {
    const QString text = o.value(QStringLiteral("joke")).toString().trimmed();
    if (text.isEmpty())
        return std::nullopt;

    Joke joke;
    joke.id = o.value(QStringLiteral("id")).toString();

    const int q = text.indexOf(u'?');
    if (q != -1 && q < text.size() - 1 ) {
        joke.setup = text.left(q + 1).trimmed();
        joke.punchline = text.mid(q + 1).trimmed();
    } else {
        joke.setup = text;
    }
    return joke;
}
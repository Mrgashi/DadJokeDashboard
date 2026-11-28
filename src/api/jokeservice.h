#ifndef JOKESERVICE_H
#define JOKESERVICE_H

#include <QObject>
#include <QString>

#include <optional>

#include "apiclient.h"

struct Joke {
    QString id;
    QString punchline;
    QString setup;
};

struct SearchPage {
    QList<Joke> jokes;
    int page = 1;
    int totalPages = 0;
    int totalJokes = 0;
    QString term;
};

// Kjenner icanhazdadjoke.com: URL-en og hvilke felt i svaret som brukes.
class JokeService : public QObject {
    Q_OBJECT

public:
    explicit JokeService(QObject *parent = nullptr);

    void fetchRandom();
    const ApiClient &api() const { return m_api; }

    // Statisk, så den kan testes med en lagret JSON-fil uten nettverk
    static std::optional<Joke> parse(const QJsonDocument &doc);
    static std::optional<SearchPage> parseSearch(const QJsonDocument &doc);

    // search relatert stoff.
    void search(const QString &term, int page = 1, int limit = 20);


signals:
    void jokeReady(const Joke &joke);
    void failed(const QString &message);
    void searchReady (const SearchPage &page);

private:
    enum class Request {None, Random, Search};
    void onFinished(const QJsonDocument &doc);
    static std::optional<Joke> jokeFromObject(const QJsonObject &o);
    ApiClient m_api;
    Request m_pending = Request::None;
};

#endif // JOKESERVICE_H

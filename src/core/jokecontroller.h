#ifndef JOKECONTROLLER_H
#define JOKECONTROLLER_H

#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include "jokeservice.h"
#include "jokemodel.h"

// Det eneste QML ser: properties å binde til og refresh() å kalle.
class JokeController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool punchlineVisible READ punchlineVisible NOTIFY punchlineVisibleChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString jokeId READ jokeId NOTIFY jokeChanged)
    Q_PROPERTY(QString setup READ setup NOTIFY jokeChanged)
    Q_PROPERTY(QString punchline READ punchline NOTIFY jokeChanged)
    Q_PROPERTY(JokeModel *model READ model CONSTANT)
    Q_PROPERTY(QString searchTerm READ searchTerm NOTIFY searchChanged)
    Q_PROPERTY(int currentPage READ currentPage NOTIFY searchChanged)
    Q_PROPERTY(int totalPages READ totalPages NOTIFY searchChanged)
    Q_PROPERTY(int totalJokes READ totalJokes NOTIFY searchChanged)
    Q_PROPERTY(bool isEmpty READ isEmpty NOTIFY searchChanged)
    Q_PROPERTY(int pageSize READ pageSize NOTIFY pageSizeChanged)
    Q_PROPERTY(int sortMode READ sortMode NOTIFY sortModeChanged)
    Q_PROPERTY(QVariantMap selectedJoke READ selectedJoke NOTIFY selectedJokeChanged)


public:
    explicit JokeController(QObject *parent = nullptr);

    QString jokeId() const { return m_joke.id; }
    QString setup() const { return m_joke.setup; }
    QString punchline() const { return m_joke.punchline; }
    bool punchlineVisible() const { return m_punchlineVisible; }
    bool loading() const { return m_service.api().busy(); }
    QString errorMessage() const { return m_error; }
    JokeModel *model() { return &m_model; }
    QString searchTerm() const { return m_searchTerm; }
    int currentPage() const { return m_currentPage; }
    int totalPages() const { return m_totalPages; }
    int totalJokes() const { return m_totalJokes; }
    bool isEmpty() const { return m_hasSearched && m_totalJokes == 0; }
    int pageSize() const { return m_pageSize; }
    int sortMode() const { return m_model.sortMode(); }
    QVariantMap selectedJoke() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void showPunchline();
    Q_INVOKABLE void search(const QString &term);
    Q_INVOKABLE void fetchRandom();
    Q_INVOKABLE void nextPage();
    Q_INVOKABLE void previousPage();
    Q_INVOKABLE void setPageSize(int size);
    Q_INVOKABLE void setSortMode(int mode);
    Q_INVOKABLE void select(int row);


signals:
    void jokeChanged();
    void loadingChanged();
    void errorMessageChanged();
    void punchlineVisibleChanged();
    void searchChanged();
    void pageSizeChanged();
    void sortModeChanged();
    void selectedJokeChanged();

private:

    enum class LastCall {
        Random,
        Search
    };
    void requestPage(const QString &term, int page);

    void setError(const QString &message);

    Joke m_joke;
    bool m_punchlineVisible = false;
    QString m_searchTerm;
    int m_currentPage = 0;
    int m_totalPages = 0;
    int m_totalJokes = 0;
    int m_pageSize = 20;
    bool m_hasSearched = false;
    Joke m_selected;
    LastCall m_lastCall = LastCall::Random;
    JokeModel m_model;

    JokeService m_service;
    QString m_error;
};

#endif // JOKECONTROLLER_H

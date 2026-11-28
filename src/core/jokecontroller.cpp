#include "jokecontroller.h"

JokeController::JokeController(QObject *parent)
    : QObject(parent) {
    connect(&m_service.api(), &ApiClient::busyChanged, this, &JokeController::loadingChanged);

    connect(&m_service, &JokeService::jokeReady, this, [this](const Joke &joke) {
        m_joke = joke;
        emit jokeChanged();
        if (m_punchlineVisible) {
            m_punchlineVisible = false;
            emit punchlineVisibleChanged();
        }
    });
    connect(&m_service, &JokeService::failed, this, &JokeController::setError);

    connect(&m_service, &JokeService::searchReady, this, [this](const SearchPage &page) {
        m_model.setJokes(page.jokes);
        m_searchTerm = page.term;
        m_currentPage = page.page;
        m_totalPages = page.totalPages;
        m_totalJokes = page.totalJokes;
        m_hasSearched = true;
        emit searchChanged();
        select(-1);
    });
}

void JokeController::search(const QString &term) {
    requestPage(term, 1);
}

void JokeController::refresh() {
    if (m_lastCall == LastCall::Search)
        requestPage(m_searchTerm, m_currentPage);
    else
        fetchRandom();
}

void JokeController::setError(const QString &message) {
    if (m_error == message)
        return;
    m_error = message;
    emit errorMessageChanged();
}

void JokeController::showPunchline() {
    if (m_punchlineVisible || m_joke.punchline.isEmpty())
        return;
    m_punchlineVisible = true;
    emit punchlineVisibleChanged();
}
void JokeController::fetchRandom() {
    setError({});
    m_lastCall = LastCall::Random;
    m_service.fetchRandom();
}

void JokeController::nextPage() {
    if (m_currentPage < m_totalPages)
        requestPage(m_searchTerm, m_currentPage + 1);
}

void JokeController::previousPage() {
    if (m_currentPage > 1)
        requestPage(m_searchTerm, m_currentPage - 1);
}
void JokeController::setPageSize(int size) {
    size = qBound(1, size, 30);
    if (size == m_pageSize)
        return;
    m_pageSize = size;
    emit pageSizeChanged();
    if (m_hasSearched)
        requestPage(m_searchTerm, 1);
}

void JokeController::setSortMode(int mode) {
    if (mode < JokeModel::Default || mode > JokeModel::Shortest || mode == sortMode())
        return;
    m_model.setSortMode(static_cast<JokeModel::SORTMODE>(mode));
    emit sortModeChanged();
}

void JokeController::select(int row) {
    const Joke joke = m_model.jokeAt(row);
    if (joke.id == m_selected.id)
        return;
    m_selected = joke;
    emit selectedJokeChanged();
}

QVariantMap JokeController::selectedJoke() const {
    if (m_selected.id.isEmpty())
        return {};
    return {
             {QStringLiteral("id"), m_selected.id},
             {QStringLiteral("setup"), m_selected.setup},
             {QStringLiteral("punchline"), m_selected.punchline},
             {QStringLiteral("wordCount"), JokeModel::wordCount(m_selected)},
             {QStringLiteral("url"), QStringLiteral("https://icanhazdadjoke.com/j/") + m_selected.id},
             };
}

void JokeController::requestPage(const QString &term, int page) {
    setError({});
    m_lastCall = LastCall::Search;
    m_service.search(term, page, m_pageSize);
}

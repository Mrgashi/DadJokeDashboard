#include "jokemodel.h"

#include <algorithm>

JokeModel::JokeModel(QObject *parent) : QAbstractListModel(parent) {}

// Sjekk om det finnes noe index over - paretn er nivået over. og gir meg antall "rader under parent"
int JokeModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return m_jokes.size();
}

QVariant JokeModel::data (const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_jokes.size())
        return {};

    const Joke &joke = m_jokes.at(index.row());
    switch (role) {
    case IdRole:
        return joke.id;
    case SetupRole:
        return joke.setup;
    case PunchLineRole:
        return joke.punchline;
    case WordCountRole:
        return wordCount(joke);
    default:
        return {};
    }
}

QHash<int, QByteArray> JokeModel::roleNames() const {
    return {
        {IdRole, "jokeId"},
        {SetupRole, "setup"},
        {PunchLineRole, "punchline"},
        {WordCountRole, "wordCount"}
    };
}

void JokeModel::setJokes(const QList<Joke> &jokes) {
    const int oldCount = m_jokes.size();
    m_original = jokes;
    rebuild();
    if (m_jokes.size() != oldCount)
        emit countChanged();
}

void JokeModel::setSortMode(SORTMODE mode) {
    if (m_SORTMODE == mode) {
        return;
    }
    m_SORTMODE = mode;
    rebuild();
}

 int JokeModel::wordCount(const Joke &joke) {
    const QString text = (joke.setup + u' ' + joke.punchline).simplified();
    return text.isEmpty() ? 0 : text.count(u' ') + 1;
}

 void JokeModel::rebuild() {
     beginResetModel();
     m_jokes = m_original;

     if (m_SORTMODE == Alphabetical) {
         std::stable_sort(m_jokes.begin(), m_jokes.end(), [](const Joke &a, const Joke &b) {
             return a.setup.compare(b.setup, Qt::CaseInsensitive) < 0;
         });
     } else if (m_SORTMODE == Shortest) {
         std::stable_sort(m_jokes.begin(), m_jokes.end(), [](const Joke &a, const Joke &b) {
             return wordCount(a) < wordCount(b);
         });
     }

     endResetModel();
 }

 Joke JokeModel::jokeAt(int row) const {
     if (row < 0 || row >= m_jokes.size())
         return {};
     return m_jokes.at(row);
 }

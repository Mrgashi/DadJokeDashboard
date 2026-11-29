#ifndef JOKEMODEL_H
#define JOKEMODEL_H

#include "jokeservice.h"

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QList>
#include <QtQml/qqmlregistration.h>

class JokeModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("JokesModel lages av JokeController");
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum ROLE{
        IdRole = Qt::UserRole + 1,
        SetupRole,
        PunchLineRole,
        WordCountRole
    };

    enum SORTMODE{
        Default,
        Alphabetical,
        Shortest
    };

    Q_ENUM(SORTMODE)

    explicit JokeModel(QObject *parent = nullptr);

    // tre funksjoner som kreves av QAbstractListModel
    // count, data og role.

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash <int, QByteArray> roleNames() const override;

    void setJokes(const QList<Joke> &jokes); // Set jokes inn i en Qlist
    void setSortMode(SORTMODE mode); // velg sorteringmetode
    SORTMODE sortMode() const {return m_SORTMODE;}

    Joke jokeAt(int row) const;
    static int wordCount(const Joke &joke);

signals:
    void countChanged();
private:
    void rebuild();

    QList<Joke> m_original;
    QList<Joke> m_jokes;
    SORTMODE m_SORTMODE = Default;
};

#endif // JOKEMODEL_H

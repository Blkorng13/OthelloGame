#ifndef LEADERBOARDMANAGER_H
#define LEADERBOARDMANAGER_H


#include <QString>
#include <QVector>
#include <QMap>

//hold statistics
struct PlayerStats {
    QString name;
    int gamesPlayed=0;
    int gamesWon=0;

    double winPercentage() const {
        if (gamesPlayed==0) {return 0.0;}
        return 100.0* static_cast<double>(gamesWon) / gamesPlayed;


    }
};

class LeaderboardManager {


public:
    explicit LeaderboardManager(const QString &filePath);

    //get stats from csv file
    void loadFromFile();
    //save new stats
    void saveToFile() const;
    //winner results
    void recordGameResult(const QString &player1Name, const QString &player2Name, int winner);
    //get top10 players sorted by win &
    QVector<PlayerStats> topPlayers(int maxCount = 10) const;


private:
    QString filePath_;
    //map player to stats
    QMap<QString, PlayerStats> stats_;

    PlayerStats &ensurePlayer(const QString &name);

};





#endif // LEADERBOARDMANAGER_H

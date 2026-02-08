#include "leaderboardmanager.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <algorithm>
#include <QStringList>

LeaderboardManager::LeaderboardManager(const QString &filePath): filePath_(filePath) {}

PlayerStats &LeaderboardManager::ensurePlayer(const QString &name) {
    if (!stats_.contains(name)) {
        PlayerStats ps;
        ps.name = name;
        ps.gamesPlayed = 0;
        ps.gamesWon = 0;
        stats_.insert(name, ps);}
    return stats_[name];


}

void LeaderboardManager::loadFromFile() {
    stats_.clear();

    QFile file(filePath_);
    if (!file.exists()) {
        qDebug() << "Leaderboard file does not exist yet:" << filePath_;
        return;}
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open leaderboard file for reading:" << filePath_;
        return;}

    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty()) {continue;}

        const QStringList parts = line.split(',');
        if (parts.size() < 3) {continue;}

        PlayerStats ps;
        ps.name        = parts[0];
        ps.gamesPlayed = parts[1].toInt();
        ps.gamesWon    = parts[2].toInt();
        stats_.insert(ps.name, ps);



    }
}

void LeaderboardManager::saveToFile() const {
    QFile file(filePath_);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to open leaderboard file for writing:" << filePath_;
        return; }

    QTextStream out(&file);
    for (const PlayerStats &ps : stats_) {out << ps.name << "," << ps.gamesPlayed << "," << ps.gamesWon << "\n";}


}

//winner: 1 = player1, 2 = player2, 0 = draw
void LeaderboardManager::recordGameResult(const QString &player1Name, const QString &player2Name, int winner) {
    if (player1Name.isEmpty() || player2Name.isEmpty()) {qDebug() << "recordGameResult: missing player names!";
        return;}

    PlayerStats &p1 = ensurePlayer(player1Name);
    PlayerStats &p2 = ensurePlayer(player2Name);

    p1.gamesPlayed++;
    p2.gamesPlayed++;

    if (winner == 1) {p1.gamesWon++;}
        else if (winner == 2) {p2.gamesWon++;}
}

QVector<PlayerStats> LeaderboardManager::topPlayers(int maxCount) const {
    QVector<PlayerStats> all = stats_.values().toVector();

    std::sort(all.begin(), all.end(),
              [](const PlayerStats &a, const PlayerStats &b) {
                  //sort by win % descending if tie sort by name
                  const double wa = a.winPercentage();
                  const double wb = b.winPercentage();
                  if (wa != wb) {return wa > wb;}
                  return a.name.toLower() < b.name.toLower(); });



    if (all.size()> maxCount) {all.resize(maxCount);}
    return all;



}

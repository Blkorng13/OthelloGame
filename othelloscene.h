#ifndef OTHELLOSCENE_H
#define OTHELLOSCENE_H

#include <QGraphicsScene>
#include <QObject>
#include "othellotile.h"
#include <vector>

//othelloscene:
//Hold all tile items
//Mouse clicks -> to coordinates
//tile clicked signal

class othelloscene : public QGraphicsScene
{
    Q_OBJECT

public:
    explicit othelloscene(QObject *parent = nullptr);

    //construct
    void initializeBoard(int rows=8, int cols = 8, int tileSize =60);

    //get the tile pointer
    OthelloTile* tileAt(int row, int col) const;

signals:
    //sent when user clicks a tile
    void tileClicked(int row, int col);
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    int rows_;
    int cols_;
    int tile_size_;
//vector to hold tile pointers
    std::vector<std::vector<OthelloTile*>> tiles_;

};

#endif // OTHELLOSCENE_H

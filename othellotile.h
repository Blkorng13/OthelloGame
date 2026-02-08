#ifndef OTHELLOTILE_H
#define OTHELLOTILE_H

#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QBrush>
#include <QPen>

#include "diskcolor.h"

//tile is one square on 8x8 board
//it draws the background of a tile and adds a disk if one is
//placed on it
class OthelloTile : public QGraphicsRectItem
{
public:
    //tile identified by row, col coordinates
    //clicks are mapped to game logic
    OthelloTile(int row, int col, const QRectF &rect, QGraphicsItem *parent = nullptr );
    //getters
    int row() const{return row_ ;}
    int col() const {return col_ ;}

    //setter for disk color
    void setDiskColor(DiskColor color);

    //getter disk color
    DiskColor diskColor() const {return disk_color_ ;}

protected:

    //custom look option
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

private:
    int row_;
    int col_;
    DiskColor disk_color_;

    //pointer to child disk
    QGraphicsEllipseItem *disk_item_;
};

#endif // OTHELLOTILE_H

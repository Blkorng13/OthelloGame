#include "othellotile.h"

#include <QPainter>
#include <QGraphicsScene>

//constructor -> board position and initialize tile
OthelloTile::OthelloTile(int row, int col, const QRectF &rect, QGraphicsItem *parent) :
    QGraphicsRectItem(rect, parent),
    row_(row),
    col_(col),
    disk_color_(DiskColor::None),
    disk_item_(nullptr)

{
    //tile set up
    setBrush(QBrush(QColor(0, 120, 0))); //board color
    setPen(QPen(Qt::black, 1)); //tile border


}

//set the disk color for tile and update visually
void OthelloTile::setDiskColor(DiskColor color) {
    disk_color_ = color;

    //remove disk
    if (disk_item_) {
        scene()->removeItem(disk_item_);
        delete disk_item_;
        disk_item_=nullptr;
    }

    if (disk_color_ == DiskColor::None) {
        //empty tile, no change
        return;
    }

    //create a new disk on a tile
    QRectF r = rect();

    //disk smaller than tile so it can be seen
    const qreal margin = r.width() * 0.1;
    QRectF diskRect(r.left() + margin,
                    r.top() + margin,
                    r.width() - 2 * margin,
                    r.height() -2 * margin);
    //call new disk
    disk_item_ = new QGraphicsEllipseItem(diskRect, this);

    if (disk_color_ ==DiskColor::Black) { disk_item_->setBrush(QBrush(Qt::black));    }
    else if (disk_color_ == DiskColor::White){disk_item_->setBrush(QBrush(Qt::white));}

    disk_item_->setPen(QPen(Qt::black, 1));

}

//paint override
void OthelloTile::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{QGraphicsRectItem::paint(painter, option, widget);}

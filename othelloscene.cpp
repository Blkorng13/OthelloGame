#include "othelloscene.h"

#include <QGraphicsSceneMouseEvent>
#include <QDebug>

othelloscene::othelloscene(QObject *parent):
    QGraphicsScene(parent),
    rows_(0),
    cols_(0),
    tile_size_(0)

    {}

//construct grid

void othelloscene::initializeBoard(int rows, int cols, int tileSize) {
    rows_=rows;
    cols_=cols;
    tile_size_=tileSize;

    //clear the board
    clear();
    tiles_.clear();
    tiles_.resize(rows_);
    for (int r = 0; r < rows_; ++r) {tiles_[r].resize(cols_); }

    //build board
    for (int r=0; r<rows_; ++r) {
        for (int c=0; c<cols_; ++c) {
            //tile size
            QRectF rect(c*tile_size_, r*tile_size_, tile_size_, tile_size_);

            auto *tile = new OthelloTile(r,c,rect);
            addItem(tile);

            //store the pointer
            tiles_[r][c] = tile;
        }
    }

    //set tile logical size
    setSceneRect(0,0,cols_ * tile_size_, rows_ * tile_size_);
    qDebug() << "rows:" << rows_ << "cols:" << cols_ << "tile size:" << tile_size_;


}

OthelloTile* othelloscene::tileAt(int row, int col) const
{
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
        return nullptr; }

    return tiles_[row][col];
}




void othelloscene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    //itemAt finds the clicked tile
    QPointF pos = event->scenePos();
    QGraphicsItem *item=itemAt(pos, QTransform());

    auto *tile=dynamic_cast<OthelloTile *>(item);
    if (tile) {
        int r = tile->row();
        int c = tile->col();
        qDebug() << "Tile clicked:" << r << c;
        emit tileClicked(r,c);
    }

    //call base implementation
    QGraphicsScene::mousePressEvent(event);

}




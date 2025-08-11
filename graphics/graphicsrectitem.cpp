#include "graphicsrectitem.h"
#include "graphics.h"

#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsSceneHoverEvent>
#include <QPainter>
#include <QStyleOptionGraphicsItem>

namespace Graphics {

struct GraphicsRectItem::GraphicsRectItemPrivate
{
    QRectF rect;
    QRectF tempRect;
    bool linehovered = false;
    QLineF hoveredLine;
};

GraphicsRectItem::GraphicsRectItem(QGraphicsItem *parent)
    : BasicGraphicsItem(parent)
    , d_ptr(new GraphicsRectItemPrivate)
{


}

GraphicsRectItem::GraphicsRectItem(const QRectF &rectF, QGraphicsItem *parent)
    : BasicGraphicsItem(parent)
    , d_ptr(new GraphicsRectItemPrivate)
{
    setRect(rectF);
}

GraphicsRectItem::~GraphicsRectItem() {}

inline bool checkRect(const QRectF &rect, const double margin)
{
    return rect.isValid() && rect.x() > 0 && rect.y() > 0 && rect.width() > margin
           && rect.height() > margin;
}

void GraphicsRectItem::setRect(const QRectF &rect)
{
    if (!checkRect(rect, margin())) {
        return;
    }
    prepareGeometryChange();
    d_ptr->rect = rect;
    QPolygonF cache;
    cache << rect.topLeft() << rect.topRight() << rect.bottomRight() << rect.bottomLeft();
    setCache(cache);
    emit rectChanged(d_ptr->rect);
    update();
}

QRectF GraphicsRectItem::rect() const
{
    return d_ptr->rect;
}

bool GraphicsRectItem::isValid() const
{
    return checkRect(d_ptr->rect, margin());
}

int GraphicsRectItem::type() const
{
    return RECT;
}

void GraphicsRectItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        return BasicGraphicsItem::mousePressEvent(event);
    }

    setClickedPos(event->scenePos());
    if (isValid()) {
        return;
    }

    QPointF point = event->pos();
    QPolygonF pts_tmp = cache();
    pts_tmp.append(point);
    pointsChanged(pts_tmp);
}

QPolygonF polygonFromRect(const QRectF &rect)
{
    QPolygonF ply;
    ply.append(rect.topLeft());
    ply.append(rect.topRight());
    ply.append(rect.bottomRight());
    ply.append(rect.bottomLeft());
    return ply;
}

void GraphicsRectItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if ((event->buttons() & Qt::LeftButton) == 0 || !isValid()) {
        return;
    }

    if (!isSelected()) {
        setSelected(true);
    }

    QPointF point = event->scenePos();
    qDebug() << "REGION = " << (mouseRegion() == All);
    if (mouseRegion() == All) {
        // 修复：使用原始点击位置计算位移
        QPointF dp = point - clickedPos();
        QRectF newRect = rect().translated(dp);
        setRect(newRect);
        // 移动完成后更新点击位置，为下次移动做准备
        setClickedPos(point);
    } else {
        // --- Resize Logic ---
        QRectF newRect;
        if (d_ptr->linehovered) {
            newRect = rect();
            QLineF line = d_ptr->hoveredLine;

            // 判断是垂直边还是水平边
            if (qAbs(line.p1().x() - line.p2().x()) < 0.1) { // 垂直边
                if (qAbs(line.p1().x() - newRect.left()) < 0.1) {
                    newRect.setLeft(point.x());   // 左边
                    // 更新 hoveredLine 到新位置
                    d_ptr->hoveredLine = QLineF(point.x(), line.p1().y(), point.x(), line.p2().y());
                } else {
                    newRect.setRight(point.x());  // 右边
                    // 更新 hoveredLine 到新位置
                    d_ptr->hoveredLine = QLineF(point.x(), line.p1().y(), point.x(), line.p2().y());
                }
            } else { // 水平边
                if (qAbs(line.p1().y() - newRect.top()) < 0.1) {
                    newRect.setTop(point.y());    // 上边
                    // 更新 hoveredLine 到新位置
                    d_ptr->hoveredLine = QLineF(line.p1().x(), point.y(), line.p2().x(), point.y());
                } else {
                    newRect.setBottom(point.y()); // 下边
                    // 更新 hoveredLine 到新位置
                    d_ptr->hoveredLine = QLineF(line.p1().x(), point.y(), line.p2().x(), point.y());
                }
            }
        }

        else if (mouseRegion() == DotRegion) {
            switch (hoveredDotIndex()) {
            case 0: newRect = QRectF(point, rect().bottomRight());
                break;
            case 1: newRect = QRectF(rect().bottomLeft(), point);
                break;
            case 2: newRect = QRectF(rect().topLeft(), point);
                break;
            case 3: newRect = QRectF(QPointF(point.x(), rect().topRight().y()), QPointF(rect().topRight().x(), point.y()));
                break;
            }
        }

        else {
            return; // Not a known region, do nothing
        }
        setRect(newRect.normalized());
    }
}

void GraphicsRectItem::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    QPointF point = event->scenePos();
    QPolygonF pts_tmp = cache();
    if (pts_tmp.size() == 1) {
        pts_tmp.append(point);
        showHoverRect(pts_tmp);
    }

    if (!isValid()) {
        return;
    }

    // 首先重置状态
    d_ptr->linehovered = false;
    setMouseRegion(None);

    // 1. 先检查角点（优先级最高）
    for (int i = 0; i < cache().count(); ++i) {
        QPointF p = cache().at(i);
        QPointF m(margin() / 2, margin() / 2);
        QRectF area(p - m, p + m);
        if (area.contains(point)) {
            setMouseRegion(DotRegion);
            setCursor(Qt::PointingHandCursor);
            return;
        }
    }

    // 2. 检查边缘（优先级次之）
    QPolygonF ply = polygonFromRect(rect());
    for (int i = 0; i < ply.count(); ++i) {
        QLineF pl(ply.at(i), ply.at((i + 1) % 4));
        // 增大边缘检测区域，使其更容易触发
        QPolygonF tmp = Graphics::boundingFromLine(pl, margin() / 2);  // 从 margin/4 改为 margin/2
        if (tmp.containsPoint(point, Qt::OddEvenFill)) {
            d_ptr->linehovered = true;
            d_ptr->hoveredLine = pl;
            setMouseRegion(Edge);
            setCursor(Graphics::curorFromAngle(pl.angle()));
            return;
        }
    }

    // 3. 最后检查是否在矩形内部（但要排除边缘区域）
    // 创建一个缩小的矩形，排除边缘
    QRectF innerRect = rect().adjusted(margin()/2, margin()/2, -margin()/2, -margin()/2);
    if (innerRect.contains(point)) {
        setMouseRegion(All);
        setCursor(Qt::SizeAllCursor);
    } else {
        unsetCursor();
    }
}

void GraphicsRectItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    d_ptr->linehovered = false;
    BasicGraphicsItem::mouseReleaseEvent(event);
}

void GraphicsRectItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);
    double linew = 2 * pen().widthF() / painter->transform().m11();
    painter->setPen(QPen(LineColor, linew));
    setMargin(painter->transform().m11());

    if (isValid()) {
        painter->drawRect(d_ptr->rect);
    } else {
        painter->drawRect(d_ptr->tempRect);
    }
    if (option->state & QStyle::State_Selected) {
        drawAnchor(painter);
    }
}

void GraphicsRectItem::pointsChanged(const QPolygonF &ply)
{
    QRectF rect = scene()->sceneRect();
    if (!rect.contains(ply.last())) {
        return;
    }
    switch (ply.size()) {
    case 1: setCache(ply); break;
    case 2: {
        QRectF rect_(ply[0], ply[1]);
        if (checkRect(rect_, margin())) {
            setRect(rect_);
        } else {
            return;
        }
    } break;
    case 4: {
        // This case is now only for movement.
        // By calling setRect, we ensure the cache is also updated correctly.
        setRect(ply.boundingRect());
        break;
    }
    default: return;
    }
}

void GraphicsRectItem::showHoverRect(const QPolygonF &ply)
{
    if (ply.size() != 2) {
        return;
    }
    d_ptr->tempRect = QRectF(ply[0], ply[1]);
    update();
}

} // namespace Graphics

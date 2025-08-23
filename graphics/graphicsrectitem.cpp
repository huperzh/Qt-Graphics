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
    DragEdge draggedEdge;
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
    // if (isValid()) {
    //     qDebug("isValid");
    //     return;
    // }
    if (d_ptr->linehovered) {
        // 记住是左/右/上/下哪条边
        QRectF r = rect();
        QLineF line = d_ptr->hoveredLine;

        QPointF lineCenter = line.center();
        QPointF rectCenter = r.center();
        qDebug() << qAbs(line.p1().x() - line.p2().x());
        if (qAbs(line.p1().x() - line.p2().x()) < 0.1) { // 垂直边
            d_ptr->draggedEdge = (lineCenter.x() < rectCenter.x()) ? LeftEdge : RightEdge;
        } else { // 水平边
            d_ptr->draggedEdge = (lineCenter.y() < rectCenter.y()) ? TopEdge : BottomEdge;
        }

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
        qDebug() << "linehovered = " << (d_ptr->linehovered);
        qDebug() << "d_ptr->draggedEdge = " << (d_ptr->draggedEdge);
        if (d_ptr->linehovered) {
            QRectF oldRect = rect();
            newRect = rect();

            switch (d_ptr->draggedEdge) {
            case LeftEdge:
                newRect.setLeft(point.x());
                break;
            case RightEdge:
                newRect.setRight(point.x());
                break;
            case TopEdge:
                newRect.setTop(point.y());
                break;
            case BottomEdge:
                newRect.setBottom(point.y());
                break;
            }

            // 记录normalized前的状态
            bool wasFlippedH = newRect.left() > newRect.right();
            bool wasFlippedV = newRect.top() > newRect.bottom();

            newRect = newRect.normalized();

            // 如果发生了翻转，更新draggedEdge
            if (wasFlippedH) {
                if (d_ptr->draggedEdge == LeftEdge)
                    d_ptr->draggedEdge = RightEdge;
                else if (d_ptr->draggedEdge == RightEdge)
                    d_ptr->draggedEdge = LeftEdge;
            }
            if (wasFlippedV) {
                if (d_ptr->draggedEdge == TopEdge)
                    d_ptr->draggedEdge = BottomEdge;
                else if (d_ptr->draggedEdge == BottomEdge)
                    d_ptr->draggedEdge = TopEdge;
            }

            setRect(newRect);
        }


        else if (mouseRegion() == DotRegion) {
            switch (hoveredDotIndex()) {
            case 0: // 左上角: 拖动点成为新的左上角，右下角保持不变
                newRect = QRectF(point, rect().bottomRight());
                break;
            case 1: // 右上角: 影响right边界和top边界
                newRect = QRectF(QPointF(rect().left(), point.y()), QPointF(point.x(), rect().bottom()));
                break;
            case 2: // 右下角: 拖动点成为新的右下角，左上角保持不变
                newRect = QRectF(rect().topLeft(), point);
                break;
            case 3: // 左下角: 影响left边界和bottom边界
                newRect = QRectF(QPointF(point.x(), rect().top()), QPointF(rect().right(), point.y()));
                break;
            }
            
            // 确保矩形标准化
            newRect = newRect.normalized();
            
            // 场景边界检查
            if (scene()) {
                QRectF sceneRect = scene()->sceneRect();
                if (!sceneRect.contains(newRect)) {
                    // 限制在场景边界内
                    newRect = newRect.intersected(sceneRect);
                }
            }
            
            // 使用现有的checkRect函数验证几何有效性
            if (checkRect(newRect, margin())) {
                setRect(newRect);
            }
            return;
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
            setHoveredDotIndex(i);
            
            // 设置正确的双向调整光标
            if (i == 0 || i == 2) {
                // 左上角(0)和右下角(2): 西北-东南方向
                setCursor(Qt::SizeFDiagCursor);
            } else {
                // 右上角(1)和左下角(3): 东北-西南方向
                setCursor(Qt::SizeBDiagCursor);
            }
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

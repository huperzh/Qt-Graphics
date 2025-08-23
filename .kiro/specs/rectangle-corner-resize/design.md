# 设计文档

## 概述

本设计文档描述了如何在现有的GraphicsRectItem类中完善角点拖动功能。通过分析现有代码，发现系统已经具备了角点检测和部分拖动逻辑，但在光标显示、角点识别和拖动计算方面需要改进和完善。

## 架构

### 现有架构分析

当前的GraphicsRectItem继承自BasicGraphicsItem，具有以下关键组件：

1. **鼠标区域检测系统**: 通过MouseRegion枚举区分DotRegion（角点）、Edge（边缘）、All（内部）和None
2. **缓存系统**: 使用QPolygonF cache()存储矩形的四个角点坐标
3. **事件处理**: mousePressEvent、mouseMoveEvent、hoverMoveEvent处理用户交互
4. **私有数据结构**: GraphicsRectItemPrivate存储矩形状态和拖动信息

### 需要改进的架构组件

1. **角点光标系统**: 需要为不同角点提供正确的双向调整光标
2. **角点拖动状态管理**: 需要跟踪当前拖动的角点索引
3. **角点拖动计算**: 需要完善角点拖动时的矩形重计算逻辑

## 组件和接口

### 1. 私有数据结构扩展

```cpp
struct GraphicsRectItem::GraphicsRectItemPrivate
{
    QRectF rect;
    QRectF tempRect;
    bool linehovered = false;
    QLineF hoveredLine;
    DragEdge draggedEdge;
    
    // 新增：角点拖动相关状态
    bool cornerhovered = false;      // 是否悬停在角点上
    int draggedCornerIndex = -1;     // 当前拖动的角点索引 (0-3)
    int hoveredCornerIndex = -1;     // 当前悬停的角点索引 (0-3)
};
```

### 2. 角点索引映射

角点索引与矩形角点的对应关系：
- 索引 0: 左上角 (topLeft)
- 索引 1: 右上角 (topRight) 
- 索引 2: 右下角 (bottomRight)
- 索引 3: 左下角 (bottomLeft)

### 3. 光标映射系统

为不同角点提供对应的调整光标：
- 左上角/右下角: Qt::SizeFDiagCursor (↖↘方向)
- 右上角/左下角: Qt::SizeBDiagCursor (↗↙方向)

### 4. 核心接口修改

#### hoverMoveEvent改进
```cpp
void GraphicsRectItem::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    // 1. 重置状态
    // 2. 优先检查角点（提高检测精度）
    // 3. 设置正确的角点光标
    // 4. 检查边缘
    // 5. 检查内部区域
}
```

#### mousePressEvent改进
```cpp
void GraphicsRectItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    // 1. 处理角点点击
    // 2. 记录拖动的角点索引
    // 3. 处理边缘点击（现有逻辑）
    // 4. 处理其他情况
}
```

#### mouseMoveEvent改进
```cpp
void GraphicsRectItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    // 1. 处理角点拖动逻辑
    // 2. 处理边缘拖动逻辑（现有）
    // 3. 处理整体移动逻辑（现有）
}
```

## 数据模型

### 角点拖动计算模型

每个角点的拖动都会影响矩形的两个边界：

1. **左上角 (索引0)**: 
   - 影响: left边界 和 top边界
   - 计算: `QRectF(point, rect().bottomRight())`

2. **右上角 (索引1)**:
   - 影响: right边界 和 top边界  
   - 计算: `QRectF(QPointF(rect().left(), point.y()), QPointF(point.x(), rect().bottom()))`

3. **右下角 (索引2)**:
   - 影响: right边界 和 bottom边界
   - 计算: `QRectF(rect().topLeft(), point)`

4. **左下角 (索引3)**:
   - 影响: left边界 和 bottom边界
   - 计算: `QRectF(QPointF(point.x(), rect().top()), QPointF(rect().right(), point.y()))`

### 状态转换模型

```
悬停状态转换:
None -> CornerHover -> CornerDrag -> None
     -> EdgeHover -> EdgeDrag -> None  
     -> AllHover -> AllDrag -> None

优先级: CornerHover > EdgeHover > AllHover
```

## 错误处理

### 1. 几何有效性检查
- 确保拖动后的矩形宽度和高度大于最小边距
- 使用现有的checkRect函数验证矩形有效性
- 在setRect调用前进行normalized()处理

### 2. 边界检查
- 确保拖动不会超出场景边界
- 使用scene()->sceneRect()进行边界限制

### 3. 状态一致性
- 在mouseReleaseEvent中重置所有拖动状态
- 确保cornerhovered和draggedCornerIndex状态同步

## 测试策略

### 1. 单元测试
- 测试角点检测精度
- 测试角点拖动计算的正确性
- 测试光标设置的准确性
- 测试状态转换的正确性

### 2. 集成测试  
- 测试角点拖动与边缘拖动的交互
- 测试角点拖动与整体移动的交互
- 测试多个矩形项目的独立性

### 3. 性能测试
- 测试频繁角点拖动的性能表现
- 测试大量矩形项目时的响应性能
- 测试内存使用情况

### 4. 用户体验测试
- 测试光标变化的及时性和准确性
- 测试拖动操作的流畅性
- 测试视觉反馈的实时性

## 实现优先级

### 高优先级
1. 完善hoverMoveEvent中的角点检测和光标设置
2. 实现mousePressEvent中的角点状态记录
3. 完善mouseMoveEvent中的角点拖动计算

### 中优先级  
1. 优化角点检测区域的精度
2. 添加边界和有效性检查
3. 完善状态重置逻辑

### 低优先级
1. 性能优化
2. 错误处理增强
3. 调试信息完善

## 兼容性考虑

### 向后兼容性
- 保持现有的边缘拖动功能不变
- 保持现有的信号发射机制
- 保持现有的公共接口不变

### 扩展性
- 设计支持未来可能的角点样式定制
- 预留角点拖动约束功能的扩展空间
- 考虑其他图形项目的类似需求
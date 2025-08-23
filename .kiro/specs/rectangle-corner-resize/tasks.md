# 实施计划

- [x] 1. 基础角点检测和拖动框架
  - 角点检测逻辑已在hoverMoveEvent中实现
  - DotRegion处理逻辑已在mouseMoveEvent中实现
  - 基础的角点拖动计算已存在
  - _需求: 1.1, 1.2, 1.3, 1.4, 1.5_

- [x] 2. 添加setHoveredDotIndex方法到BasicGraphicsItem


  - 在BasicGraphicsItem中添加protected方法setHoveredDotIndex
  - 允许子类设置当前悬停的角点索引
  - 确保方法正确更新内部状态
  - _需求: 1.1, 3.2_



- [ ] 3. 实现角点光标映射系统
  - 在GraphicsRectItem::hoverMoveEvent中为不同角点设置正确的双向调整光标
  - 左上角(索引0)/右下角(索引2): Qt::SizeFDiagCursor
  - 右上角(索引1)/左下角(索引3): Qt::SizeBDiagCursor
  - 替换当前的通用Qt::PointingHandCursor
  - 在角点检测时调用setHoveredDotIndex设置正确的索引


  - _需求: 1.1, 3.1_

- [ ] 4. 修复角点拖动计算逻辑
  - 修正mouseMoveEvent中DotRegion的角点拖动计算
  - 索引0(左上角): QRectF(point, rect().bottomRight())
  - 索引1(右上角): QRectF(QPointF(rect().left(), point.y()), QPointF(point.x(), rect().bottom()))
  - 索引2(右下角): QRectF(rect().topLeft(), point)


  - 索引3(左下角): QRectF(QPointF(point.x(), rect().top()), QPointF(rect().right(), point.y()))
  - 当前索引1和3的计算不正确，需要修复
  - _需求: 1.2, 1.3, 1.4, 1.5, 2.2_

- [-] 5. 增强矩形有效性检查

  - 在角点拖动时确保使用normalized()处理矩形
  - 验证拖动后矩形满足最小尺寸要求
  - 添加场景边界检查防止拖动超出范围
  - 使用现有checkRect函数验证几何有效性
  - _需求: 2.3, 4.3_

- [x] 6. 集成测试和验证


  - 测试所有四个角点的拖动功能
  - 验证角点拖动与边缘拖动的兼容性
  - 测试角点拖动与整体移动的协同工作
  - 验证光标变化的准确性和及时性
  - _需求: 2.1, 2.4, 3.2, 3.3, 4.1, 4.2_
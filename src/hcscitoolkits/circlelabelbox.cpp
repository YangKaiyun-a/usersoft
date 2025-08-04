#include "circlelabelbox.h"

CircleLabelBox::CircleLabelBox(int row,int col,int CircleSize ,QWidget *parent) : QWidget(parent)
  ,m_row(row),m_col(col),m_circleSize(CircleSize)
{
    m_grid = new QGridLayout();

    createLabel(row,col);
    setLayout(m_grid);
}

void CircleLabelBox::updateCircleState(int row, int col, Status::CircleState state)
{
    if(row < 0 || col < 0 || col > m_col-1 || row > m_row -1) return;

    static_cast<CircleLabel*>(m_grid->itemAtPosition(row,col)->widget())->setState(state);
}

void CircleLabelBox::clearLabels()
{
    QLayoutItem* item;
    while ((item = m_grid->takeAt(0)) != nullptr) {
        if (QWidget* widget = item->widget()) {
            delete widget;
        }
        delete item;
    }
    m_row = 0;
    m_col = 0;
}

void CircleLabelBox::createLabel(int row, int col)
{
    clearLabels();
    m_row = row;
    m_col = col;
    // 重新创建Label
     for (int c = 0; c < m_col; c++) {
         for (int r = 0; r < m_row; r++) {
             CircleLabel* label = new CircleLabel(m_circleSize);
             label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
             m_grid->addWidget(label, r, c, 1, 1, Qt::AlignCenter);
         }
     }

     // 重新设置布局属性
     m_grid->setSpacing(0);
     m_grid->setHorizontalSpacing(0);
     m_grid->setContentsMargins(0, 0, 0, 0);
}

void CircleLabelBox::createNumber(int row, int col)
{
    clearLabels();
    for(int r = 0; r < row; ++r)
    {
        for(int c = 0; c < col; ++c)
        {
            QLabel* lab = new QLabel(QString::number(c + 1));
            m_grid->addWidget(lab, r, c, 1, 1, Qt::AlignCenter);
        }
    }
    // 重新设置布局属性
    m_grid->setSpacing(0);
    m_grid->setHorizontalSpacing(0);
    m_grid->setContentsMargins(0, 0, 0, 0);
}

void CircleLabelBox::createLetter(int row, int col)
{
    clearLabels();
    for(int c = 0; c < col; ++c)
    {
        for(int r = 0; r < row; ++r)
        {
            QChar letter = 'A' + r;
            QLabel* lab = new QLabel(letter);
            m_grid->addWidget(lab, r, c, 1, 1, Qt::AlignCenter);
        }
    }
    // 重新设置布局属性
    m_grid->setSpacing(0);
    m_grid->setHorizontalSpacing(0);
    m_grid->setContentsMargins(0, 0, 0, 0);
}

Status::CircleState CircleLabelBox::circleState(int row, int col)
{
    return static_cast<Status::CircleState>(static_cast<CircleLabel*>(m_grid->itemAtPosition(row,col)->widget())->getState());
}

Status::BoxCircleStates CircleLabelBox::boxCircleStates()
{
    Status::BoxCircleStates boxStates;
    for (int col =0;col < m_col; col++) {
        Status::ColCircleStates colCircleStates;
        for (int row = 0;row < m_row;row++) {
            colCircleStates.append(circleState(row,col));
        }
        boxStates.append(colCircleStates);
    }
    return boxStates;
}

void CircleLabelBox::updateCircleText(int row, int col, QString name)
{
    if(row < 0 || col < 0 || col > m_col-1 || row > m_row -1) return;
    static_cast<CircleLabel*>(m_grid->itemAtPosition(row,col)->widget())->setText(name);
}

void CircleLabelBox::updateAllState(Status::CircleState state)
{
    for (int row =0;row < m_row; row++) {
        for (int col = 0;col < m_col;col++) {
            static_cast<CircleLabel*>(m_grid->itemAtPosition(row,col)->widget())->setState(state);
        }
    }
}

void CircleLabelBox::setContentsMargins(int left, int top, int right, int bottom)
{
    m_grid->setContentsMargins(left,top,right,bottom);
}

void CircleLabelBox::paintEvent(QPaintEvent *event)
{
    return QWidget::paintEvent(event);
}

int CircleLabelBox::col() const
{
    return m_col;
}

void CircleLabelBox::setCircleColor(int row, int col, const QColor& newColorr)
{
    if(row < 0 || col < 0 || col > m_col-1 || row > m_row -1) return;
    static_cast<CircleLabel*>(m_grid->itemAtPosition(row,col)->widget())->setColor(newColorr);
}

#include "suckerwidget.h"
#include "application.h"
#include "data/tabledata.h"

const int DEFAULT_CIRCLE_SIZE = 16;

SuckerWidget::SuckerWidget()
{

}

void SuckerWidget::onUpdateBorad(PosInfo pos)
{
    if(pos.posname != m_pos)
    {
        return;
    }
    //遍历改变每个圆孔的状态
    int dprow = pos.row -1;//最小行数
    int dpcol = pos.col -1;//最小列数
    if(-1 == pos.col)
    {
        qDebug() << "pos";
    }
    for (int i = pos.row -1; i<m_row;i++) {
        for (int j = pos.col -1; j<pos.col + 2;j++) {
            if(i <0 || j < 0 || i > m_row-1 || j >m_col -1) continue;
            if(m_pBoardTable[i][j])//如果有TIP才改变状态
            {
                m_circleLabelBox->updateCircleState(i,j,pos.state);
                PosInfo tmpPos = pos;
                tmpPos.row = i - dprow;
                tmpPos.col = i - dpcol;
                TableData::instance()->updateDP24(tmpPos,true);
                if(Circle_Finish == pos.state)
                    m_pBoardTable[i][j] = false;//取走tip头后置为false;
            }
        }
    }
    qDebug() << "pos" << pos.posname << "row" << pos.row << "col" << pos.col << "state" << pos.state;
}

void SuckerWidget::onUpdateBoardCirclesState(EnumConsumeTypeUI pos, int col,Status::CircleState state)
{
    if(pos != m_pos || col > m_row)
    {
        return;
    }
    for (int i =0;i<m_row;i++) {
        for (int j =0;j < col;j++) {
            m_circleLabelBox->updateCircleState(i,j,state);
        }
    }
}

void SuckerWidget::onInitBoard()
{
    for (int i =0;i<m_row;i++) {
        for (int j =0;j < m_col;j++) {
            m_circleLabelBox->updateCircleState(i,j,Status::Circle_Normal);
        }
    }
}

void SuckerWidget::init()
{
    //维护盘面初始化设置为tip头为满
    m_pBoardTable = new bool*[m_row];
    for(int i =0;i<m_row;i++)
    {
        m_pBoardTable[i] = new bool[m_col];
        for(int j =0;j<m_col;j++)
        {
            m_pBoardTable[i][j] = true;
        }

    }
    connect(hApp->m_sigmanager,SIGNAL(updateCircleStatus(PosInfo)),this,SLOT(onUpdateBorad(PosInfo)));
    connect(hApp->m_sigmanager,SIGNAL(initAllBoard()),this,SLOT(onInitBoard()));
}

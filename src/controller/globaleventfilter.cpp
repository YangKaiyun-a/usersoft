#include "globaleventfilter.h"

#include <QDialog>
#include <QEvent>
#include <QKeyEvent>

GlobalEventFilter::GlobalEventFilter(QObject *parent) : QObject(parent)
{

}

bool GlobalEventFilter::eventFilter(QObject *obj, QEvent *e)
{
    QDialog *pDialog = qobject_cast<QDialog *>(obj);
    if (pDialog != NULL)
    {
        switch (e->type())
        {
        case QEvent::KeyPress:
        {
            QKeyEvent *pKeyEvent = static_cast<QKeyEvent*>(e);
            if (pKeyEvent->key() == Qt::Key_Escape)
            {
                return true;
            }
        }
        default:
            break;
        }
    }
    return QObject::eventFilter(obj, e);
}

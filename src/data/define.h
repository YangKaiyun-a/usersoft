#ifndef DEFINE_H
#define DEFINE_H


#define CHANGE_BORDER(widget) {\
    style()->unpolish(widget);\
    style()->polish(widget);\
    widget->update();\
}

#define HUGO "HUGO"
#define HCSCI "HCSCI"
#define JIANGHAN "JIANGHAN"
#define GL01 "GL01"
#define GL_Lite "GL_Lite"

#endif // DEFINE_H

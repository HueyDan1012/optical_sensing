#ifndef INVERTSLIDER_H
#define INVERTSLIDER_H
#include <QSlider>
#include <QObject>
#include <QMouseEvent>

class InvertSlider : public QSlider
{
    Q_OBJECT
public:
    explicit InvertSlider(QWidget *parent =0);
signals:
    void invertValueChanged(int value);

public slots:

    void notifyValueChanged(int value);
    void setInvertValue(int value);

};
#endif // INVERTSLIDER_H

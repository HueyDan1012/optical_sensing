#ifndef QDOUBLEHORIZONTALSLIDE_H
#define QDOUBLEHORIZONTALSLIDE_H

#include <QSlider>

class QDoubleHorizontalSlide : public QSlider
{
    Q_OBJECT
public:
     explicit QDoubleHorizontalSlide(QWidget *parent = 0);

signals:
    void doubleValueChanged(double value);

public slots:

    void notifyValueChanged(int value);
    void setDoubleValue(double value);
};

#endif // QDOUBLEHORIZONTALSLIDE_H

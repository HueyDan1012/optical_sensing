#include "qdoublehorizontalslide.h"


QDoubleHorizontalSlide::QDoubleHorizontalSlide(QWidget *parent):
    QSlider( parent)
{
    connect(this, SIGNAL(valueChanged(int)), this, SLOT(notifyValueChanged(int)));
}



void QDoubleHorizontalSlide::notifyValueChanged(int value)
{
    double doubleValue =  value/100.0f;
    emit doubleValueChanged(doubleValue);
}

void QDoubleHorizontalSlide::setDoubleValue(double value)
{
    int IntValue = value*100;
    this->setValue(IntValue);
}


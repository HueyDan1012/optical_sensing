#include "invertslider.h"

InvertSlider::InvertSlider(QWidget* parent ):QSlider(parent)
{
    connect(this, SIGNAL(valueChanged(int)), this, SLOT(notifyValueChanged(int)));

}

void InvertSlider::notifyValueChanged(int value)
{
    int valueInv = maximum() - value;
    emit invertValueChanged(valueInv);

}

void InvertSlider::setInvertValue(int value)
{
    int valueAct = maximum() - value;
    this->setValue(valueAct);
}


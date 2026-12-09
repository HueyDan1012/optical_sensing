#ifndef NTUVideoZoomWidget_H
#define NTUVideoZoomWidget_H

#include <QObject>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QMouseEvent>
#include <QImage>
#include <QRgb>
#include <QTime>
#include <QDebug>
#include <QMutex>
#include <QMutexLocker>
#include <QFileDialog>
#include <QSettings>
#include <QPair>

struct ptDimension
{
    QPair<QPointF, QPointF> pt;
    int index;
};

class NTUVideoZoomWidget : public QGraphicsView {
    Q_OBJECT

public:
    explicit NTUVideoZoomWidget(QWidget *parent = 0);
    ~NTUVideoZoomWidget();

    void setHLine(int Hpt1, int Hpt2);
    void setVLine(int Vpt1, int Vpt2);
    void setBackgroundImage();
    void setSubtrack(bool enable);
    int getHData(QVector<uchar> &m_HrizontalData);
    int getVData(QVector<uchar> &m_verticalData);

    void setLineProfile(bool enable);
    void saveImage();
    void setOffsetEnable(bool enable);
    void newAddPoint(bool value);
    void newCalibration(bool value);

signals:
    void updateHData(QVector<uchar> data);
    void updateVData(QVector<uchar> data);
    void updatePixel(float value);

public slots:
    void showImage(QImage image);
    void fitImage();
    void onOffsetval(int value);
    void onScale(float value);
    void clear();

protected:
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
    virtual void mouseReleaseEvent(QMouseEvent *event);
    virtual void wheelEvent(QWheelEvent *event);
    virtual void resizeEvent(QResizeEvent *event);
protected slots:
    virtual void showContextMenu(const QPoint & pos);
private:
    QGraphicsScene *scene=nullptr;
    QGraphicsPixmapItem *item=nullptr;
    bool firtTime;
    bool m_subtract;
    bool m_offset;
    bool m_lineProfile;

    uchar m_offsetVal;

    QMutex m_mtx;

    int m_Hpt1;
    int m_Hpt2;
    int m_Vpt1;
    int m_Vpt2;

    double m_HptA;
    double m_HptB;

    double m_VptA;
    double m_VptB;


    QVector<int> m_Hpoint;
    QVector<int> m_Vpoint;

    QImage m_image;
    QImage m_backgroudImage;
    QImage m_subtractImage;
    QVector<ptDimension> m_points;
    bool m_addPoints;
    bool m_calibration;
    float m_scale;
    QPointF m_startPoint;
    QPointF m_endPoint;

    QImage subtrackImage(QImage src1Image, QImage src2Image);

    void drawDimensionLine(QPainter &painter, ptDimension pt);
};

#endif // NTUVideoZoomWidget_H

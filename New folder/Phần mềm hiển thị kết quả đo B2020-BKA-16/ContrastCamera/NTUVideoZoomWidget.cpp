#include "NTUVideoZoomWidget.h"


#include <QScrollBar>
#include <QMenu>

NTUVideoZoomWidget::NTUVideoZoomWidget(QWidget *parent) : QGraphicsView(parent), firtTime(false), m_subtract(false), m_lineProfile(true),  m_offset(false),m_offsetVal(0),
    m_addPoints(false), m_calibration(false), m_scale(1.0f)
{
    scene = new QGraphicsScene(this);
    item = new QGraphicsPixmapItem;

    scene->addItem(item);
    setScene(scene);

    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(showContextMenu(const QPoint&)));

}


void NTUVideoZoomWidget::showImage(QImage qimage){

    m_image = qimage.copy();
    // If first ever camera image, fit in view
    if(item->pixmap().isNull() || !firtTime){
        QPixmap pixmap = QPixmap::fromImage(m_image);

        item->setPixmap(pixmap);
        this->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        firtTime = true;

    } else {
        QPixmap pixmap;
        if(!m_subtract)
            pixmap = QPixmap::fromImage(m_image);
        else
        {

            m_subtractImage = subtrackImage(m_image, m_backgroudImage);
            if(m_subtractImage.isNull())
                return;

            pixmap = QPixmap::fromImage(m_subtractImage );

        }

        if(m_lineProfile)
        {
            // I draw on it
            QPainter painter(&pixmap);
            QPen pen(Qt::red);

            pen.setWidth(10);
            painter.setPen(pen);
            painter.drawLine(QPointF( 0, m_Hpt1), QPointF(pixmap.width(), m_Hpt2));
            painter.drawLine(QPointF( m_Vpt1, 0), QPointF(m_Vpt2, pixmap.height()));

        }
        if(m_addPoints)

        {
            if( m_endPoint != QPointF(0, 0))
            {
            QPainter painter(&pixmap);
            ptDimension pt;
            pt.index = 0;
            pt.pt = QPair<QPointF, QPointF>(m_startPoint, m_endPoint);
            drawDimensionLine(painter, pt);
            }

        }
        if(m_points.size() >0)
        {            QPainter painter(&pixmap);

            foreach (ptDimension pt, m_points) {
                drawDimensionLine(painter, pt);

            }
        }
        item->setPixmap(pixmap);
    }

}


void NTUVideoZoomWidget::mousePressEvent(QMouseEvent *event)
{
    //    // Drag mode : change the cursor's shape
    //    if (event->button() == Qt::LeftButton)
    //        this->setDragMode(QGraphicsView::ScrollHandDrag);
       if (event->button() == Qt::LeftButton && m_addPoints)
       {
           m_startPoint = mapToScene(event->pos());
       }


    QGraphicsView::mousePressEvent(event);
}

void NTUVideoZoomWidget::mouseMoveEvent(QMouseEvent *event)
{
    if(m_addPoints)
    {
        m_endPoint =  mapToScene(event->pos());
    }
}

// Called when a mouse button is pressed
void NTUVideoZoomWidget::mouseReleaseEvent(QMouseEvent *event)
{
    //    // Exit drag mode : change the cursor's shape
    //    if (event->button() == Qt::LeftButton) this->setDragMode(QGraphicsView::NoDrag);
    if(event->button() == Qt::LeftButton && m_addPoints)
    {
       m_addPoints = false;
       ptDimension pt_tmp;
       pt_tmp.pt = QPair<QPointF, QPointF>(m_startPoint, m_endPoint);
       pt_tmp.index = m_points.size()+1;

       m_points.append(pt_tmp);



       if(m_calibration)
       {
           float length = sqrt(pow(m_endPoint.x()-m_startPoint.x(), 2) + pow(m_endPoint.y() - m_startPoint.y(), 2));

           emit updatePixel(length);
           m_calibration = false;
       }
       m_startPoint = QPointF(0, 0);
       m_endPoint = QPointF(0, 0);
    }

    QGraphicsView::mouseReleaseEvent(event);
}


void NTUVideoZoomWidget::wheelEvent(QWheelEvent *event)
{
    // When zooming, the view stay centered over the mouse
    this->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

    double factor = 1.3;
    if(event->delta() > 0)
        // Zoom in
        scale(factor, factor);
    else
        // Zooming out
        scale(1.0 / factor, 1.0 / factor);

    // The event is processed
    event->accept();

    if(this->horizontalScrollBar()->isVisible() || this->verticalScrollBar()->isVisible())
        this->setDragMode(QGraphicsView::ScrollHandDrag);
    else
        this->setDragMode(QGraphicsView::NoDrag);
}

// Overloaded functionthat catch the resize event
void NTUVideoZoomWidget::resizeEvent(QResizeEvent *event)
{
    //    // First call, the scene is created
    //    if(event->oldSize().width() == -1 || event->oldSize().height() == -1) return;

    //    // Get the previous rectangle of the scene in the viewport
    //    QPointF P1=mapToScene(QPoint(0,0));
    //    QPointF P2=mapToScene(QPoint(event->oldSize().width(),event->oldSize().height()));

    //    // Stretch the rectangle around the scene
    //    if (P1.x()<0) P1.setX(0);
    //    if (P1.y()<0) P1.setY(0);
    //    if (P2.x()>scene->width()) P2.setX(scene->width());
    //    if (P2.y()>scene->height()) P2.setY(scene->height());

    //    // Fit the previous area in the scene
    //    this->fitInView(QRect(P1.toPoint(),P2.toPoint()),Qt::KeepAspectRatio);

    if(this->horizontalScrollBar()->isVisible() || this->verticalScrollBar()->isVisible())
        this->setDragMode(QGraphicsView::ScrollHandDrag);
    else
        this->setDragMode(QGraphicsView::NoDrag);

    QGraphicsView::resizeEvent(event);
}



// Display contextual menu
void NTUVideoZoomWidget::showContextMenu(const QPoint &pos)
{
    // Get the mouse position in the scene
    QPoint globalPos = mapToGlobal(pos);
    // Create the menu and add action
    QMenu contextMenu;
    contextMenu.addAction("Reset view", this, SLOT(fitImage()));
    // Display the menu
    contextMenu.exec(globalPos);
}


QImage NTUVideoZoomWidget::subtrackImage(QImage src1Image, QImage src2Image)
{
    if(src1Image.isNull() || src2Image.isNull() || src1Image.height() <=0 || src1Image.width() <=0 || src2Image.height() <=0 || src2Image.width() <=0)
        return QImage(NULL);

    QImage retImg(src1Image.width(),src1Image.height(),QImage::Format_Grayscale8);
    retImg.setColor( 0, Qt::black );
    retImg.fill(0);

    uchar offset =0;
    if(m_offset)
        offset = m_offsetVal;
#pragma omp parallel for
    for(int i =0; i< src1Image.height();i++)
    {
        uchar* scan1 = src1Image.scanLine(i);
        uchar* scan2 = src2Image.scanLine(i);
        uchar* scandst = retImg.scanLine(i);
#pragma omp parallel for
        for(int j=0; j< src1Image.width();j++)
        {
            uchar val1 = scan1[j];
            uchar val2 =  scan2[j];
            scandst[j] = qAbs(val1 -val2) + offset;
        }
    }
    return retImg.copy();
}

void NTUVideoZoomWidget::drawDimensionLine(QPainter &painter, ptDimension pt)
{
    painter.setPen(QPen(Qt::red, 5));
    //
    QPointF pt00 = pt.pt.first;
    QPointF pt01 = pt.pt.second;

    // left
    painter.drawLine(QPointF(pt00.x(), pt00.y()-20), QPointF(pt00.x(), pt00.y()+20));

    //right
    painter.drawLine(QPointF(pt01.x(), pt01.y()-20), QPointF(pt01.x(), pt01.y()+20));

    // line
    painter.drawLine(pt00, pt01);

    //text
    QPointF pt_text;
    pt_text.setX((pt01.x() - pt00.x())/2 + pt00.x() - 50);
    pt_text.setY(std::min(pt00.y(), pt01.y()) - 20);
    float length = sqrt(pow(pt01.x()-pt00.x(), 2) + pow(pt01.y() - pt00.y(), 2));

    QFont font( "Helvetica" );
    font.setPointSize( 32 );
    painter.setFont( font );

    if(!m_calibration)
    {
        length*=m_scale;
     painter.drawText(pt_text, QString("%1 um").arg(length));
    }else
    {
        painter.drawText(pt_text, QString("%1 pixel").arg(length));
    }

}



void NTUVideoZoomWidget::fitImage(){

    // Turn scroll bars off temporarily to get correct widget size
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    this->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);

    // Restore scroll bar policy
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
}

void NTUVideoZoomWidget::onOffsetval(int value)
{
    m_offsetVal = value;
}

void NTUVideoZoomWidget::onScale(float value)
{
    m_scale = value;
}

void NTUVideoZoomWidget::clear()
{
    m_points.clear();
}

void NTUVideoZoomWidget::newAddPoint(bool value)
{
    m_addPoints = value;
}

void NTUVideoZoomWidget::newCalibration(bool value)
{
    m_calibration = true;
}

NTUVideoZoomWidget::~NTUVideoZoomWidget(){
    if(item) delete item;
    if(scene) delete scene;
}

void NTUVideoZoomWidget::setHLine(int Hpt1, int Hpt2)
{
    m_Hpt1 = Hpt1;
    m_Hpt2 = Hpt2;

    int width = m_image.width()!=0? m_image.width(): 1920;
    int height = m_image.height()!=0? m_image.height(): 1200;

    double X1 = 0;
    double X2 = width;

    double Y1= Hpt1;
    double Y2 = Hpt2;

    m_HptA =  (Y1- Y2)/(double)(X1- X2);
    m_HptB = (Y1- m_HptA*X1);

    m_Hpoint.clear();
   #pragma omp parallel for
    for (int i = 0; i < width; ++i) {
        int index =   m_HptA*(double)i + m_HptB;

        if(index <0)
            index =0;
        else if(index >= height)
            index = height-1;
        m_Hpoint.push_back(index);
    }
}

void NTUVideoZoomWidget::setVLine(int Vpt1, int Vpt2)
{
    m_Vpt1 = Vpt1;
    m_Vpt2 = Vpt2;

    int width = m_image.width()!=0? m_image.width(): 1920;
    int height = m_image.height()!=0? m_image.height(): 1200;

    double X1 = Vpt1;
    double X2 = Vpt2;

    double Y1= 0;
    double Y2 = height;

    m_VptA =  (Y1- Y2)/(double)(X1- X2);
    m_VptB = (Y1- m_VptA*X1);

    m_Vpoint.clear();

    for (int i = 0; i < height; ++i) {
        int index =  (i- m_VptB)/m_VptA;

        if(index <0)
            index =0;
        else if(index >= width)
            index = width-1;
        m_Vpoint.push_back(index);
    }
}

void NTUVideoZoomWidget::setBackgroundImage()
{

    m_backgroudImage=  m_image.copy();
    m_backgroudImage.save("image\background.bmp");
}

void NTUVideoZoomWidget::setSubtrack(bool enable)
{
    m_subtract = enable;
}

int NTUVideoZoomWidget::getVData(QVector<uchar> &m_verticalData)
{
    QImage image = m_subtractImage.copy();

    if(!image.isNull())
    {
        m_verticalData.resize(m_Vpoint.size());
        for (int i = 0; i < m_Vpoint.size(); ++i) {
            uchar* imgCols = image.scanLine(i);
            m_verticalData[i]= imgCols[m_Vpoint[i]];
        }
        return 0;
    }
    else
    {
        return -1;
    }
}

void NTUVideoZoomWidget::setLineProfile(bool enable)
{
    m_lineProfile = enable;
}

void NTUVideoZoomWidget::saveImage()
{

    // fillter earn ending
    const QString DEFAULT_DIR_KEY("default_dir");
    QSettings mysetting;

    QFileDialog dialog(this, tr("Save Excell file"),
                       mysetting.value(DEFAULT_DIR_KEY).toString());

    QStringList filters;
    filters << "bmp (*.bmp )";
    dialog.setNameFilters(filters);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);
    dialog.setWindowFlags(Qt::Dialog | Qt::WindowStaysOnTopHint);

    if (dialog.exec() != QDialog::Accepted)
        return;

    QString fn = dialog.selectedFiles()[0];

    if (fn.isEmpty())
        return;

    QDir currentdir;

    mysetting.setValue(DEFAULT_DIR_KEY, currentdir.absoluteFilePath(fn));

    m_image.save(fn +"_raw.bmp");
    m_subtractImage.save(fn +"_subtractImage.bmp");
}

void NTUVideoZoomWidget::setOffsetEnable(bool enable)
{
    if(!enable)
        m_offsetVal = 0;
    m_offset = enable;
}

int NTUVideoZoomWidget::getHData(QVector<uchar> &m_HorizontalData)
{
    QImage image = m_subtractImage.copy();

    if(!image.isNull())
    {
        m_HorizontalData.resize(m_Hpoint.size());
#pragma omp parallel for
        for (int i = 0; i < m_Hpoint.size(); ++i) {
            uchar* imgCols = image.scanLine(m_Hpoint[i]);
            m_HorizontalData[i] = imgCols[i];
        }
        return 0;
    }
    else
        return -1;
}

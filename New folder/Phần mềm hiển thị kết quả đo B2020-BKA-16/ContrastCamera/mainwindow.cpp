#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow), m_enablePlot(false),captureWorkThread(NULL), m_timer(NULL), m_firstH(false), m_firstV(false)
{
    ui->setupUi(this);
    m_pCCDCtrl = new CCCDCtrl();

    QSettings setting("setting.ini", QSettings::IniFormat);
    ui->spinBox_Hpt1->setValue(setting.value("Hpt1", 100).toInt());
    ui->spinBox_Hpt2->setValue(setting.value("Hpt2", 100).toInt());

    ui->spinBox_Vpt1->setValue(setting.value("Vpt1", 100).toInt());
    ui->spinBox_Vpt2->setValue(setting.value("Vpt2", 100).toInt());
    ui->checkBox_lineProfile->setChecked(setting.value("Lineprofile", true).toBool());
    ui->graphicsView->setLineProfile(setting.value("Lineprofile", true).toBool());

    float l =  setting.value("length", 100).toFloat();
     float value = setting.value("pixel", 200).toFloat();
     float scale = setting.value("scale", 2).toFloat();

     ui->lineEdit_length->setText(QString::number(l));
     ui->lineEdit_pixel->setText(QString::number(value));
     ui->lineEdit_scale->setText(QString::number(scale));

    ui->graphicsView->onScale(scale);


    connect(ui->graphicsView, SIGNAL(updatePixel(float)), this, SLOT(updateScale(float)));


}

MainWindow::~MainWindow()
{


    if(captureWorkThread!=NULL)
    {

        QMetaObject::invokeMethod(m_pCCDCtrl, "StopCapture");
        captureWorkThread->quit();
        captureWorkThread->wait();
    }

    m_pCCDCtrl->Exit();


    QSettings setting("setting.ini", QSettings::IniFormat);
    setting.setValue("Hpt1", ui->spinBox_Hpt1->value());
    setting.setValue("Hpt2", ui->spinBox_Hpt2->value());

    setting.setValue("Vpt1", ui->spinBox_Vpt1->value());
    setting.setValue("Vpt2", ui->spinBox_Vpt2->value());
    setting.setValue("Lineprofile", ui->checkBox_lineProfile->isChecked());

    delete ui;
}

void MainWindow::timerOut()
{
    QMutexLocker locker(&m_mtx);
    if(ui->graphicsView->getHData(hdata)==0)
       {

        //ui->widget_graphCol->updateData(hdata);
        // generate some data:
        QVector<double> x(hdata.size()), y(hdata.size()); // initialize with entries 0..100
#pragma omp parallel for
        for (int i=0; i<hdata.size(); ++i)
        {
          x[i] = i; // x goes from -1 to 1
          y[i] = hdata[i]; // let's plot a quadratic function
        }
        // create graph and assign data to it:
        if(!m_firstH)
        {
        ui->widget_graphCol->addGraph();
        m_firstH = true;
        }
        ui->widget_graphCol->graph(0)->setData(x, y);
        // give the axes some labels:
        ui->widget_graphCol->xAxis->setLabel("Index");
        ui->widget_graphCol->yAxis->setLabel("Intensity");
        // set axes ranges, so we see all data:
        ui->widget_graphCol->xAxis->setRange(0, hdata.size());
        ui->widget_graphCol->yAxis->setRange(0, 255);
        ui->widget_graphCol->replot();
    }


    if(ui->graphicsView->getVData(vdata)==0)
    {
        // generate some data:
        QVector<double> x(vdata.size()), y(vdata.size()); // initialize with entries 0..100
#pragma omp parallel for
        for (int i=0; i<vdata.size(); ++i)
        {
          x[i] = i; // x goes from -1 to 1
          y[i] = vdata[i]; // let's plot a quadratic function
        }
        // create graph and assign data to it:
        if(!m_firstV)
        {
        ui->widget_graphRow->addGraph();
        m_firstV = true;
        }
        ui->widget_graphRow->graph(0)->setData(x, y);
        // give the axes some labels:
        ui->widget_graphRow->xAxis->setLabel("Index");
        ui->widget_graphRow->yAxis->setLabel("Intensity");
        // set axes ranges, so we see all data:
        ui->widget_graphRow->xAxis->setRange(0, vdata.size());
        ui->widget_graphRow->yAxis->setRange(0, 255);
        ui->widget_graphRow->replot();
    }

}


void MainWindow::updateListCamera()
{

    ui->treeWidget_camera->clear();
    ui->treeWidget_camera->setColumnCount(2);

    ui->comboBox_cameraList->clear();

    for (int i = 0; i < m_pCCDCtrl->m_camera.m_cameraID.size(); ++i) {

        ui->comboBox_cameraList->addItem(tr("Camera[%1]").arg(i));

        QTreeWidgetItem *cameraItem = new QTreeWidgetItem(ui->treeWidget_camera);
        cameraItem->setText(0, tr("Camera[%1]").arg(i));

        QTreeWidgetItem *treeItemKey = new QTreeWidgetItem();
        treeItemKey->setText(0, "Key:");
        treeItemKey->setText(1, QString::fromLatin1(m_pCCDCtrl->m_camera.m_cameraID[i].Key));

        QTreeWidgetItem *treeItemVendo = new QTreeWidgetItem();
        treeItemVendo->setText(0, "Vendor:");
        treeItemVendo->setText(1, QString::fromLatin1(m_pCCDCtrl->m_camera.m_cameraID[i].Vendor));

        QTreeWidgetItem *treeItemModel = new QTreeWidgetItem();
        treeItemModel->setText(0, "Model:");
        treeItemModel->setText(1, QString::fromLatin1(m_pCCDCtrl->m_camera.m_cameraID[i].ModelName));

        QTreeWidgetItem *treeItemSerial = new QTreeWidgetItem();
        treeItemSerial->setText(0, "Serial:");
        treeItemSerial->setText(1, QString::fromLatin1(m_pCCDCtrl->m_camera.m_cameraID[i].SerialNumber));

        cameraItem->addChild(treeItemKey);
        cameraItem->addChild(treeItemVendo);
        cameraItem->addChild(treeItemModel);
        cameraItem->addChild(treeItemSerial);
    }

    ui->treeWidget_camera->expandAll();

}

void MainWindow::updateCameraParameters()
{
    ui->doubleSpinBox_AcquisionFrameRate->blockSignals(true);
    ui->horizontalSlider_AcquisionFrameRate->setValue(m_pCCDCtrl->m_camera.getAcquisionFrameRate()*100);
    ui->doubleSpinBox_AcquisionFrameRate->blockSignals(false);

    {
        bool acquisionFrameEnable = m_pCCDCtrl->m_camera.getAcquiSionFrameRateEnable();
        ui->checkBox_AcquisionFrameRate->setChecked(acquisionFrameEnable);
        ui->horizontalSlider_AcquisionFrameRate->setEnabled(acquisionFrameEnable);
        ui->doubleSpinBox_AcquisionFrameRate->setEnabled(acquisionFrameEnable);
    }

    ui->doubleSpinBox_ExposureTime->blockSignals(true);
    ui->horizontalSlider_ExposureTime->setValue(m_pCCDCtrl->m_camera.GetShutter()*100);
    ui->doubleSpinBox_ExposureTime->blockSignals(false);


    ui->doubleSpinBox_GainRaw->blockSignals(true);
    ui->horizontalSlider_GainRaw->setValue(m_pCCDCtrl->m_camera.GetGain()*100);
    ui->doubleSpinBox_GainRaw->blockSignals(false);

    ui->doubleSpinBox_Gamma->blockSignals(true);
    ui->horizontalSlider_Gamma->setValue(m_pCCDCtrl->m_camera.GetGamma()*100);
    ui->doubleSpinBox_Gamma->blockSignals(false);

    ui->spinBox_Brighness->blockSignals(true);
    ui->horizontalSlider_Brighness->setValue(m_pCCDCtrl->m_camera.GetBrightness());
    ui->spinBox_Brighness->blockSignals(false);

    ui->spinBox_Sharpness->blockSignals(true);
    ui->horizontalSlider_Sharpness->setValue(m_pCCDCtrl->m_camera.GetSharpness());
    ui->spinBox_Sharpness->blockSignals(false);

    ui->checkBox_Sharpness->blockSignals(true);
    ui->checkBox_Sharpness->setChecked(m_pCCDCtrl->m_camera.GetSharpnessEnable());
    ui->checkBox_Sharpness->blockSignals(false);

    ui->comboBox_Balance_white_auto->blockSignals(true);
    QString WBmode= QString::fromStdString(m_pCCDCtrl->m_camera.GetWBMode());
    int index =   ui->comboBox_Balance_white_auto->findData(WBmode);
    if ( index != -1 ) { // -1 for not found
        ui->comboBox_Balance_white_auto->setCurrentIndex(index);
    }
    ui->comboBox_Balance_white_auto->blockSignals(false);

    m_pCCDCtrl->m_camera.GetWBSelector("Red");
    ui->doubleSpinBox_RGain->blockSignals(true);
    ui->horizontalSlider_RGain->setValue(m_pCCDCtrl->m_camera.GetWBVal());
    ui->doubleSpinBox_RGain->blockSignals(false);

    m_pCCDCtrl->m_camera.GetWBSelector("Green");
    ui->doubleSpinBox_GGain->blockSignals(true);
    ui->horizontalSlider_GGain->setValue(m_pCCDCtrl->m_camera.GetWBVal());
    ui->doubleSpinBox_GGain->blockSignals(false);

    m_pCCDCtrl->m_camera.GetWBSelector("Blue");
    ui->doubleSpinBox_BGain->blockSignals(true);
    ui->horizontalSlider_BGain->setValue(m_pCCDCtrl->m_camera.GetWBVal());
    ui->doubleSpinBox_BGain->blockSignals(false);
}

void MainWindow::on_pushButton_refresh_clicked()
{

    if(m_pCCDCtrl->m_camera.detectCamera()!= 0)
    {
        QMessageBox::information(this, "ERROR", "Cannot detect any Camera!", QMessageBox::Ok);
        return;
    }
    else
    {
        ui->pushButton_connectCamera->setEnabled(true);
        this->updateListCamera();
    }
}


void MainWindow::on_pushButton_connectCamera_clicked(bool checked)
{

    if(checked)
    {
        int IdCamera = ui->comboBox_cameraList->currentIndex();

        if(m_pCCDCtrl->CCD_OK != 1)
        {
            m_pCCDCtrl->nIndex = IdCamera;
            if( 0 > m_pCCDCtrl->Init() )
            {
                QMessageBox::information(this, "ERROR", "Cannot connect to Camera!", QMessageBox::Ok);
                return;
            }

            ui->comboBox_cameraList->setEnabled(false);
            ui->pushButton_connectCamera->setIcon(QIcon(":/icons/Parts_Btn_Device_List_Connect_Disable.png"));
            ui->pushButton_connectCamera->setText("Disconnect");

            int Width = m_pCCDCtrl->Width;
            int Height = m_pCCDCtrl->Height;
            ui->horizontalSlider_pt1->setMaximum(Width);
            ui->spinBox_Vpt1->setMaximum(Width);

            ui->horizontalSlider_pt2->setMaximum(Width);
            ui->spinBox_Vpt2->setMaximum(Width);

            ui->verticalSlider_pt1->setMaximum(Height);
            ui->spinBox_Hpt1->setMaximum(Height);

            ui->verticalSlider_pt2->setMaximum(Height);
            ui->spinBox_Hpt2->setMaximum(Height);
            updateCameraParameters();
        }

    }
    else
    {

        if(captureWorkThread!=NULL)
        {
            ui->startGrab->setChecked(false);

            ui->startGrab->setIcon(QIcon(":/icons/Parts_Btn_Play_Normal.png"));
            ui->startGrab->setText("Start");
            // QMetaObject::invokeMethod(m_pCCDCtrl, "StopCapture");
            //captureWorkThread->quit();
            //captureWorkThread->wait();

            ui->pushButton_graph->setChecked(false);
            ui->pushButton_subtract->setChecked(false);
            if(m_timer!=NULL)
            {
                m_timer->stop();
                disconnect(m_timer, SIGNAL(timeout()), this, SLOT(timerOut()));
            }
        }
        m_pCCDCtrl->Exit();
        ui->comboBox_cameraList->setEnabled(true);
        ui->pushButton_connectCamera->setIcon(QIcon(":/icons/Parts_Btn_Device_List_Disconnect_Disable.png"));
        ui->pushButton_connectCamera->setText("Connect");
    }
}


void MainWindow::on_comboBox_ExposureTime_currentTextChanged(const QString &arg1)
{
    if(arg1 == tr("Once"))
    {
        ui->horizontalSlider_ExposureTime->setEnabled(false);
        ui->doubleSpinBox_ExposureTime->setEnabled(false);
    }
    else if(arg1 == tr("Continuous"))
    {
        ui->horizontalSlider_ExposureTime->setEnabled(false);
        ui->doubleSpinBox_ExposureTime->setEnabled(false);
    }
    else
    {
        ui->horizontalSlider_ExposureTime->setEnabled(true);
        ui->doubleSpinBox_ExposureTime->setEnabled(true);
    }
    updateCameraParameters();
}

void MainWindow::on_comboBox_Balance_white_auto_currentTextChanged(const QString &arg1)
{
    if(arg1 == tr("Once"))
    {
        ui->horizontalSlider_RGain->setEnabled(false);
        ui->doubleSpinBox_RGain->setEnabled(false);

        ui->horizontalSlider_GGain->setEnabled(false);
        ui->doubleSpinBox_GGain->setEnabled(false);

        ui->horizontalSlider_BGain->setEnabled(false);
        ui->doubleSpinBox_BGain->setEnabled(false);
    }
    else if(arg1 == tr("Continuous"))
    {
        ui->horizontalSlider_RGain->setEnabled(false);
        ui->doubleSpinBox_RGain->setEnabled(false);

        ui->horizontalSlider_GGain->setEnabled(false);
        ui->doubleSpinBox_GGain->setEnabled(false);

        ui->horizontalSlider_BGain->setEnabled(false);
        ui->doubleSpinBox_BGain->setEnabled(false);
    }
    else
    {
        ui->horizontalSlider_RGain->setEnabled(true);
        ui->doubleSpinBox_RGain->setEnabled(true);

        ui->horizontalSlider_GGain->setEnabled(true);
        ui->doubleSpinBox_GGain->setEnabled(true);

        ui->horizontalSlider_BGain->setEnabled(true);
        ui->doubleSpinBox_BGain->setEnabled(true);
    }
    updateCameraParameters();
}


void MainWindow::on_doubleSpinBox_AcquisionFrameRate_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.setAcquisionFrameRate(arg1))
    {
        QMessageBox::information(this, "ERRO", "Can't set Acquision Frame Rate value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_checkBox_AcquisionFrameRate_clicked(bool checked)
{
    if(checked)
    {
        ui->doubleSpinBox_AcquisionFrameRate->setEnabled(true);
        ui->horizontalSlider_AcquisionFrameRate->setEnabled(true);
    }
    else
    {
        ui->doubleSpinBox_AcquisionFrameRate->setEnabled(false);
        ui->horizontalSlider_AcquisionFrameRate->setEnabled(false);
    }
    if(!m_pCCDCtrl->m_camera.setAcquiSionFrameRateEnable(checked))
    {
        QMessageBox::information(this, "ERRO", "Can't set Acquision Frame Rate to enable/disable", QMessageBox::Ok);
    }
    updateCameraParameters();
}


void MainWindow::on_comboBox_ExposureTime_currentIndexChanged(const QString &arg1)
{
    if(arg1 != "Off")
    {
        ui->horizontalSlider_ExposureTime->setEnabled(false);
        ui->doubleSpinBox_ExposureTime->setEnabled(false);

    }
    else
    {
        ui->horizontalSlider_ExposureTime->setEnabled(true);
        ui->doubleSpinBox_ExposureTime->setEnabled(true);
    }

    updateCameraParameters();
}

void MainWindow::on_doubleSpinBox_ExposureTime_valueChanged(double arg1)
{

    if(!m_pCCDCtrl->m_camera.SetShutter(arg1))
    {
        QMessageBox::information(this, "ERRO", "Can't set Exposure value", QMessageBox::Ok);
    }
}

void MainWindow::on_startGrab_clicked(bool checked)
{
    if(checked)
    {
        if(captureWorkThread==NULL)
        {
            this->captureWorkThread = new QThread(this);
            this->captureWorkThread->setObjectName("captureWorkThread");
            this->m_pCCDCtrl->moveToThread(captureWorkThread);
            captureWorkThread->start();
        }

        m_pCCDCtrl->StartCapture();

        //start grab from camera
        // connect(m_pCCDCtrl, SIGNAL(finish()), captureWorkThread, SLOT(deleteLater()));
        connect(captureWorkThread, SIGNAL(finished()), captureWorkThread, SLOT(deleteLater()));
        connect(m_pCCDCtrl, SIGNAL(reciverFrame(QImage)), ui->graphicsView, SLOT(showImage(QImage)), Qt::QueuedConnection);
        QMetaObject::invokeMethod(m_pCCDCtrl, "doWork");

        ui->startGrab->setIcon(QIcon(":/icons/Parts_Btn_Stop_Normal.png"));
        ui->startGrab->setText("Stop");

    }
    else
    {
        QMetaObject::invokeMethod(m_pCCDCtrl, "StopCapture");
        // captureWorkThread->quit();
        //captureWorkThread->wait();

        ui->startGrab->setIcon(QIcon(":/icons/Parts_Btn_Play_Normal.png"));
        ui->startGrab->setText("Start");

    }
}

void MainWindow::on_doubleSpinBox_GainRaw_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.SetGain(arg1))
    {
        QMessageBox::information(this, "ERROR", "Can't set GainRaw value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_doubleSpinBox_Gamma_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.SetGamma(arg1))
    {
        QMessageBox::information(this, "ERROR", "Can't set Gamma value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_spinBox_Brighness_valueChanged(int arg1)
{
    if(!m_pCCDCtrl->m_camera.SetBrightness(arg1))
    {
        QMessageBox::information(this, "ERROR", "Can't set Brightness value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_spinBox_Sharpness_valueChanged(int arg1)
{
    if(!m_pCCDCtrl->m_camera.SetSharpness(arg1))
    {
        QMessageBox::information(this, "ERROR", "Can't set Sharpness value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_checkBox_Sharpness_clicked(bool checked)
{
    if(!m_pCCDCtrl->m_camera.SetSharpnessEnable(checked))
    {
        QMessageBox::information(this, "ERROR", "Can't set Sharpness mode value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_comboBox_Balance_white_auto_currentIndexChanged(const QString &arg1)
{
    if(arg1== "Off")
    {
        ui->horizontalSlider_RGain->setEnabled(true);
        ui->horizontalSlider_GGain->setEnabled(true);
        ui->horizontalSlider_BGain->setEnabled(true);
        ui->doubleSpinBox_RGain->setEnabled(true);
        ui->doubleSpinBox_GGain->setEnabled(true);
        ui->doubleSpinBox_BGain->setEnabled(true);

    }
    else
    {
        ui->horizontalSlider_RGain->setEnabled(false);
        ui->horizontalSlider_GGain->setEnabled(false);
        ui->horizontalSlider_BGain->setEnabled(false);
        ui->doubleSpinBox_RGain->setEnabled(false);
        ui->doubleSpinBox_GGain->setEnabled(false);
        ui->doubleSpinBox_BGain->setEnabled(false);
    }

    if(!m_pCCDCtrl->m_camera.SetWBAuto(arg1.toLatin1().data()))
    {
        QMessageBox::information(this, "ERROR", "Can't set WB mode value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_doubleSpinBox_RGain_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.SetWB(arg1, "Red"))
    {
        QMessageBox::information(this, "ERROR", "Can't set WB Red value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_doubleSpinBox_GGain_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.SetWB(arg1, "Green"))
    {
        QMessageBox::information(this, "ERROR", "Can't set WB Green value", QMessageBox::Ok);
    }
}

void MainWindow::on_doubleSpinBox_BGain_valueChanged(double arg1)
{
    if(!m_pCCDCtrl->m_camera.SetWB(arg1, "Blue"))
    {
        QMessageBox::information(this, "ERROR", "Can't set WB Blue value", QMessageBox::Ok);
    }
    updateCameraParameters();
}

void MainWindow::on_spinBox_Vpt1_valueChanged(int arg1)
{
    int Vpt1 = arg1;
    int Vpt2 = ui->spinBox_Vpt2->value();

    ui->graphicsView->setVLine(Vpt1, Vpt2);
}

void MainWindow::on_spinBox_Hpt1_valueChanged(int arg1)
{
    int Hpt1 = arg1;
    int Hpt2 = ui->spinBox_Hpt2->value();

    ui->graphicsView->setHLine(Hpt1, Hpt2);
}

void MainWindow::on_spinBox_Vpt2_valueChanged(int arg1)
{
    int Vpt2 = arg1;
    int Vpt1 = ui->spinBox_Vpt1->value();

    ui->graphicsView->setVLine(Vpt1, Vpt2);
}

void MainWindow::on_spinBox_Hpt2_valueChanged(int arg1)
{
    int Hpt2 = arg1;
    int Hpt1 = ui->spinBox_Hpt1->value();

    ui->graphicsView->setHLine(Hpt1, Hpt2);
}

void MainWindow::on_pushButton_backGround_clicked()
{
    ui->graphicsView->setBackgroundImage();
    ui->pushButton_subtract->setEnabled(true);
}

void MainWindow::on_pushButton_subtract_clicked(bool checked)
{
    ui->graphicsView->setSubtrack(checked);
    ui->pushButton_graph->setEnabled(checked);
    //    if(checked)
    //    {
    //        connect(ui->graphicsView, SIGNAL(updateHData(QVector<uchar>)), ui->widget_graphCol, SLOT(updateData(QVector<uchar>)));

    //        connect(ui->graphicsView, SIGNAL(updateVData(QVector<uchar>)), ui->widget_graphRow, SLOT(updateData(QVector<uchar>)));
    //    }
    //    else
    //    {
    //        disconnect(ui->graphicsView, SIGNAL(updateHData(QVector<uchar>)), ui->widget_graphCol, SLOT(updateData(QVector<uchar>)));

    //        disconnect(ui->graphicsView, SIGNAL(updateVData(QVector<uchar>)), ui->widget_graphRow, SLOT(updateData(QVector<uchar>)));
    //    }

}


void MainWindow::on_pushButton_export_clicked()
{
    //![0]
    // fillter earn ending
    const QString DEFAULT_DIR_KEY("default_dir");
    QSettings mysetting;

    QFileDialog dialog(this, tr("Save Excell file"),
                       mysetting.value(DEFAULT_DIR_KEY).toString());

    QStringList filters;
    filters << "xlsx (*.xlsx )";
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

    //![0]

    //![1]
    QXlsx::Document xlsx;

    QColor borderColor = QColor(Qt::black);

    QXlsx::Format stylecells;
    stylecells.setFontSize(11);
    stylecells.setFontBold(false);
    stylecells.setHorizontalAlignment(QXlsx::Format::AlignLeft);
    stylecells.setVerticalAlignment(QXlsx::Format::AlignTop);
    stylecells.setLeftBorderStyle(QXlsx::Format::BorderThin);
    stylecells.setLeftBorderColor(borderColor);
    stylecells.setBottomBorderStyle(QXlsx::Format::BorderThin);
    stylecells.setBottomBorderColor(borderColor);
    stylecells.setRightBorderColor(borderColor);
    stylecells.setRightBorderStyle(QXlsx::Format::BorderThin);
    stylecells.setTopBorderColor(borderColor);
    stylecells.setTopBorderStyle(QXlsx::Format::BorderThin);


    xlsx.write(1,1, "Cols""");
    xlsx.write(2,1, "Index(Pixels)", stylecells);
    xlsx.write(2,2, "Intensity(0~255)", stylecells);

    QVector<uchar> rawDataCol = hdata;

    for (int i=3; i<rawDataCol.size()+3; ++i) {
        xlsx.write(i, 1, i-3, stylecells);   //A1:A9
        xlsx.write(i, 2, rawDataCol[i-3], stylecells); //B1:B9
    }



    xlsx.write(1,4, "Rows""");
    xlsx.write(2,4, "Index(Pixels)", stylecells);
    xlsx.write(2,5, "Intensity(0~255)", stylecells);

    QVector<uchar> rawDataRow = vdata;

    for (int i=3; i<rawDataRow.size()+3; ++i) {
        xlsx.write(i, 4, i-3, stylecells);   //A1:A9
        xlsx.write(i, 5, rawDataRow[i-3], stylecells); //B1:B9
    }


    QXlsx::Chart *scatterChartCol = xlsx.insertChart(5, 6, QSize(600, 300));
    scatterChartCol->setChartType(QXlsx::Chart::CT_Scatter);
    //Will generate three lines.
    scatterChartCol->addSeries(QXlsx::CellRange(tr("B3:B%1").arg(rawDataCol.size()+3)) );
    scatterChartCol->addSeries(QXlsx::CellRange(tr("E3:E%1").arg(rawDataRow.size()+3)) );


    xlsx.saveAs(fn+ ".xlsx");

    //![1]
}

void MainWindow::on_pushButton_graph_clicked(bool checked)
{
    if(checked)
    {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(timerOut()));
        m_timer->start(60);
    }
    else
    {
        m_timer->stop();
        disconnect(m_timer, SIGNAL(timeout()), this, SLOT(timerOut()));
    }

}

void MainWindow::on_pushButton_saveImage_clicked()
{
    ui->graphicsView->saveImage();
}

void MainWindow::on_checkBox_lineProfile_clicked(bool checked)
{
    ui->graphicsView->setLineProfile(checked);
}

void MainWindow::on_checkBox_offset_clicked(bool checked)
{
    ui->graphicsView->setOffsetEnable(checked);

    if(checked)
    {
        connect(ui->spinBox_offset, SIGNAL(valueChanged(int)), ui->graphicsView, SLOT(onOffsetval(int)));
    }
    else
        disconnect(ui->spinBox_offset, SIGNAL(valueChanged(int)), ui->graphicsView, SLOT(onOffsetval(int)));


}

void MainWindow::on_pushButton_dimension_clicked()
{
    ui->graphicsView->newAddPoint(true);
}

void MainWindow::updateScale(float value)
{
    float l = ui->lineEdit_length->text().toFloat();
    float scale = l/value;
    ui->lineEdit_pixel->setText(QString::number(value));
    ui->lineEdit_scale->setText(QString::number(scale));


    QSettings setting("setting.ini", QSettings::IniFormat);

     setting.setValue("length", l);
     setting.setValue("pixel", value);
     setting.setValue("scale", scale);

    ui->graphicsView->onScale(scale);
}

void MainWindow::on_pushButton_clicked()
{
    ui->graphicsView->newAddPoint(true);
    ui->graphicsView->newCalibration(true);
}

void MainWindow::on_pushButton_clear_clicked()
{
    ui->graphicsView->clear();
}

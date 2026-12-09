#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidgetItem>
#include <QPushButton>
#include <QThread>
#include <QTimer>
#include <QMutex>
#include <QMutexLocker>
#include <QMessageBox>
#include <QSettings>
#include <QFileDialog>
#include <QTime>

#include "CCDCtrl.h"
#include "xlsxdocument.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
signals:

private slots:

    void timerOut();

    void on_pushButton_refresh_clicked();
    void on_pushButton_connectCamera_clicked(bool checked);
    void on_comboBox_ExposureTime_currentTextChanged(const QString &arg1);
    void on_comboBox_Balance_white_auto_currentTextChanged(const QString &arg1);
    void on_doubleSpinBox_AcquisionFrameRate_valueChanged(double arg1);
    void on_checkBox_AcquisionFrameRate_clicked(bool checked);
    void on_comboBox_ExposureTime_currentIndexChanged(const QString &arg1);
    void on_doubleSpinBox_ExposureTime_valueChanged(double arg1);
    void on_startGrab_clicked(bool checked);
    void on_doubleSpinBox_GainRaw_valueChanged(double arg1);
    void on_doubleSpinBox_Gamma_valueChanged(double arg1);
    void on_spinBox_Brighness_valueChanged(int arg1);
    void on_spinBox_Sharpness_valueChanged(int arg1);
    void on_checkBox_Sharpness_clicked(bool checked);
    void on_comboBox_Balance_white_auto_currentIndexChanged(const QString &arg1);
    void on_doubleSpinBox_RGain_valueChanged(double arg1);
    void on_doubleSpinBox_GGain_valueChanged(double arg1);
    void on_doubleSpinBox_BGain_valueChanged(double arg1);
    void on_spinBox_Vpt1_valueChanged(int arg1);
    void on_spinBox_Hpt1_valueChanged(int arg1);
    void on_spinBox_Vpt2_valueChanged(int arg1);
    void on_spinBox_Hpt2_valueChanged(int arg1);
    void on_pushButton_backGround_clicked();
    void on_pushButton_subtract_clicked(bool checked);
    void on_pushButton_export_clicked();
    void on_pushButton_graph_clicked(bool checked);
    void on_pushButton_saveImage_clicked();
    void on_checkBox_lineProfile_clicked(bool checked);
    void on_checkBox_offset_clicked(bool checked);

    void on_pushButton_dimension_clicked();
    void updateScale(float value);

    void on_pushButton_clicked();

    void on_pushButton_clear_clicked();

private:
    Ui::MainWindow *ui;
    CCCDCtrl *m_pCCDCtrl ;
    QThread *captureWorkThread;
    QMutex m_mtx;
    QTimer *m_timer;
    bool m_enablePlot;
    void updateListCamera();
    void updateCameraParameters();

    QVector<uchar> hdata;
    QVector<uchar> vdata;
    bool  m_firstH;
    bool m_firstV;

};

#endif // MAINWINDOW_H

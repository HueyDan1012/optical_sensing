#ifndef SCATTERCHART_H
#define SCATTERCHART_H

#include <QWidget>
#include <QChart>
#include <QChartView>
#include <QSplineSeries>
#include <QScatterSeries>
#include <QLegendMarker>
#include <QApplication>

QT_CHARTS_USE_NAMESPACE
class ScatterChart : public QChartView
{
    Q_OBJECT
public:
    explicit ScatterChart(QWidget *parent = 0);

    void updateData(QVector<uchar> data);

    QVector<uchar> m_data;

    std::vector<int> peak;

signals:

public slots:

private:


    QChart *m_chart;
    QSplineSeries* m_splineSeries;
    QScatterSeries* m_scatterSeries;
    bool m_first;

    void getCenterLine(QVector<uchar> data, QVector<int> &lineCenter);
    int detect_peak(
            const double*   data, /* the data */
            int             data_count, /* row count of data */
            int*            emi_peaks, /* emission peaks will be put here */
            int*            num_emi_peaks, /* number of emission peaks found */
            int             max_emi_peaks, /* maximum number of emission peaks */
            int*            absop_peaks, /* absorption peaks will be put here */
            int*            num_absop_peaks, /* number of absorption peaks found */
            int             max_absop_peaks, /* maximum number of absorption peaks
                                                        */
            double          delta, /* delta used for distinguishing peaks */
            int             emi_first /* should we search emission peak first of
                                                 absorption peak first? */
            );
};

#endif // SCATTERCHART_H

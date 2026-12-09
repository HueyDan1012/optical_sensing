#include "scatterchart.h"
#include "Util.h"
ScatterChart::ScatterChart(QWidget *parent) :QChartView(new QChart(), parent), m_first(true)
{
    m_chart = new QChart();

    this->setChart(m_chart);

}

void ScatterChart::updateData(QVector<uchar> data)
{


    if(data.empty() || data.size() <=0)
        return;



    // if(m_chart!=NULL)
    // delete m_chart;


    if(m_chart->series().size()>0)
        m_chart->removeAllSeries();

    m_splineSeries = new QSplineSeries();
    m_splineSeries->setName("Intensity");
    m_splineSeries->setColor(QColor::fromRgb(0, 0 , 255));

    m_scatterSeries = new QScatterSeries();
    m_scatterSeries->setColor(QColor::fromRgb(255, 0 , 0));
    m_scatterSeries->setName("Peaks");
    m_scatterSeries->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    m_scatterSeries->setMarkerSize(8);
    std::vector<float> dataFloat;
    m_data.clear();

    for (int i = 0; i < data.size(); ++i) {
        m_splineSeries->append(i, data[i]);
        dataFloat.push_back(data[i]);
        m_data.push_back(data[i]);
    }

    peak.clear();
    findPeaks(dataFloat, peak);
    if(!peak.empty() || peak.size() >0)
    {
        for (int i = 0; i < peak.size(); ++i) {
            if(peak[i] >0 && peak[i] < data.size() )
            {
                m_scatterSeries->append(peak[i], data[peak[i]]);
            }
        }
        m_chart->addSeries(m_scatterSeries);
    }

    m_chart->addSeries(m_splineSeries);

    m_chart->createDefaultAxes();
    m_chart->setDropShadowEnabled(true);
    m_chart->legend()->setVisible(false);
    m_chart->axisY()->setTitleText("Intensity");
    m_chart->axisY()->setRange(0, 255);

    m_chart->axisX()->setTitleText("Index");
    m_chart->axisX()->setRange(0, data.size());

    //    QChart *qc = this->chart(); // Récupération de l'ancien QChart
    //    if(qc!= NULL)
    //    delete qc; // Suppression de l'ancien QChart


    this->update();
    //QCoreApplication::processEvents();



    //    if(m_splineSeries!=NULL)
    //        delete m_splineSeries;

    //    if(m_scatterSeries != NULL)
    //        delete m_scatterSeries;
}

void ScatterChart::getCenterLine(QVector<uchar> data, QVector<int> &lineCenter)
{


    QVector<float> g, h;
    g.resize(data.size());
    h.resize(data.size());

    for (int i = 2; i < data.size() - 2; ++i) {
        g[i] = 1.0*data[i+2] + 8.0*data[i+1] -8.0*data[i-1] - 1.0*data[i-2];
        h[i] = -1.0*data[i+2] + 16.0*data[i+1] -30.0*data[i] +16.0*data[i-1]- 1.0*data[i-2];
    }

    lineCenter.clear();

    for (int i = 0; i < data.size()-1; ++i) {
        float fI = data[i];
        float gI = g[i];
        float gRight = g[i+1];

        float hI = h[i];
        if((fI>10) && (gI>=0.0) && (gRight <=0.0) && (gRight < gI) && (hI <-1.0))
        {
            float delta = gI/(gI -gRight);
            lineCenter.push_back(i+delta);
        }
    }
}


int ScatterChart::detect_peak(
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
        )
{
    int     i;
    double  mx;
    double  mn;
    int     mx_pos = 0;
    int     mn_pos = 0;
    int     is_detecting_emi = emi_first;


    mx = data[0];
    mn = data[0];

    *num_emi_peaks = 0;
    *num_absop_peaks = 0;

    for(i = 1; i < data_count; ++i)
    {
        if(data[i] > mx)
        {
            mx_pos = i;
            mx = data[i];
        }
        if(data[i] < mn)
        {
            mn_pos = i;
            mn = data[i];
        }

        if(is_detecting_emi &&
                data[i] < mx - delta)
        {
            if(*num_emi_peaks >= max_emi_peaks) /* not enough spaces */
                return 1;

            emi_peaks[*num_emi_peaks] = mx_pos;
            ++ (*num_emi_peaks);

            is_detecting_emi = 0;

            i = mx_pos - 1;

            mn = data[mx_pos];
            mn_pos = mx_pos;
        }
        else if((!is_detecting_emi) &&
                data[i] > mn + delta)
        {
            if(*num_absop_peaks >= max_absop_peaks)
                return 2;

            absop_peaks[*num_absop_peaks] = mn_pos;
            ++ (*num_absop_peaks);

            is_detecting_emi = 1;

            i = mn_pos - 1;

            mx = data[mn_pos];
            mx_pos = mn_pos;
        }
    }

    return 0;
}

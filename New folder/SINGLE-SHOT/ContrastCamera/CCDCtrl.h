// CCDCtrl.h : header file

#if !defined(AFX_CCDCTRL_H__768B1DBD_17E4_4036_8FBA_2782794F7948__INCLUDED_)
#define AFX_CCDCTRL_H__768B1DBD_17E4_4036_8FBA_2782794F7948__INCLUDED_

/////////////////////////////////////////////////////////////////////////////
// CCCTRL

#include <QObject>
#include <QThread>
#include <QTest>

#include "Camera.h"

#define  CAMERA_MAX_COUNT  4

#define  CCD_W 376
#define  CCD_H 240

#define  MAX_WIDTH  4096
#define  MAX_HEIGHT 2048

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
// Replace _NORMAL_BLOCK with _CLIENT_BLOCK if you want the
// allocations to be of _CLIENT_BLOCK type
#else
#define DBG_NEW new
#endif


void CALLBACK CCDCallBack1(unsigned char* lpParam, void* pUserData);

class  CCCDCtrl :public QObject
{	
    Q_OBJECT
public:

    int nIndex;

    int CCD_ID;
    int CCD_OK;

    BYTE mRGBBuf[MAX_WIDTH*MAX_HEIGHT];
    BYTE *mRGBBuf2 ;

    int Width;
    int Height;
    int ImageOK;
    int CCD_ADD;
    Camera m_camera;


    CCCDCtrl(QObject *parent = 0);

    ~CCCDCtrl();

    int SoftTrigger();
    int Init();
    int Exit();
    int GetImage(BYTE* buf);

    int StartCapture();

    int getExposure();
    int setExposure(int exposure);

    long m_triggerCnt;
    long m_recvPicCnt;

signals:
    void reciverFrame(QImage image);
    void finish();


public slots:
    void doWork(void);
    void StopCapture(void);

private:

    bool m_isStartCap;




};


#endif // !defined(AFX_CCDCTRL_H__768B1DBD_17E4_4036_8FBA_2782794F7948__INCLUDED_)

// CCDDemoDlg.cpp : implementation file
//

#include "CCDCtrl.h"
#include "Camera.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CCCDCtrl::CCCDCtrl(QObject *parent): QObject(parent)
{
    CCD_ADD=0;

    nIndex=0;

    ImageOK=0;

    Width = 0;
    Height = 0;

    CCD_OK=0;
    m_triggerCnt = 0;
    m_recvPicCnt = 0;

    mRGBBuf2 = NULL;
    m_isStartCap = false;
}

CCCDCtrl::~CCCDCtrl()
{
    if(mRGBBuf2 != NULL)
    {
        delete[] mRGBBuf2;
        mRGBBuf2 = NULL;
    }
}

int CCCDCtrl::SoftTrigger()
{
    if(CCD_OK)
    {

        bool rtn = m_camera.TriggerSoft();
        if(rtn)
        {
            m_triggerCnt++;
        }
        return rtn;
    }

    return false;
}


int CCCDCtrl::Init()
{
    bool isSuccess = m_camera.OpenCamera(nIndex);


    if(isSuccess)
    {
        CCD_OK=1;
        STREAM_PROC proc = (STREAM_PROC)CCDCallBack1;
        m_camera.SetStreamHook(proc, (void*)this);
        Width = m_camera.GetWidth();
        Height = m_camera.GetHeight();
    }

    return (int)isSuccess;
}

int CCCDCtrl::StartCapture()
{
    if(CCD_OK)
    {
        m_triggerCnt = 0;
        m_recvPicCnt = 0;

        m_isStartCap =m_camera.StartCapture();
        return (int)m_isStartCap;
    }

    return 0;
}

void CCCDCtrl::StopCapture()
{
    bool bRet = true;
    bRet = m_camera.StopCapture();
    if (mRGBBuf2)
    {
        delete[] mRGBBuf2;
        mRGBBuf2 = NULL;
    }

    m_isStartCap = false;

    return ;
}

int CCCDCtrl::Exit()
{
    if(CCD_OK)
    {
        m_camera.CloseCamera();
    }

    emit finish();

    CCD_OK = 0;
    return(1) ;
}

int CCCDCtrl::GetImage(BYTE* buf)  //copy image from the CCD buffer
{	
    //´Ó CCD »ñÈ¡Í¼Ïñ
    int i=0;

    if(CCD_OK == 0)
    {
        return 0;
    }

    if((Width !=0) && (Height !=0))
    {
        if (mRGBBuf2 == NULL)
        {
            return 0;
        }
        memcpy(buf, mRGBBuf2, m_camera.GetImageSize());
    }

    return 1;
}

int CCCDCtrl::getExposure()
{
    return m_camera.GetShutter();
}

int CCCDCtrl::setExposure(int exposure)
{
    return m_camera.SetShutter(exposure);
}

void CCCDCtrl::doWork()
{
    // start grabbing thread

    uint32_t ret = -1;
    m_isStartCap = true;

    while(m_isStartCap)
    {
        QTest::qSleep(10);

        if (!this->ImageOK)
        {
            continue;
        }

        if (0 == strcmp(m_camera.GetPixelFormat().c_str(), "Mono8"))
        {
            uint8_t *pImageBuf = NULL;
            uint64_t imageBufferSize = m_camera.GetImageSize();

            pImageBuf = (uint8_t *)malloc(imageBufferSize);

            if (!GetImage(pImageBuf))
            {
                free(pImageBuf);

                return;
            }

            QImage image( reinterpret_cast<uchar *>(pImageBuf), this->Width, this->Height,  this->Width *sizeof(uchar  )
                          , QImage::Format_Grayscale8);
            emit reciverFrame(image.copy());

            free(pImageBuf);

        }
        else
        {
            uint8_t *pRGBbuffer = NULL;
            uint64_t nRgbBufferSize = 0;
            nRgbBufferSize = this->Width * this->Height * 3;

            pRGBbuffer = (uint8_t *)malloc(nRgbBufferSize);

            //pCCDCtrl->GetImage(ImageBuf);
            if (!m_camera.ImageConvert(pRGBbuffer))
            {
                free(pRGBbuffer);
                continue;
            }

            QImage image( reinterpret_cast<uchar *>(pRGBbuffer), this->Width, this->Height,  this->Width * 3*sizeof(uchar  )
                          , QImage::Format_RGB888);
            emit reciverFrame(image.copy().convertToFormat(QImage::Format_Grayscale8));

            free(pRGBbuffer);
        }

        QCoreApplication::processEvents();
    }
   // emit finish();
}

void CALLBACK CCDCallBack1(unsigned char* lpParam, void* lpUser)
{
    BYTE *pDataBuffer = (BYTE*)lpParam;
    CCCDCtrl *ccd = (CCCDCtrl*)lpUser;
    if (ccd->mRGBBuf2 == NULL)
    {
        // ccd->mRGBBuf2 = new BYTE[ccd->m_camera.GetImageSize()];
        ccd->mRGBBuf2 = (BYTE*)malloc(ccd->m_camera.GetImageSize());

    }
    memcpy(ccd->mRGBBuf2, pDataBuffer, ccd->m_camera.GetImageSize());
    (ccd->m_recvPicCnt)++;
    ccd->ImageOK=1;
}

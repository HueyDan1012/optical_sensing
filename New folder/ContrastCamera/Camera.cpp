#include <process.h>
#include "Camera.h"
#include <stdlib.h>
#include <Winsock2.h>
#include <process.h>
#include <stdio.h>
#include <vector>
#include <time.h>       /* time */

//#pragma comment (lib, "ws2_32")
//#pragma comment (lib,"Lib/win32/MVSDKmd.lib")
//#pragma comment (lib,"Lib/win32/ImageConvert.lib")

// static 变量的定义
std::vector<GENICAM_Camera *>  Camera::m_pCameraList;

Camera::Camera()
    : m_workModeCur(CONMODE)
    , m_waitingTime(200)
{
    srand((int)time(0));

    m_pCamera = NULL;
    m_pCameraList.clear();
    m_pStreamSource = NULL;
    m_pAcquisitionCtrl = NULL;
    m_pImageFormatControl = NULL;
    m_pAnalogControl = NULL;
    m_pISPControl = NULL;
    m_pUserSetCtrlPtr = NULL;
    m_pBuff = NULL;
    m_bConnectFlg   = false;
    m_pUserPtr = NULL;
    m_pStreamProc = NULL;

    InitializeCriticalSection(&m_buffCs);
}

Camera::~Camera()
{
    CloseCamera();
    DeleteCriticalSection(&m_buffCs);
}

int Camera::detectCamera()
{
    // discover camera

    m_cameraID.clear();

    int32_t ret;

    ret = GENICAM_getSystemInstance(&m_pSystem);
    if (-1 == ret)
    {
        printf("pSystem is null.\r\n");
        getchar();
        return -1;
    }

    uint32_t m_cameraCnt = 0;

    GENICAM_Camera *m_pCameraList = NULL;

    ret = m_pSystem->discovery(m_pSystem, &m_pCameraList, &m_cameraCnt, typeAll);
    if (-1 == ret)
    {
        printf("discovery device fail.\r\n");
        getchar();
        return -1;
    }

    if(m_cameraCnt < 1)
    {
        printf("no camera\r\n");
        getchar();
        return -1;
    }

    // print camera info (key, vendor name, model, serial number)
    // 打印相机基本信息（key, 制造商信息, 型号, 序列号）
    for (uint32_t i = 0; i < m_cameraCnt; i++)
    {
        m_pCamera = &m_pCameraList[i];
        CAMERAID cameraID;
        cameraID.pCamera = &m_pCameraList[i];
        cameraID.Key = m_pCamera->getKey(m_pCamera);
        cameraID.Vendor = m_pCamera->getVendorName(m_pCamera);
        cameraID.ModelName = m_pCamera->getModelName(m_pCamera);
        cameraID.SerialNumber = m_pCamera->getSerialNumber(m_pCamera);

        m_cameraID.push_back(cameraID);
    }

    return 0;
}

/* 发现相机 */
int Camera::EnumCameras()
{
    GENICAM_System  *pSystem;
    GENICAM_Camera  *pCameraList;
    uint32_t        nCameraCnt;

    // 检测通过网卡连接的在线相机
    m_pCameraList.clear();
    GENICAM_getSystemInstance(&pSystem);

    uint32_t nRet = pSystem->discovery(pSystem, &pCameraList, &nCameraCnt, typeAll);
    if (0 != nRet)
    {
        TRACE("发现相机失败.\n");
        pSystem->release(pSystem);
        pCameraList->release(pCameraList);
        pSystem = NULL;
        pCameraList = NULL;
        return -1;
    }

    for (size_t i = 0; i < nCameraCnt; i++)
    {
        m_pCameraList.push_back(&pCameraList[i]);
    }

    pSystem->release(pSystem);
    pCameraList->release(pCameraList);
    pSystem = NULL;
    pCameraList = NULL;
    return m_pCameraList.size();
}

bool Camera::OpenCamera(CamPara& Para)
{
    bool bRet = false;
    if (m_bConnectFlg)
    {
        TRACE("相机已处于连接状态.\n");
        return bRet;
    }

    m_camPara = Para;

    if (-1 != m_camPara.DeviceID)
    {
        /* 检测通过网卡连接的在线相机 */
        if (m_pCameraList.empty())
        {
            EnumCameras();
        }
        
        /* 如果指定的DeviceID超过已检测到的相机数量， 表示未找到该编号的相机 */
        if ((size_t)m_camPara.DeviceID >= m_pCameraList.size())
        {
            return bRet;
        }

        /* 通过DeviceID找到相机对象 */
        m_pCamera = m_pCameraList[m_camPara.DeviceID];

        /* 若为Gige相机，连接前自动修改该相机IP为所连接网卡同网段IP */
        if (typeGige == m_pCamera->getInterfaceType(m_pCamera))
        {
            //            if (!IpAutoConfig())
            //            {
            //                TRACE("相机IP自动配置失败。\n");
            //                return bRet;
            //            }
        }

        /* 连接设备 */
        if (!m_pCamera->connect(m_pCamera, accessPermissionControl))
        {
            TRACE("打开相机失败。\n");
            return bRet;
        }

        /* 创建属性访问类 */
        GENICAM_StreamSourceInfo stStreamSourceInfo;
        stStreamSourceInfo.channelId = 0;
        stStreamSourceInfo.pCamera = m_pCamera;
        GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);

        GENICAM_AcquisitionControlInfo acquisitionControlInfo = { 0 };
        acquisitionControlInfo.pCamera = m_pCamera;
        GENICAM_createAcquisitionControl(&acquisitionControlInfo, &m_pAcquisitionCtrl);

        GENICAM_ImageFormatControlInfo imageFormatControlInfo = { 0 };
        imageFormatControlInfo.pCamera = m_pCamera;
        GENICAM_createImageFormatControl(&imageFormatControlInfo, &m_pImageFormatControl);

        GENICAM_AnalogControlInfo analogControlInfo = { 0 };
        analogControlInfo.pCamera = m_pCamera;
        GENICAM_createAnalogControl(&analogControlInfo, &m_pAnalogControl);

        GENICAM_ISPControlInfo ispControlInfo = { 0 };
        ispControlInfo.pCamera = m_pCamera;
        GENICAM_createISPControl(&ispControlInfo, &m_pISPControl);

        GENICAM_UserSetControlInfo userSetControlInfo = { 0 };
        userSetControlInfo.pCamera = m_pCamera;
        GENICAM_createUserSetControl(&userSetControlInfo, &m_pUserSetCtrlPtr);

        // 置已连接标志
        m_bConnectFlg = true;

        bRet = true;
    }

    return bRet;
}


bool Camera::OpenCamera(int nDeviceID)
{
    bool bRet = false;
    if(m_bConnectFlg)
    {
        TRACE("相机已处于连接状态.\n");
        return bRet;
    }

    m_camPara.DeviceID = nDeviceID;
    if(m_camPara.DeviceID != -1)
    {
        /* 检测连接的在线相机 */
        if(m_pCameraList.empty())
        {
            EnumCameras();
        }
        
        /* 如果指定的DeviceID超过已检测到的相机数量，表示未找到该编号的相机 */
        if ((size_t)m_camPara.DeviceID >= m_pCameraList.size())
        {
            TRACE("未检测到足够数量相机，当前相机总数%d，指定DeviceID=%d", m_pCameraList.size(), m_camPara.DeviceID);
            return bRet;
        }

        /* 通过DeviceID找到相机对象 */
        m_pCamera = m_pCameraList[m_camPara.DeviceID];

        /* 连接前自动修改该相机IP为所连接网卡同网段IP */
        if (typeGige == m_pCamera->getInterfaceType(m_pCamera))
        {
            //            if (!IpAutoConfig())
            //            {
            //                TRACE("相机%d[%s] IP自动配置失败", m_camPara.DeviceID, m_pCamera->getName(m_pCamera));
            //                return bRet;
            //            }
        }

        /* 连接设备 */
        uint32_t nRet = m_pCamera->connect(m_pCamera, accessPermissionControl);
        if (nRet != 0)
        {
            TRACE("打开相机%d [%s]失败\n", m_camPara.DeviceID, m_pCamera->getKey(m_pCamera));
            return bRet;
        }

        /* 创建属性访问类 */
        GENICAM_StreamSourceInfo stStreamSourceInfo;
        stStreamSourceInfo.channelId = 0;
        stStreamSourceInfo.pCamera = m_pCamera;
        GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);

        GENICAM_AcquisitionControlInfo acquisitionControlInfo = { 0 };
        acquisitionControlInfo.pCamera = m_pCamera;
        GENICAM_createAcquisitionControl(&acquisitionControlInfo, &m_pAcquisitionCtrl);

        GENICAM_ImageFormatControlInfo imageFormatControlInfo = { 0 };
        imageFormatControlInfo.pCamera = m_pCamera;
        GENICAM_createImageFormatControl(&imageFormatControlInfo, &m_pImageFormatControl);

        GENICAM_AnalogControlInfo analogControlInfo = { 0 };
        analogControlInfo.pCamera = m_pCamera;
        GENICAM_createAnalogControl(&analogControlInfo, &m_pAnalogControl);

        GENICAM_ISPControlInfo ispControlInfo = { 0 };
        ispControlInfo.pCamera = m_pCamera;
        GENICAM_createISPControl(&ispControlInfo, &m_pISPControl);

        GENICAM_UserSetControlInfo userSetControlInfo = { 0 };
        userSetControlInfo.pCamera = m_pCamera;
        GENICAM_createUserSetControl(&userSetControlInfo, &m_pUserSetCtrlPtr);

        m_bConnectFlg = true;

        /* 根据当前相机型号，调整分辨率、曝光等参数 */
        m_camPara.Width = GetWidth();
        m_camPara.Height = GetHeight();

        SetDefaultParam();

        bRet = true;
    }
    return bRet;
}

/* 打开相机 */
bool Camera::OpenCamera(const char *pCamKey)
{
    bool bRet = false;
    if (m_bConnectFlg)
    {
        TRACE("相机已处于连接状态\n");
        return bRet;
    }

    if ((NULL != pCamKey) && (pCamKey[0] != '\0'))
    {
        /* 检测通过网卡连接的在线相机 */
        if (m_pCameraList.empty())
        {
            EnumCameras();
        }

        const char *serialNumber;
        for (int i = 0; i < m_pCameraList.size(); i++)
        {
            /* 获取相机唯一标示 */
            serialNumber = m_pCameraList[i]->getSerialNumber(m_pCameraList[i]);
            if (*serialNumber == *pCamKey)
            {
                m_camPara.DeviceID = i;
                m_pCamera = m_pCameraList[i];
                break;
            }
        }

        if (NULL == m_pCamera)
        {
            TRACE("打开指定相机失败\n");
            return bRet;
        }

        /* 连接前自动修改该相机IP为所连接网卡同网段IP */
        if (typeGige == m_pCamera->getInterfaceType(m_pCamera))
        {
            //            if (!IpAutoConfig())
            //            {
            //                TRACE("相机%d[%s] IP自动配置失败", m_camPara.DeviceID, m_pCamera->getName(m_pCamera));
            //                return bRet;
            //            }
        }

        /* 连接设备 */
        if (m_pCamera->connect(m_pCamera, accessPermissionControl) != 0)
        {
            TRACE("打开相机%d [%s]失败\n", m_camPara.DeviceID, m_pCamera->getKey(m_pCamera));
            return bRet;
        }

        /* 创建属性访问类 */
        GENICAM_StreamSourceInfo stStreamSourceInfo;
        stStreamSourceInfo.channelId = 0;
        stStreamSourceInfo.pCamera = m_pCamera;
        GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);

        GENICAM_AcquisitionControlInfo acquisitionControlInfo = { 0 };
        acquisitionControlInfo.pCamera = m_pCamera;
        GENICAM_createAcquisitionControl(&acquisitionControlInfo, &m_pAcquisitionCtrl);

        GENICAM_ImageFormatControlInfo imageFormatControlInfo = { 0 };
        imageFormatControlInfo.pCamera = m_pCamera;
        GENICAM_createImageFormatControl(&imageFormatControlInfo, &m_pImageFormatControl);

        GENICAM_AnalogControlInfo analogControlInfo = { 0 };
        analogControlInfo.pCamera = m_pCamera;
        GENICAM_createAnalogControl(&analogControlInfo, &m_pAnalogControl);

        GENICAM_ISPControlInfo ispControlInfo = { 0 };
        ispControlInfo.pCamera = m_pCamera;
        GENICAM_createISPControl(&ispControlInfo, &m_pISPControl);

        GENICAM_UserSetControlInfo userSetControlInfo = { 0 };
        userSetControlInfo.pCamera = m_pCamera;
        GENICAM_createUserSetControl(&userSetControlInfo, &m_pUserSetCtrlPtr);

        m_bConnectFlg = true;

        /* 根据当前相机型号，调整分辨率、曝光等参数 */
        m_camPara.Width = GetWidth();
        m_camPara.Height = GetHeight();

        SetDefaultParam();
        bRet = true;
    }

    return bRet;
}

bool Camera::OpenCamera(std::string strIPAddress)
{
    if (strIPAddress.empty())
    {
        return false;
    }

    bool bRet = false;
    if (m_bConnectFlg)
    {
        return bRet;
    }

    /* 检测通过网卡连接的在线相机 */
    if (m_pCameraList.empty())
    {
        EnumCameras();
    }

    // 查找用户指定的IP地址
    int i = 0;
    for (; i < m_pCameraList.size(); i++)
    {
        GENICAM_GigECamera *pGigeCamera;
        GENICAM_GigECameraInfo gigeCameraInfo = { 0 };
        gigeCameraInfo.pCamera = m_pCameraList[i];
        GENICAM_createGigECamera(&gigeCameraInfo, &pGigeCamera);

        if (NULL == pGigeCamera)
        {
            pGigeCamera->release(pGigeCamera);
            pGigeCamera = NULL;
            continue;
        }

        const char* ip = pGigeCamera->getIpAddress(pGigeCamera);
        if (0 == strcmp(strIPAddress.c_str(), pGigeCamera->getIpAddress(pGigeCamera)))
        {
            m_camPara.DeviceID = i;
            m_pCamera = m_pCameraList[i];
            break;
        }
    }

    if (i == m_pCameraList.size())
    {
        return false;
    }

    /* 连接设备 */
    if (m_pCamera->connect(m_pCamera, accessPermissionControl) != 0)
    {
        TRACE("打开相机%d [%s]失败\n", m_camPara.DeviceID, m_pCamera->getKey(m_pCamera));
        return bRet;
    }

    /* 创建属性访问类 */
    GENICAM_StreamSourceInfo stStreamSourceInfo;
    stStreamSourceInfo.channelId = 0;
    stStreamSourceInfo.pCamera = m_pCamera;
    GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);

    GENICAM_AcquisitionControlInfo acquisitionControlInfo = { 0 };
    acquisitionControlInfo.pCamera = m_pCamera;
    GENICAM_createAcquisitionControl(&acquisitionControlInfo, &m_pAcquisitionCtrl);

    GENICAM_ImageFormatControlInfo imageFormatControlInfo = { 0 };
    imageFormatControlInfo.pCamera = m_pCamera;
    GENICAM_createImageFormatControl(&imageFormatControlInfo, &m_pImageFormatControl);

    GENICAM_AnalogControlInfo analogControlInfo = { 0 };
    analogControlInfo.pCamera = m_pCamera;
    GENICAM_createAnalogControl(&analogControlInfo, &m_pAnalogControl);

    GENICAM_ISPControlInfo ispControlInfo = { 0 };
    ispControlInfo.pCamera = m_pCamera;
    GENICAM_createISPControl(&ispControlInfo, &m_pISPControl);

    GENICAM_UserSetControlInfo userSetControlInfo = { 0 };
    userSetControlInfo.pCamera = m_pCamera;
    GENICAM_createUserSetControl(&userSetControlInfo, &m_pUserSetCtrlPtr);

    m_bConnectFlg = true;

    /* 根据当前相机型号，调整分辨率、曝光等参数 */
    m_camPara.Width = GetWidth();
    m_camPara.Height = GetHeight();

    SetDefaultParam();
    bRet = true;

    return bRet;
}


int Camera::GetDeviceID()
{
    return m_camPara.DeviceID;
}

/* 关闭相机 */
bool Camera::CloseCamera()
{
    if (NULL != m_pStreamSource)
    {
        if (0 == m_pStreamSource->isGrabbing(m_pStreamSource))
        {
            m_pStreamSource->stopGrabbing(m_pStreamSource);
        }
        m_pStreamSource->release(m_pStreamSource);
        m_pStreamSource = NULL;

        if (m_pBuff != NULL)
        {
            delete m_pBuff;
            m_pBuff = NULL;
        }
    }

    if (NULL != m_pImageFormatControl)
    {
        m_pImageFormatControl->release(m_pImageFormatControl);
        m_pImageFormatControl = NULL;
    }

    if (NULL != m_pAnalogControl)
    {
        m_pAnalogControl->release(m_pAnalogControl);
        m_pAnalogControl = NULL;
    }

    if (NULL != m_pISPControl)
    {
        m_pISPControl->release(m_pISPControl);
        m_pISPControl = NULL;
    }

    if (NULL != m_pAcquisitionCtrl)
    {
        m_pAcquisitionCtrl->release(m_pAcquisitionCtrl);
        m_pAcquisitionCtrl = NULL;
    }

    if (NULL != m_pUserSetCtrlPtr)
    {
        m_pUserSetCtrlPtr->release(m_pUserSetCtrlPtr);
        m_pUserSetCtrlPtr = NULL;
    }

    if (NULL != m_pCamera)
    {
        m_bConnectFlg = false;
        m_pCamera->disConnect(m_pCamera);
        m_pCamera->release(m_pCamera);
        m_pCamera = NULL;
    }

    return true;
}

/* 设置部分相机参数 */
bool Camera::SetCamPropertys(CamPara& Para)
{
    if ((NULL == m_pCamera) || (!IsConnected()))
    {
        return false;
    }

    SetHeight(Para.Height);
    SetWidth(Para.Width);
    SetOffsetX(Para.OffsetX);
    SetOffsetX(Para.OffsetY);
    SetBrightness(Para.Brightness);
    SetShutter(Para.Shutter);
    SetGain(Para.Gain);
    SetContrast(Para.Contrast);
    SetWorkMode(Para.WorkMode);
    SetTriggerSource(Para.TrigSource);

    return true;
}

bool Camera::SetSharpness(int nValue)
{
    if ((NULL == m_pCamera) || (nValue < 0))
    {
        return false;
    }
    GENICAM_IntNode intNode = m_pISPControl->sharpness(m_pISPControl);
    if (0 == intNode.setValue(&intNode, (int64_t)nValue)) // 亮度1-100
    {
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}

bool Camera::SetSharpnessEnable(bool enable)
{
    if ((NULL == m_pCamera) )
    {
        return false;
    }
    GENICAM_EnumNode enumNode = m_pISPControl->sharpnessEnable(m_pISPControl);
    if(enable)
    {

        if (0 == enumNode.setValueBySymbol(&enumNode, "On")) // 亮度1-100
        {
            enumNode.release(&enumNode);
            return true;
        }
        else
        {
            enumNode.release(&enumNode);
            return false;
        }
    }
    else
    {
        if (0 == enumNode.setValueBySymbol(&enumNode, "Off")) // 亮度1-100
        {
            enumNode.release(&enumNode);
            return true;
        }
        else
        {
            enumNode.release(&enumNode);
            return false;
        }
    }
}

/* 获取部分相机参数 */
bool Camera::GetCamPropertys(CamPara &Para)
{
    if((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    Para.DeviceID = GetDeviceID();
    Para.Brightness = GetBrightness();
    Para.Contrast = GetContrast();
    Para.Gain = GetGain();
    Para.Shutter = GetShutter();
    Para.Height = GetHeight();
    Para.Width = GetWidth();
    Para.WorkMode = GetWorkMode();
    Para.TrigSource = GetTriggerSource();
    return true;
}

bool Camera::SetWBAuto(const char *pStrMode)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg) || (NULL == pStrMode))
    {
        return false;
    }

    GENICAM_EnumNode enuNode = m_pAnalogControl->balanceWhiteAuto(m_pAnalogControl);
    if (0 == enuNode.setValueBySymbol(&enuNode, pStrMode))
    {
        enuNode.release(&enuNode);
        return true;
    }
    else
    {
        enuNode.release(&enuNode);
        return false;
    }
}

bool Camera::SetWB(double fVal, const char *pStrColor)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg) || (NULL == pStrColor))
    {
        return false;
    }

    if ((fVal < WHITE_BALANCE_VALUE_MIN) || (fVal > WHITE_BALANCE_VALUE_MAX))
    {
        TRACE("SetWB : parameter Value is invalid.");
        return false;
    }

    GENICAM_EnumNode enuNode = m_pAnalogControl->balanceRatioSelector(m_pAnalogControl);
    if (0 != enuNode.setValueBySymbol(&enuNode, pStrColor))
    {
        enuNode.release(&enuNode);
        return false;
    }
    enuNode.release(&enuNode);

    GENICAM_DoubleNode doubleNode = m_pAnalogControl->balanceRatio(m_pAnalogControl);
    if (0 != doubleNode.setValue(&doubleNode, fVal))
    {
        doubleNode.release(&doubleNode);
        return false;
    }

    doubleNode.release(&doubleNode);
    return true;
}

std::string Camera::GetWBSelector(const char* color)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return "";
    }
    char  strSelector[32] = { '1' };
    strSelector[31] = '\0';
    uint32_t strCnt = 32;

    GENICAM_EnumNode enuNode = m_pAnalogControl->balanceRatioSelector(m_pAnalogControl);

    if (0 != enuNode.setValueBySymbol(&enuNode, color))
    {
        enuNode.release(&enuNode);
        return false;
    }

    if (0 != enuNode.getValueSymbol(&enuNode, strSelector, &strCnt))
    {
        enuNode.release(&enuNode);
        return "";
    }
    else
    {
        enuNode.release(&enuNode);
        return strSelector;
    }
}

std::string Camera::GetWBMode()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return "";
    }
    char  strMode[32] = { '1' };
    strMode[31] = '\0';
    uint32_t strCnt = 32;

    GENICAM_EnumNode enuNode = m_pAnalogControl->balanceWhiteAuto(m_pAnalogControl);
    
    if (0 != enuNode.getValueSymbol(&enuNode, strMode, &strCnt))
    {
        enuNode.release(&enuNode);
        return "";
    }
    else
    {
        enuNode.release(&enuNode);
        return strMode;
    }
}

double Camera::GetWBVal()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    // 每隔500ms获取一次白平衡状态，如果正在进行白平衡运算，则会一直等待，直至运算完成
    // 超时时间为5s
    int nTimerCnt = 10;
    while ((0 != strcmp(GetWBMode().c_str(), "Off")) && nTimerCnt > 0)
    {
        Sleep(500);
        nTimerCnt--;
    }

    if ((nTimerCnt == 0) && (0 != strcmp(GetWBMode().c_str(), "Off")))
    {
        // 仍处在白平衡运算中
        TRACE("still in BalanceWhite process.\n");
        return -1;
    }

    double fVal;
    GENICAM_DoubleNode doubleNode = m_pAnalogControl->balanceRatio(m_pAnalogControl);
    if (0 != doubleNode.getValue(&doubleNode, &fVal))
    {
        doubleNode.release(&doubleNode);
        TRACE("BalanceWhite getValue fail.\n");
        return -1;
    }
    else
    {
        doubleNode.release(&doubleNode);
        return fVal;
    }
}

WORKMODE Camera::GetWorkMode()
{
    int Ret = false;
    if((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return UNKNOW_MODE;
    }

    char trigModeStr[20];
    uint32_t strCnt = 0;
    GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerMode(m_pAcquisitionCtrl);
    if (enumNode.isValid(&enumNode) == 0)
    {
        enumNode.getValueSymbol(&enumNode, trigModeStr, &strCnt);
    }

    if (TRIGMODE_ON_STR == trigModeStr)
    {
        m_workModeCur = TRIGMODE;
    }
    else
    {
        m_workModeCur = CONMODE;
    }
    enumNode.release(&enumNode);
    return m_workModeCur;
}

/* 获取触发源TriggerSource */
TRIGSOURCE Camera::GetTriggerSource()
{
    TRIGSOURCE trigSrc = UNKNOW_SRC;
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return trigSrc;
    }

    if (-1 != this->m_camPara.DeviceID)
    {
        char  trigSrcStr[32] = {'1'};
        trigSrcStr[31] = '\0';
        uint32_t strCnt = 32;

        GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerSource(m_pAcquisitionCtrl);
        if (enumNode.isValid(&enumNode) == 0)
        {
            enumNode.getValueSymbol(&enumNode, trigSrcStr, &strCnt);
            if (TRIGSRC_SOFT_STR == trigSrcStr)
            {
                trigSrc = TRIG_SOFT;
            }
            else if (TRIGSRC_LINE1_STR == trigSrcStr)
            {
                trigSrc = TRIG_LINE1;
            }
        }
        enumNode.release(&enumNode);
    }

    return trigSrc;
}

bool Camera::GetXReverse()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    uint32_t xRev;
    GENICAM_BoolNode boolNode = m_pImageFormatControl->reverseX(m_pImageFormatControl);
    if (0 == boolNode.getValue(&boolNode, &xRev))
    {
        if (1 == xRev)
        {
            boolNode.release(&boolNode);
            return true;
        }
        else
        {
            boolNode.release(&boolNode);
            return false;
        }
    }
    else
    {
        boolNode.release(&boolNode);
        return false;
    }
}

bool Camera::GetYReverse()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    uint32_t yRev;
    GENICAM_BoolNode boolNode = m_pImageFormatControl->reverseY(m_pImageFormatControl);
    if (0 == boolNode.getValue(&boolNode, &yRev))
    {
        if (1 == yRev)
        {
            boolNode.release(&boolNode);
            return true;
        }
        else
        {
            boolNode.release(&boolNode);
            return false;
        }
    }
    else
    {
        boolNode.release(&boolNode);
        return false;
    }
}

const char * Camera::GetSerialNumber()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    return m_pCamera->getSerialNumber(m_pCamera);
}

const char * Camera::GetVendorName()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    return m_pCamera->getVendorName(m_pCamera);
}

const char * Camera::GetModelName()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    return m_pCamera->getModelName(m_pCamera);
}

std::string Camera::GetPixelFormat()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return "";
    }

    char  strPixFmt[32] = { '1' };
    strPixFmt[31] = '\0';
    uint32_t strCnt = 32;

    GENICAM_EnumNode enumNode = m_pImageFormatControl->pixelFormat(m_pImageFormatControl);
    if (0 != enumNode.getValueSymbol(&enumNode, strPixFmt, &strCnt))
    {
        enumNode.release(&enumNode);
        return "";
    }
    enumNode.release(&enumNode);
    return strPixFmt;
}

uint64_t Camera::GetImageSize()
{
    return m_buffSize;
}

/* 开始抓图 */
bool Camera::StartCapture()
{
    if (NULL == m_pCamera)
    {
        return false;
    }

    if (NULL == m_pStreamSource)
    {
        GENICAM_StreamSourceInfo stStreamSourceInfo;
        stStreamSourceInfo.channelId = 0;
        stStreamSourceInfo.pCamera = m_pCamera;
        GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);
    }

    if (0 == m_pStreamSource->isGrabbing(m_pStreamSource))
    {
        TRACE("camera already Grabbing!\n");
        return false;
    }

    if (0 != m_pStreamSource->attachGrabbingEx(m_pStreamSource, Camera::onGetFrame, this))
    {
        TRACE("StartCapture : attachEx grabbing failed ! \n");
        return false;
    }

    uint32_t nRet = m_pStreamSource->startGrabbing(m_pStreamSource, 0, grabStrartegySequential);
    if (nRet != 0)
    {
        TRACE("start Grabbing failed\n");
        return false;
    }

    return true;
}

bool Camera::IsConnected()
{
    if (NULL == m_pCamera)
    {
        return false;
    }
    uint32_t nRet = m_pCamera->isConnected(m_pCamera);
    if (nRet == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* 停止拉流 */
bool Camera::StopCapture()
{
    if (m_pStreamSource)
    {
        m_pStreamSource->detachGrabbingEx(m_pStreamSource, Camera::onGetFrame, this);
        m_pStreamSource->stopGrabbing(m_pStreamSource);
        if (m_pBuff != NULL)
        {
            delete m_pBuff;
            m_pBuff = NULL;
        }
        return true;
    }
    else
    {
        TRACE("\n pStreamSource is NULL.\n");
        return false;
    }
}

void Camera::DeviceLinkNotify(const GENICAM_SConnectArg& conArg)
{
    if (offLine == conArg.m_event)
    {
        m_bConnectFlg = false;
        TRACE("DeviceLinkNotify: camera disconnected \n");

        union
        {
            unsigned(__stdcall *funcPtr)(void *);
            unsigned(__stdcall Camera::*memFuncPtr)();
        }uFunc;

        uFunc.memFuncPtr = &Camera::detectCameraThread;

        // 线程检测相机上线状态
        HANDLE hHandle = (HANDLE)_beginthreadex(NULL, 0, uFunc.funcPtr, this, 0, NULL);
        if (NULL == hHandle)
        {
            TRACE("create camera detection thread failed ! \n");
            return;
        }
    }
    else if (onLine == conArg.m_event)
    {
        TRACE("DeviceLinkNotify: camera online.\n");
    }
}

bool Camera::TryResumeConn()
{
    TRACE("try to reconnect the camera ! \n");

    // 连接前自动修改为网卡同网段IP
    //    if (typeGige == m_pCamera->getInterfaceType(m_pCamera))
    //    {
    //        IpAutoConfig();
    //    }

    if (0 != m_pCamera->connect(m_pCamera, accessPermissionControl))
    {
        TRACE("connect device failed! \n");
        return false;
    }

    TRACE("connect device success ! \n");

    /* 创建属性访问类 */
    GENICAM_StreamSourceInfo stStreamSourceInfo;
    stStreamSourceInfo.channelId = 0;
    stStreamSourceInfo.pCamera = m_pCamera;
    GENICAM_createStreamSource(&stStreamSourceInfo, &m_pStreamSource);

    GENICAM_AcquisitionControlInfo acquisitionControlInfo = { 0 };
    acquisitionControlInfo.pCamera = m_pCamera;
    GENICAM_createAcquisitionControl(&acquisitionControlInfo, &m_pAcquisitionCtrl);

    GENICAM_ImageFormatControlInfo imageFormatControlInfo = { 0 };
    imageFormatControlInfo.pCamera = m_pCamera;
    GENICAM_createImageFormatControl(&imageFormatControlInfo, &m_pImageFormatControl);

    GENICAM_AnalogControlInfo analogControlInfo = { 0 };
    analogControlInfo.pCamera = m_pCamera;
    GENICAM_createAnalogControl(&analogControlInfo, &m_pAnalogControl);

    GENICAM_ISPControlInfo ispControlInfo = { 0 };
    ispControlInfo.pCamera = m_pCamera;
    GENICAM_createISPControl(&ispControlInfo, &m_pISPControl);

    GENICAM_UserSetControlInfo userSetControlInfo = { 0 };
    userSetControlInfo.pCamera = m_pCamera;
    GENICAM_createUserSetControl(&userSetControlInfo, &m_pUserSetCtrlPtr);

    // 置已连接标志
    m_bConnectFlg = true;

    // 重连完成后，根据客户现场使用参数设置对应参数。
    SetDefaultParam();

#if 0
    SetXReverse(true);
    SetYReverse(true);
    SetContrast(50);
    SetBrightness(80);

    SetShutter(3000);
#endif

    // 恢复拉流状态
    return StartCapture();
}

unsigned __stdcall Camera::detectCameraThread()
{
    // 停流
    StopCapture();

    // 通过不断发现的方式去监测
    int nSize = 0;
    bool bRet = false;
    while (1)
    {
        nSize = EnumCameras();
        if (nSize)
        {
            for (int i = 0; i < nSize; i++)
            {
                m_pCamera = m_pCameraList[i];
                m_camPara.DeviceID = i;
                if (0 != m_pCamera->isConnected(m_pCamera))
                {
                    bRet = TryResumeConn();
                    if (true == bRet)
                    {
                        TRACE("TryResumeConn success!\n");
                        break;
                    }
                }
            }

            if (true == bRet)
            {
                break;
            }
        }

        // 每2s重新发现1次
        Sleep(2000);
    }

    return true;
}
/*
/* IP自动配置（同网卡网段） */
//bool Camera::IpAutoConfig()
//{
//    if (NULL == m_pCamera)
//    {
//        return false;
//    }

//    /* 获取设备所连接网卡IP submask */
//    GENICAM_GigEInterface *pGigeInterface;
//    GENICAM_GigEInterfaceInfo gigeInterfaceInfo = { 0 };
//    gigeInterfaceInfo.pCamera = m_pCamera;
//    GENICAM_createGigEInterface(&gigeInterfaceInfo, &pGigeInterface);
//    if (NULL == pGigeInterface)
//    {
//        return false;
//    }

//    unsigned long InterfaceIpValue = ntohl(inet_addr(pGigeInterface->getIpAddress(pGigeInterface)));
//    unsigned long InterfaceMaskValue = ntohl(inet_addr(pGigeInterface->getSubnetMask(pGigeInterface)));

//    /* 获取设备IP */
//    GENICAM_GigECamera *pGigeCamera;
//    GENICAM_GigECameraInfo gigeCameraInfo = { 0 };
//    gigeCameraInfo.pCamera = m_pCamera;
//    GENICAM_createGigECamera(&gigeCameraInfo, &pGigeCamera);

//    if (NULL == pGigeCamera)
//    {
//        pGigeInterface->release(pGigeInterface);
//        pGigeInterface = NULL;
//        return false;
//    }
//    unsigned long devIpValue = ntohl(inet_addr(pGigeCamera->getIpAddress(pGigeCamera)));

//    /* 检测相机与网卡是否在同网段 */
//    if ((InterfaceIpValue & InterfaceMaskValue) == (devIpValue & InterfaceMaskValue))
//    {
//        /* 已在同网段，不需要重新配置相机IP，认为成功 */
//        pGigeCamera->release(pGigeCamera);
//        pGigeInterface->release(pGigeInterface);
//        pGigeCamera = NULL;
//        pGigeInterface = NULL;
//        return true;
//    }

//    /* 取同网段随机IP（与网卡IP不同） */
//    unsigned char newIPStr[20] = {0};
//    unsigned long newIpValue = 0;
//    while (1)
//    {
//        unsigned long newIpValue = rand() % 254 + 1; // 1~254
//        if (newIpValue != (InterfaceIpValue & 0xff))
//        {
//            newIpValue = (InterfaceIpValue & 0xFFFFFF00) + newIpValue;

//            struct in_addr   stInAddr;
//            stInAddr.s_addr    = htonl(newIpValue);
//            memcpy(newIPStr, inet_ntoa(stInAddr), strlen(inet_ntoa(stInAddr)));

//            break;
//        }
//    }

//    if (pGigeCamera->forceIpAddress(pGigeCamera, (const char*)newIPStr, pGigeInterface->getSubnetMask(pGigeInterface), pGigeInterface->getGateway(pGigeInterface)) == 0)
//    {
//        pGigeCamera->release(pGigeCamera);
//        pGigeInterface->release(pGigeInterface);
//        pGigeCamera = NULL;
//        pGigeInterface = NULL;
//        return true;
//    }
//    else
//    {
//        pGigeCamera->release(pGigeCamera);
//        pGigeInterface->release(pGigeInterface);
//        pGigeCamera = NULL;
//        pGigeInterface = NULL;
//        return false;
//    }
//}

void Camera::SetFinish()
{
    SetEvent(m_trigFinish);
}

void Camera::ClrFinish()
{
    ResetEvent(m_trigFinish);
}

void Camera::onGetFrame(GENICAM_Frame* pFrame, void* pUser)
{
    Camera *camera = (Camera *)pUser;

    camera->m_buffSize = pFrame->getImageSize(pFrame);

    if (0 != pFrame->valid(pFrame))
    {
        TRACE("\n frame is invalid.\n");
        return;
    }

    EnterCriticalSection(&camera->m_buffCs);

    if (camera->m_pBuff == NULL)
    {
        camera->m_pBuff = new unsigned char[camera->m_buffSize];
    }

    memcpy(camera->m_pBuff, pFrame->getImage(pFrame), camera->m_buffSize);
    if (NULL != camera->m_pStreamProc)
    {
        camera->m_pStreamProc(camera->m_pBuff, camera->m_pUserPtr);
    }

    camera->m_ictOpenParam.dataSize = camera->m_buffSize;
    camera->m_ictOpenParam.height = pFrame->getImageHeight(pFrame);
    camera->m_ictOpenParam.width = pFrame->getImageWidth(pFrame);
    camera->m_ictOpenParam.paddingX = pFrame->getImagePaddingX(pFrame);
    camera->m_ictOpenParam.paddingY = pFrame->getImagePaddingY(pFrame);
    camera->m_ictOpenParam.pixelForamt = pFrame->getImagePixelFormat(pFrame);

    LeaveCriticalSection(&camera->m_buffCs);

    camera->SetFinish();

    //TRACE("onGetFrame:get one image ...%"PRIu64"\n", pFrame->getBlockId(pFrame));
    pFrame->release(pFrame);

}

/* 执行一次软出发命令TriggerSoftware */
bool Camera::TriggerSoft()
{
    /* 设备是否在线 */
    if (!IsConnected())
    {
        TRACE("\n********device isn't connected******\n");
        return false;
    }

    /* 设置触发模式 */
    if (TRIGMODE != m_workModeCur)
    {
        if (!SetWorkMode(TRIGMODE))
        {
            return false;
        }
    }

    /* 设置触发源 */
    if (TRIG_SOFT != GetTriggerSource())
    {
        if (!SetTriggerSource(TRIG_SOFT))
        {
            return false;
        }
    }

    /* 获取软触发属性（命令类属性），软触发 */
    GENICAM_CmdNode cmdNode = m_pAcquisitionCtrl->triggerSoftware(m_pAcquisitionCtrl);
    if (cmdNode.execute(&cmdNode) != 0)
    {
        TRACE("software trigger failed\n");
        cmdNode.release(&cmdNode);
        return false;
    }
    cmdNode.release(&cmdNode);
    return true;
}

bool Camera::WaitPicture(unsigned char *pbuff, int waitTime /*= 200*/)
{
    bool bRet = false;

    if (!m_bConnectFlg)
    {
        return bRet;
    }

    if (WaitForSingleObject(m_trigFinish, waitTime) == WAIT_OBJECT_0)
    {
        EnterCriticalSection(&m_buffCs);
        memcpy(pbuff, m_pBuff, m_buffSize);
        LeaveCriticalSection(&m_buffCs);
        ResetEvent(m_trigFinish);
        bRet = true;
    }

    return bRet;
}

bool Camera::SetStreamHook(STREAM_PROC proc, void *pObj)
{
    if (NULL != m_pStreamProc)
    {
        return false;
    }

    m_pStreamProc = proc;
    m_pUserPtr = pObj;
    return true;
}

bool Camera::ImageConvert(unsigned char* pDstData)
{
    if ((m_pBuff == NULL) || (pDstData == NULL))
    {
        return false;
    }
    EnterCriticalSection(&m_buffCs);
    if (m_ictOpenParam.dataSize == 0)
    {
        LeaveCriticalSection(&m_buffCs);
        return false;
    }
    //转换后数据的长度
    int nDataSize = 0;
    IMGCNV_EErr status = IMGCNV_ConvertToRGB24(m_pBuff, &m_ictOpenParam, pDstData, &nDataSize);

    LeaveCriticalSection(&m_buffCs);
    if (IMGCNV_SUCCESS != status)
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool Camera::SaveUserSet()
{
    if (NULL == m_pUserSetCtrlPtr)
    {
        return false;
    }

    // 设置User为UserSet1
    //bool bRet = m_userSetCtrlPtr->setCurrentUserSet(GenICam::IUserSetControl::userSet1);
    if(0 != m_pUserSetCtrlPtr->setCurrentUserSet(m_pUserSetCtrlPtr, userSet1))
    {
        TRACE("SaveUserSet : setCurrentUserSet failed！\n");
        return false;
    }

    // 保存用户设置的参数
    //bRet = m_userSetCtrlPtr->saveUserSet(GenICam::IUserSetControl::userSet1);
    if(0 != m_pUserSetCtrlPtr->saveUserSet(m_pUserSetCtrlPtr, userSet1))
    {
        TRACE("SaveUserSet : saveUserSet failed！\n");
        return false;
    }

    return true;
}

/* 设置图像宽度Width */
bool Camera::SetWidth(int nValue)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg) || (nValue < 0))
    {
        return false;
    }

    GENICAM_IntNode intNode = m_pImageFormatControl->width(m_pImageFormatControl);
    int32_t nRet = intNode.setValue(&intNode, nValue);
    if (0 == nRet)
    {
        m_camPara.Width = nValue;
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}

/* 设置图像高度Height */
bool Camera::SetHeight(int nValue)
{
    if ((NULL == m_pCamera) || (nValue < 0))
    {
        return false;
    }

    GENICAM_IntNode intNode = m_pImageFormatControl->height(m_pImageFormatControl);
    int32_t nRet = intNode.setValue(&intNode, nValue);
    if (0 == nRet)
    {
        m_camPara.Height = nValue;
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}

/* 设置水平偏移OffsetX */
bool Camera::SetOffsetX(int nValue)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg) || (nValue < 0))
    {
        return false;
    }

    GENICAM_IntNode intNode = m_pImageFormatControl->offsetX(m_pImageFormatControl);
    int32_t nRet = intNode.setValue(&intNode, nValue);
    if (0 == nRet)
    {
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}

/* 设置垂直偏移OffsetY */
bool Camera::SetOffsetY(int nValue)
{
    if ((NULL == m_pCamera) || (nValue < 0))
    {
        return false;
    }

    GENICAM_IntNode intNode = m_pImageFormatControl->offsetY(m_pImageFormatControl);
    int32_t nRet = intNode.setValue(&intNode, nValue);
    if (0 == nRet)
    {
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}


bool Camera::setAcquisionFrameRate(double dValue)
{
    if ((NULL == m_pCamera) || (dValue < 0))
    {
        return false;
    }

    GENICAM_DoubleNode doubleNode = m_pAcquisitionCtrl->acquisitionFrameRate(m_pAcquisitionCtrl);
    if(0 != doubleNode.setValue(&doubleNode, dValue))
    {
        doubleNode.release(&doubleNode);
        return false;
    }

    doubleNode.release(&doubleNode);
    return true;
}

double Camera::getAcquisionFrameRate()
{
    if((NULL == m_pCamera) || (!m_bConnectFlg))
        return -1;
    double dValue;
    GENICAM_DoubleNode doubleNode = m_pAcquisitionCtrl->acquisitionFrameRate(m_pAcquisitionCtrl);
    if(0 != doubleNode.getValue(&doubleNode, &dValue))
    {
        doubleNode.release(&doubleNode);
        return -1;
    }

    doubleNode.release(&doubleNode);
    return dValue;

}

bool Camera::setAcquiSionFrameRateEnable(bool enable)
{
    if((NULL == m_pCamera))
        return -1;
    GENICAM_BoolNode boolNode = m_pAcquisitionCtrl->acquisitionFrameRateEnable(m_pAcquisitionCtrl);

    if(0!= boolNode.setValue(&boolNode, enable))
    {
        boolNode.release(&boolNode);
        return false;
    }

    boolNode.release(&boolNode);
    return true;
}

bool Camera::getAcquiSionFrameRateEnable()
{
    if((NULL == m_pCamera) || (!m_bConnectFlg))
        return false;
    GENICAM_BoolNode boolNode = m_pAcquisitionCtrl->acquisitionFrameRateEnable(m_pAcquisitionCtrl);

    uint32_t xRev;
    if (0 == boolNode.getValue(&boolNode, &xRev))
    {
        if (1 == xRev)
        {
            boolNode.release(&boolNode);
            return true;
        }
        else
        {
            boolNode.release(&boolNode);
            return false;
        }
    }
    else
    {
        boolNode.release(&boolNode);
        return false;
    }
}


/* 设置增益GainRaw */
bool Camera::SetGain(double dValue)
{
    if ((NULL == m_pCamera) || (dValue < 0))
    {
        return false;
    }

    GENICAM_EnumNode enumNode = m_pAnalogControl->gainAuto(m_pAnalogControl);
    enumNode.setValueBySymbol(&enumNode, GAINAUTO_OFF_STR);
    enumNode.release(&enumNode);

    GENICAM_DoubleNode doubleNode = m_pAnalogControl->gainRaw(m_pAnalogControl);
    if (0 == doubleNode.setValue(&doubleNode, dValue))
    {
        doubleNode.release(&doubleNode);
        return true;
    }
    else
    {
        doubleNode.release(&doubleNode);
        return false;
    }
}

/* 设置亮度Brightness */
bool Camera::SetBrightness(int nValue)
{
    if ((NULL == m_pCamera) || (nValue < 0))
    {
        return false;
    }
    GENICAM_IntNode intNode = m_pISPControl->brightness(m_pISPControl);
    if (0 == intNode.setValue(&intNode, (int64_t)nValue)) // 亮度1-100
    {
        intNode.release(&intNode);
        return true;
    }
    else
    {
        intNode.release(&intNode);
        return false;
    }
}

/* 设置曝光时间ExposureTime */
bool Camera::SetShutter(double dValue)
{
    if ((NULL == m_pCamera) || (dValue < 0))
    {
        return false;
    }

    GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->exposureAuto(m_pAcquisitionCtrl);
    enumNode.setValueBySymbol(&enumNode, EXPOSUREAUTO_OFF_STR);
    enumNode.release(&enumNode);

    GENICAM_DoubleNode doubleNode = m_pAcquisitionCtrl->exposureTime(m_pAcquisitionCtrl);  // 曝光时间0-65534
    int32_t nRet = doubleNode.setValue(&doubleNode, dValue);
    if (nRet != 0)
    {
        TRACE("SetShutter:set shutter fail\n");
        doubleNode.release(&doubleNode);
        return false;
    }
    else
    {
        doubleNode.release(&doubleNode);
        return true;
    }
}

/* 设置对比度 */
bool Camera::SetContrast(int nValue)
{
    if ((NULL == m_pCamera) || (nValue < 0))
    {
        return false;
    }

    GENICAM_IntNode intNode = m_pISPControl->contrast(m_pISPControl);
    int32_t nRet = intNode.setValue(&intNode, (int64_t)nValue);    // 对比度1-100
    if (0 != nRet)
    {
        TRACE("SetContrast:set SetContrast fail\n");
        intNode.release(&intNode);
        return false;
    }
    else
    {
        intNode.release(&intNode);
        return true;
    }
}

bool Camera::SetXReverse(bool bReverseOrNot /*= false*/)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    GENICAM_BoolNode boolNode = m_pImageFormatControl->reverseX(m_pImageFormatControl);
    int32_t nRet = boolNode.setValue(&boolNode, bReverseOrNot);
    if (0 != nRet)
    {
        boolNode.release(&boolNode);
        return false;
    }
    else
    {
        boolNode.release(&boolNode);
        return true;
    }
}

bool Camera::SetYReverse(bool bReverseOrNot /*= false*/)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    GENICAM_BoolNode boolNode = m_pImageFormatControl->reverseY(m_pImageFormatControl);
    int32_t nRet = boolNode.setValue(&boolNode, bReverseOrNot);
    if (0 != nRet)
    {
        boolNode.release(&boolNode);
        return false;
    }
    else
    {
        boolNode.release(&boolNode);
        return true;
    }
}

/* 设置触发模式、连续拉流模式TriggerMode */
bool Camera::SetWorkMode(WORKMODE eMode)
{
    if ((NULL == m_pCamera) || (eMode < 0))
    {
        return false;
    }

    if (-1 != this->m_camPara.DeviceID)
    {
        if (CONMODE == eMode)
        {
            GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerMode(m_pAcquisitionCtrl);
            int32_t nRet = enumNode.setValueBySymbol(&enumNode, TRIGMODE_OFF_STR);        // 连续模式
            if (0 != nRet)
            {
                TRACE("\n SetWorkMode:set triggerMode  continue  fail\n");
                enumNode.release(&enumNode);
                return false;
            }
            enumNode.release(&enumNode);
        }
        else if (TRIGMODE == eMode)
        {
            GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerMode(m_pAcquisitionCtrl);
            int32_t nRet = enumNode.setValueBySymbol(&enumNode, "On");        // 触发模式
            if (0 != nRet)
            {
                TRACE("\n SetWorkMode:set triggerMode  trigger fail\n");
                enumNode.release(&enumNode);
                return false;
            }
            enumNode.release(&enumNode);
        }
    }
    m_workModeCur = eMode;
    return true;
}

/* 设置触发源TriggerSource */
bool Camera::SetTriggerSource(TRIGSOURCE eTrigSrc)
{
    int nRet;
    if ((NULL == m_pCamera) || (eTrigSrc < 0))
    {
        return false;
    }

    if (-1 != this->m_camPara.DeviceID)
    {
        if (TRIG_SOFT == eTrigSrc)
        {
            GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerSource(m_pAcquisitionCtrl);
            nRet = enumNode.setValueBySymbol(&enumNode, TRIGSRC_SOFT_STR);            // 触发源为软触发
            enumNode.release(&enumNode);
        }
        else if (TRIG_LINE1 == eTrigSrc)
        {
            GENICAM_EnumNode enumNode = m_pAcquisitionCtrl->triggerSource(m_pAcquisitionCtrl);
            nRet = enumNode.setValueBySymbol(&enumNode, TRIGSRC_LINE1_STR);        // 触发源为LINE触发（外触发）
            enumNode.release(&enumNode);
        }
    }

    if (nRet == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Camera::SetGamma(double dValue)
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return false;
    }

    GENICAM_DoubleNode doubleNode = m_pAnalogControl->gamma(m_pAnalogControl);
    int32_t nRet = doubleNode.setValue(&doubleNode, dValue);
    if (0 != nRet)
    {
        doubleNode.release(&doubleNode);
        return false;
    }
    else
    {
        doubleNode.release(&doubleNode);
        return true;
    }
}

bool Camera::SetPixelFormat(const char *strPixFmt)
{
    if ((NULL == m_pCamera) || (NULL == strPixFmt))
    {
        return false;
    }

    GENICAM_EnumNode enumNode = m_pImageFormatControl->pixelFormat(m_pImageFormatControl);
    if (0 != enumNode.setValueBySymbol(&enumNode, strPixFmt))
    {
        enumNode.release(&enumNode);
        return false;
    }
    enumNode.release(&enumNode);
    return true;
}

bool Camera::SetAOI(int nHeight, int nWidth)
{
    int oriHeight = GetWidth();
    if ((oriHeight == -1) || (oriHeight < nHeight))
    {
        return false;
    }

    int oriWidth = GetWidth();
    if ((oriWidth == -1) || (oriWidth < nWidth))
    {
        return false;
    }

    int offsetX = (oriWidth - nWidth) / 2;
    int offsetY = (oriHeight - nHeight) / 2;
    if (!SetOffsetX(offsetX))
    {
        return false;
    }

    if (!SetOffsetY(offsetY))
    {
        return false;
    }

    return true;
}

/* 获取图片宽度Width */
int Camera::GetWidth()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t tmpValue = 0;
    GENICAM_IntNode intNode = m_pImageFormatControl->width(m_pImageFormatControl);
    intNode.getValue(&intNode, &tmpValue);
    intNode.release(&intNode);
    return (int)tmpValue;
}

/* 获取图片高度Height */
int Camera::GetHeight()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t tmpValue;
    GENICAM_IntNode intNode = m_pImageFormatControl->height(m_pImageFormatControl);
    intNode.getValue(&intNode, &tmpValue);
    intNode.release(&intNode);
    return (int)tmpValue;
}

/* 获取X偏移量 */
int Camera::GetOffsetX()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t nValue;
    GENICAM_IntNode intNode = m_pImageFormatControl->offsetX(m_pImageFormatControl);
    intNode.getValue(&intNode, &nValue);
    intNode.release(&intNode);
    return (int)nValue;
}

/* 获取Y偏移量 */
int Camera::GetOffsetY()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t nValue;
    GENICAM_IntNode intNode = m_pImageFormatControl->offsetY(m_pImageFormatControl);
    intNode.getValue(&intNode, &nValue);
    intNode.release(&intNode);
    return (int)nValue;
}

/* 获取增益 */
double Camera::GetGain()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    double dValue;
    GENICAM_DoubleNode doubleNode = m_pAnalogControl->gainRaw(m_pAnalogControl);
    doubleNode.getValue(&doubleNode, &dValue);
    doubleNode.release(&doubleNode);
    return dValue;
}

/* 获取亮度 */
int Camera::GetBrightness()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t tmpValue;
    GENICAM_IntNode intNode = m_pISPControl->brightness(m_pISPControl);
    intNode.getValue(&intNode, &tmpValue);    // 亮度1-100
    intNode.release(&intNode);
    return (int)tmpValue;
}

double Camera::GetGamma()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    double dValue = 0;
    GENICAM_DoubleNode doubleNode = m_pAnalogControl->gamma(m_pAnalogControl);
    doubleNode.getValue(&doubleNode, &dValue);
    doubleNode.release(&doubleNode);
    return dValue;
}

int Camera::GetSharpness()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t iValue = 0;
    GENICAM_IntNode intNode = m_pISPControl->sharpness(m_pISPControl);
    intNode.getValue(&intNode, &iValue);
    intNode.release(&intNode);
    return iValue;
}

bool Camera::GetSharpnessEnable()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    char sharpnessEnable[256] = {0};
    memset(sharpnessEnable, 0, 256);
    uint32_t maxCnt = 256;
    GENICAM_EnumNode enumNode = m_pISPControl->sharpnessEnable(m_pISPControl);
    enumNode.getValueSymbol(&enumNode, sharpnessEnable, &maxCnt);

    enumNode.release(&enumNode);

    if (0 == strcmp(sharpnessEnable, "Off"))
    {
        return false;
    }
    else if(0 == strcmp(sharpnessEnable, "On"))
    {
        return true;
    }

    return true;
}

/* 获取曝光时间 */
double Camera::GetShutter()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    double dValue = 0;
    GENICAM_DoubleNode doubleNode = m_pAcquisitionCtrl->exposureTime(m_pAcquisitionCtrl);
    doubleNode.getValue(&doubleNode, &dValue);
    doubleNode.release(&doubleNode);
    return dValue;
}

/* 获取对比度Contrast */
int Camera::GetContrast()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return -1;
    }

    int64_t nValue;
    GENICAM_IntNode intNode = m_pISPControl->contrast(m_pISPControl);
    intNode.getValue(&intNode, &nValue);    // 对比度1-100
    intNode.release(&intNode);
    return (int)nValue;
}

void Camera::SetDefaultParam()
{
    if ((NULL == m_pCamera) || (!m_bConnectFlg))
    {
        return;
    }

    m_camPara.WorkMode = CONMODE;
    m_camPara.TrigSource = TRIG_SOFT;
    SetCamPropertys(m_camPara);
}


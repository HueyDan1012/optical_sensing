#ifndef CAMERA_H
#define CAMERA_H

#include "GenICam/CAPI/SDK.h"
#include "vector"
#include "ImageConvert/imageconvert.h"
#include <map>
#include <atlstr.h>


// 触发模式
#define TRIGMODE_ON_STR             "On"            // 开启
#define TRIGMODE_OFF_STR            "Off"           // 连续模式

//自动曝光、增益
#define EXPOSUREAUTO_OFF_STR        "Off"           // 关闭
#define GAINAUTO_OFF_STR            "Off"           // 关闭

//外触发参数
#define TRIGACT_FALLINGEDGE_STR     "FallingEdge"   // 下降沿有效
#define TRIGACT_RISINGEDGE_STR      "RisingEdge"    // 上升沿有效

//触发源
#define TRIGSRC_SOFT_STR            "Software"      // 软触发
#define TRIGSRC_LINE1_STR           "Line1"         // 硬触发

#define PIXEL_FORAMT_MONO8              "Mono8"
#define PIXEL_FORAMT_BAYERRG8           "BayerRG8"
#define PIXEL_FORAMT_BAYERGB8           "BayerGB8"
#define PIXEL_FORAMT_BAYERRG10          "BayerRG10"
#define PIXEL_FORAMT_BAYERGB10          "BayerGB10"
#define PIXEL_FORAMT_BAYERRG10PACKED    "BayerRG10Packed"
#define PIXEL_FORAMT_BAYERGB10PACKED    "BayerGB10Packed"
#define PIXEL_FORAMT_RGB8PACKED         "RGB8Packed"
#define PIXEL_FORAMT_YUV422PACKED       "YUV422Packed"

#define ARRAY_SIZE                      9


#define WHITE_BALANCE_VALUE_MIN         0
#define WHITE_BALANCE_VALUE_MAX         255

#ifdef _DEBUG
    #define TRACE(msg) printf("%s:%u %s\n", __FILE__, __LINE__, msg);
#else
    #define TRACE(msg)
#endif

typedef enum enumWORKMODE
{
    UNKNOW_MODE     = -1,
    CONMODE         = 0,        //连续模式
    TRIGMODE        = 1         //触发模式
}WORKMODE;

// 触发源：软触发、外触发，触发工作模式下有效
typedef enum enumTRIGSRC
{
    UNKNOW_SRC      = -1,
    TRIG_SOFT       = 0,        //触发源：软触发
    TRIG_LINE1      = 1         //触发源：LINE1触发
}TRIGSOURCE;

// 相机初始化配置参数
typedef struct tagCamPara
{
    int DeviceID;               //设备编号
    int Width;                  //图像宽度
    int Height;                 //图像高度
    int Brightness;             //亮度
    int Shutter;                //曝光时间
    int Contrast;               //对比度
    int Gain;                   //增益
    int Hue;                    //色度
    int Sharpness;              //锐度
    int Saturation;             //饱和度
    int OffsetX;                //图像X偏移
    int    OffsetY;             //图像Y偏移

    WORKMODE    WorkMode;       //工作类型，0为连续模式，1为触发模式
    TRIGSOURCE  TrigSource;     //触发源（触发模式时有效）


    // struct tagCamParam构造函数
    tagCamPara(int devID)
    {
        DeviceID    = devID;            //设备编号
        WorkMode    = UNKNOW_MODE;      //工作类型,0为连续模式，1为触发模式
        TrigSource  = UNKNOW_SRC;       //软触发（工作在触发模式下时该设置才生效）
        Brightness  = -1;               //亮度
        Shutter     = -1;               //曝光时间
        Contrast    = -1;               //对比度
        Gain        = -1;               //增益
        Hue         = -1;               //色度
        Sharpness   = -1;               //锐度
        Saturation  = -1;               //饱和度
        Width       = -1;               //图像宽度
        Height      = -1;               //图像高度
        OffsetX     = -1;               //图像X偏移
        OffsetY     = -1;               //图像Y偏移
    }

    tagCamPara()
    {
        DeviceID    = 0;                //设备编号
        WorkMode    = UNKNOW_MODE;      //工作类型,0为连续模式，1为触发模式
        TrigSource  = UNKNOW_SRC;       //软触发（工作在触发模式下时该设置才生效）
        Brightness  = -1;               //亮度
        Shutter     = -1;               //曝光时间
        Contrast    = -1;               //对比度
        Gain        = -1;               //增益
        Hue         = -1;               //色度
        Sharpness   = -1;               //锐度
        Saturation  = -1;               //饱和度
        Width       = -1;               //图像宽度
        Height      = -1;               //图像高度
        OffsetX     = -1;               //图像X偏移
        OffsetY     = -1;               //图像Y偏移
    }
}CamPara;


struct CAMERAID
{
    const char *Key;
    const char* Vendor;
    const char *ModelName;
    const char *SerialNumber;
    GENICAM_Camera *pCamera = NULL;

};

typedef void (__stdcall *STREAM_PROC)(unsigned char* buff, void* pUserData);

class Camera
{
public:
    Camera();
    virtual        ~Camera();



    std::vector<CAMERAID> m_cameraID;

    int detectCamera();

    /************************************************************************/
    /* 相机初始化
    /* 连接相机，并初始化相机配置
    /************************************************************************/
    bool        OpenCamera(CamPara& Para);
    bool        OpenCamera(int nDeviceID); 
    bool        OpenCamera(const char *pCamKey);                    //根据SN号初始化相机
    bool        OpenCamera(std::string strIPAddress);               //根据IP地址初始化相机
    bool        CloseCamera();
    
    /************************************************************************/
    /* 相机ID及状态
    /* 相机ID唯一标识一台相机,init时传入
    /* 状态：已连接、未连接
    /************************************************************************/
    int         GetDeviceID();
    bool        IsConnected();                                      // 是否已连接上相机

    /************************************************************************/
    /* 常用属性设置、属性读取
    /* 停止拉流、断开与相机连接，释放资源
    /************************************************************************/
    bool        SetWidth(int nValue);                               // 设置图像宽度
    bool        SetHeight(int nValue);                              // 设置图像高度
    bool        SetOffsetX(int nValue);                             // 设置x偏移
    bool        SetOffsetY(int nValue);                             // 设置Y偏移
    bool        SetGain(double dValue);                             // 设置增益
    bool        SetBrightness(int nValue);                          // 设置亮度
    bool        SetShutter(double dValue);                          // 设置曝光时间
    bool        SetContrast(int nValue);                            // 设置对比度
    bool        SetXReverse(bool bReverseOrNot = false);            // 设置X方向是否翻转
    bool        SetYReverse(bool bReverseOrNot = false);            // 设置Y方向是否翻转
    bool        SetWorkMode(WORKMODE eMode);                        // 设置工作模式，触发或者非触发   
    bool        SetTriggerSource(TRIGSOURCE eTrigSrc);              // 设置触发源
    bool        SetGamma(double dValue);                            // 设置Gamma值
    bool        SetPixelFormat(const char *strPixFmt);              // 设置图像格式
    bool        SetAOI(int nHeight, int nWidth);                    // 设置感兴趣区域
    bool        SetCamPropertys(CamPara& Para);                     // 批量设置 
    bool        SetSharpness(int nValue);
    bool        SetSharpnessEnable(bool enable);

    bool setAcquisionFrameRate(double dValue);
    double getAcquisionFrameRate(void);

    bool setAcquiSionFrameRateEnable(bool enable);
    bool getAcquiSionFrameRateEnable(void);

    int         GetWidth();                                         // 获取图像宽度
    int         GetHeight();                                        // 获取图像高度
    int         GetOffsetX();                                       // 获取X偏移
    int         GetOffsetY();                                       // 获取Y偏移
    double      GetGain();                                          // 获取增益
    int         GetBrightness();                                    // 获取亮度
    double      GetGamma();
    int         GetSharpness();
    bool        GetSharpnessEnable();
    double      GetShutter();                                       // 获取曝光时间
    int         GetContrast();                                      // 获取对比度
    WORKMODE    GetWorkMode();                                      // 获取工作模式，触发或者非触发 
    TRIGSOURCE  GetTriggerSource();                                 // 获取触发源
    bool        GetXReverse();                                      // 获取X方向是否翻转
    bool        GetYReverse();                                      // 获取Y方向是否翻转

    const char  *GetSerialNumber();                                 // 获取相机的序列号
    const char  *GetVendorName();                                   // 获取相机厂商名
    const char  *GetModelName();                                    // 获取相机型号

    std::string GetPixelFormat();                                   // 获取图像格式
    uint64_t    GetImageSize();                                     // 获取图像大小
    bool        GetCamPropertys(CamPara& Para);                     // 批量获取 

    /************************************************************************/
    /* 白平衡相关
    /* 注： 手动设置白平衡参数，应先把自动白平衡关闭
    /* pStrMode可选参数：Continuous/Once/Off   连续白平衡/白平衡运算一次/关闭自动白平衡
    /* pStrColor可选参数： Red/Green/Blue   白平衡基色
    /************************************************************************/
    bool        SetWBAuto(const char *pStrMode);                    // 设置自动白平衡
    bool        SetWB(double fVal, const char *pStrColor);          // 手动设置白平衡
    std::string GetWBSelector(const char *color);                                    // 获取白平衡的当前选择基色
    std::string GetWBMode();                                        // 获取白平衡的当前选择模式
    double      GetWBVal();                                         // 获取白平衡的当前值

    /************************************************************************/
    /* 拉流控制
    /* 指示相机开始/停止采集图像
    /************************************************************************/
    bool        StartCapture();                                     // 开始捕获
    bool        StopCapture();                                      // 停止捕获
    bool        TriggerSoft();                                      // 软触发，每调用一次相机采集一张图片


    /************************************************************************/
    /*                        获取图像数据
    /************************************************************************/
    bool        WaitPicture(unsigned char *pbuff,int waitTime = 200); // 设置主动取流
    bool        SetStreamHook(STREAM_PROC proc, void *pObj);               // 设置回调取流

    /************************************************************************/
    /* 读相机配置文件
    /* 参数：相机序列号
    /* 返回值：对应相机ID号
    /************************************************************************/

    /************************************************************************/
    /* 图像格式转换 
    /************************************************************************/
    bool        ImageConvert(unsigned char* pDstData);

    /************************************************************************/
    /* 保存用户参数配置，默认将配置保存到userset1
    /************************************************************************/
    bool        SaveUserSet();
    int         EnumCameras();

private:
    void DeviceLinkNotify(const GENICAM_SConnectArg& conArg);      // 断线通知回调函数
    bool TryResumeConn();                                           // 断线恢复尝试
    //bool IpAutoConfig();                                            // IP自动配置（同网卡网段）
    void SetFinish();                                               // 标记一幅图像采集完成   
    void ClrFinish();                                               // 清除标记
    static void onGetFrame(GENICAM_Frame* pFrame, void* pUser);
    void SetDefaultParam();                                         // 根据相机类型设置相机默认参数

    unsigned __stdcall detectCameraThread();

private:

    CamPara                 m_camPara;
    WORKMODE                m_workModeCur; 
    IMGCNV_SOpenParam       m_ictOpenParam;                 // imageConvert所需参数
    bool                    m_bConnectFlg;
    HANDLE                  m_trigFinish;
    uint32_t                m_buffSize;                     // 图像大小
    unsigned char *         m_pBuff;
    int                     m_waitingTime;                  // 毫秒
    bool                    m_bRunning;
    int32_t                 m_nDeviceType;

private:
    GENICAM_Camera          *m_pCamera;                     // 相机对象指针
    GENICAM_StreamSource    *m_pStreamSource;               // 流对象智能指针
    CRITICAL_SECTION        m_buffCs;                       // buff 锁保护控制
    STREAM_PROC             m_pStreamProc;
    void*                   m_pUserPtr;

    // 相机属性访问类
    GENICAM_ImageFormatControl          *m_pImageFormatControl;     // ImageFormat
    GENICAM_AnalogControl               *m_pAnalogControl;          // AnalogControl
    GENICAM_ISPControl                  *m_pISPControl;             // ISPControl
    GENICAM_AcquisitionControl          *m_pAcquisitionCtrl;        // AcquisitionControl
    GENICAM_UserSetControl              *m_pUserSetCtrlPtr;         // UserSetControl


    static std::vector<GENICAM_Camera *>  m_pCameraList;
    GENICAM_System *m_pSystem = NULL;

};

#endif

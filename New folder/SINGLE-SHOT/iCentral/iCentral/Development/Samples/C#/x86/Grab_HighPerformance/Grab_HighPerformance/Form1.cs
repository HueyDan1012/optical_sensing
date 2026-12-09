/// \file
/// \~chinese
/// \brief 高效取图拉流和显示
/// \example Grab_HighPerformance
/// \~english
/// \brief high performance grabbing and display sample
/// \example Grab_HighPerformance

//**********************************************************************
// 本Demo为简单演示高效取图的使用方法，所谓高效主要是可避免一次帧数据拷贝，
// 可通过对IFrameRawData对象的生命周期来控制帧数据缓存，但使用完帧数据后必须得调用Dispose()。
// 高效取图应用的注意事项：
// IFrameRawData对象的Dispose()释放要及时。（如已获取到blockID为2的帧，但blockID为1的帧还未调用Dispose()，类似场景高效取图并不适合）。
// This demo is a simple demonstration of the use of efficient drawing. The so-called efficiency mainly means that one frame data copy can be avoided.
// You can control the frame data cache through the life cycle of the iframerawdata object, but you must call Dispose() after using the frame data
// Precautions for efficient drawing application:
// Dispose() of iframerawdata object should be released in time. 
// (for example, the frame with blockid 2 has been obtained, but the frame with blockid 1 has not called Dispose (), which is not suitable for efficient image retrieval in similar scenes)
//**********************************************************************

using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Threading;
using System.Diagnostics;
using ThridLibray;
using System.Drawing;
using System.Runtime.InteropServices;
using System.Drawing.Imaging;

namespace Grab_HighPerformance
{
    public partial class Form1 : Form
    {
        Thread grabThread = null;           // 取流线程 | image grab thread
        bool m_bGrabLoop = true;            // 线程控制变量 | thread looping flag  
        bool m_bStartGrab = false;          // 取流控制变量 | grab flag    
        Mutex m_mutex = new Mutex();        // 锁，保证多线程安全 | mutex 
        Stopwatch m_grabTime = new Stopwatch();// 时间统计器 | time counter 
        private IDevice m_dev;
        private Graphics _g = null;
        private const string SdkFilePath = @".\ImageConvert.dll";
        IntPtr m_pDstRGB = IntPtr.Zero;
        List<IFrameRawData> m_frameList = new List<IFrameRawData>();//高效取图图像缓存列表|frame data list
        Thread readerThread = null;//显示线程|image display thread
        bool m_bShowLoop = true;
        Bitmap m_bitmap = null;
        IFrameRawData m_data;
        int m_framewidth;
        int m_frameheight;
        IMGCNV_SOpenParam m_oParam;
        Rectangle m_bitmapRect;
        Rectangle m_pictureBoxRect;
        BitmapData m_bmpData;

        /// <summary>
        /// 裸数据转码到BGR24数据
        /// </summary>
        /// <returns>成功返回0</returns>
        [DllImport(SdkFilePath, CallingConvention = CallingConvention.StdCall)]
        public static extern int IMGCNV_ConvertToBGR24_Ex(IntPtr pSrcData, ref IMGCNV_SOpenParam pOpenParam, IntPtr pDstData, ref int pDstDataSize, IMGCNV_EBayerDemosaic eBayerDemosaic);

        public enum IMGCNV_EBayerDemosaic
        {
            IMGCNV_DEMOSAIC_NEAREST_NEIGHBOR,        ///< 最近邻 Nearest neighbor
            IMGCNV_DEMOSAIC_BILINEAR,                ///< 双线性 Bilinear
            IMGCNV_DEMOSAIC_EDGE_SENSING,            ///< 边缘检测 Edge sensing
            IMGCNV_DEMOSAIC_NOT_SUPPORT = 255,       ///< 不支持 Not support
        }

        /// <summary>
        /// 图片输出选项
        /// </summary>
        [Serializable]
        [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi, Pack = 4)]
        public struct IMGCNV_SOpenParam
        {
            public int width;                           ///< 图像宽 Image width
            public int height;                          ///< 图像高 Image Height
            public int paddingX;                        ///< 图像宽填充 Padding X
            public int paddingY;                        ///< 图像高填充 Padding Y
            public int dataSize;                        ///< 图像大小   Image size
            public uint pixelForamt;                    ///< 源图像的图像格式 Image format of source image
        }

        /// <summary>
        /// 指针之间进行数据拷贝
        /// </summary>
        /// <param name="pDst">目标地址</param>
        /// <param name="pSrc">源地址</param>
        /// <param name="len">拷贝数据长度</param>
        [DllImport("Kernel32.dll", EntryPoint = "RtlMoveMemory", CharSet = CharSet.Ansi)]
        internal static extern void CopyMemory(IntPtr pDst, IntPtr pSrc, int len);

        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            btnClose.Enabled = false;

            if (null == grabThread)
            {
                grabThread = new Thread(new ThreadStart(GrabThread));
                grabThread.Start();
            }
            if (null == readerThread)
            {
                readerThread = new Thread(new ThreadStart(ShowThread));
                readerThread.Start();
            }
            m_oParam = new IMGCNV_SOpenParam();
            m_bitmapRect = new Rectangle();
            m_bitmapRect.X = 0;
            m_bitmapRect.Y = 0;
            m_pictureBoxRect = new Rectangle(0, 0, pictureBoxShow.Width, pictureBoxShow.Height);
            m_bmpData = new BitmapData();
            m_stopWatch.Start();
        }

        // 相机打开回调 
        // camera open event callback 
        private void OnCameraOpen(object sender, EventArgs e)
        {
            this.Invoke(new Action(() =>
            {
                btnOpenHighPerformance.Enabled = false;
                btnClose.Enabled = true;
            }));
        }

        // 相机关闭回调 
        // camera close event callback 
        private void OnCameraClose(object sender, EventArgs e)
        {
            //释放资源
            if (m_frameList.Count > 0)
            {
                m_mutex.WaitOne();
                m_frameList.Clear();
                m_mutex.ReleaseMutex();
            }
            if (m_bitmap != null)
            {
                m_bitmap.Dispose();
            }

            this.Invoke(new Action(() =>
            {
                btnOpenHighPerformance.Enabled = true;
                btnClose.Enabled = false;
            }));
        }

        // 相机丢失回调 
        // camera disconnect event callback 
        private void OnConnectLoss(object sender, EventArgs e)
        {
            m_bStartGrab = false;
            readerThread.Join(100);//将显示线程暂停100ms，防止因为pDstRGB释放导致报错

            //释放资源
            if (m_frameList.Count > 0)
            {
                m_mutex.WaitOne();
                m_frameList.Clear();
                m_mutex.ReleaseMutex();
            }
            if (m_pDstRGB != IntPtr.Zero)
            {
                Marshal.FreeHGlobal(m_pDstRGB);
                m_pDstRGB = IntPtr.Zero;
            }
            if (m_data != null)
            {
                m_data.Dispose();
            }
            if (m_bitmap != null)
            {
                m_bitmap.Dispose();
                m_bitmap = null;
            }
            m_framewidth = 0;
            m_frameheight = 0;
            m_dev.ShutdownGrab();
            m_dev.Dispose();
            m_dev = null;

            this.Invoke(new Action(() =>
            {
                btnOpenHighPerformance.Enabled = true;
                btnClose.Enabled = false;
            }));
        }

        private void btnOpenHighPerformance_Click(object sender, EventArgs e)
        {
            // 高效取图
            try
            {
                // 设备搜索 
                // device search 
                List<IDeviceInfo> li = Enumerator.EnumerateDevices();
                if (li.Count > 0)
                {
                    // 获取搜索到的第一个设备 
                    // get the first searched device 
                    m_dev = Enumerator.GetDeviceByIndex(0);

                    // 注册链接事件 
                    // register event callback 
                    m_dev.CameraOpened += OnCameraOpen;
                    m_dev.ConnectionLost += OnConnectLoss;
                    m_dev.CameraClosed += OnCameraClose;

                    // 打开设备 
                    // open device 
                    if (!m_dev.Open())
                    {
                        MessageBox.Show("Open camera failed");
                        return;
                    }

                    // 设置缓存个数为8
                    // set buffer count to 8
                    m_dev.StreamGrabber.SetBufferCount(8);

                    // 开启码流 
                    // start grabbing 
                    if (!m_dev.StreamGrabber.Start(GrabStrategyEnum.grabStrartegySequential, GrabLoop.ProvidedByUser))
                    {
                        MessageBox.Show(@"Start grabbing failed");
                        return;
                    }

                    m_bStartGrab = true;
                }
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
            }
        }

        // 主动取流线程 
        // grab thread routine 
        private void GrabThread()
        {
            while (m_bGrabLoop)
            {
                if (!m_bStartGrab)
                {
                    Thread.Sleep(10);
                    continue;
                }

                #region 高效取图
                // 主动采集
                // initiative grab 
                m_grabTime.Reset();
                m_grabTime.Start();
                if (m_dev != null && m_dev.WaitForFrameTriggerReady(out m_data, 1000))
                {
                    m_grabTime.Stop();
                    long grabTime = m_grabTime.ElapsedMilliseconds;
                    string str = "BlockID:" + m_data.BlockID + " The time for get frame:" + grabTime + "\r";
                    LogHelper.Instance.Write(str, MessageType.Information);

                    //添加数据
                    m_mutex.WaitOne();
                    try
                    {
                        if (m_bStartGrab)
                        {
                            m_frameList.Add(m_data);
                        }
                    }
                    catch (Exception exception)
                    {
                        Catcher.Show(exception);
                    }
                    m_mutex.ReleaseMutex();
                #endregion
                }
            }
        }

        // 停止码流 
        // stop grabbing 
        private void btnClose_Click(object sender, EventArgs e)
        {
            m_bStartGrab = false;
            if (m_bShowLoop)
            {
                readerThread.Join(100);//将显示线程暂停100ms，防止因为pDstRGB释放导致报错
            }

            //清除数据
            if (m_frameList.Count > 0)
            {
                m_mutex.WaitOne();
                m_frameList.Clear();
                m_mutex.ReleaseMutex();
            }
            if (m_pDstRGB != IntPtr.Zero)
            {
                Marshal.FreeHGlobal(m_pDstRGB);
                m_pDstRGB = IntPtr.Zero;
            }
            if (m_data != null)
            {
                m_data.Dispose();
            }
            if (m_bitmap != null)
            {
                m_bitmap.Dispose();
                m_bitmap = null;
            }
            m_framewidth = 0;
            m_frameheight = 0;
            try
            {
                if (m_dev == null)
                {
                    throw new InvalidOperationException("Device is invalid");
                }
                m_dev.ShutdownGrab();                                       // 停止码流 | stop grabbing 
                m_dev.Close();                                              // 关闭相机 | close camera 
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
            }
        }

        // 窗口关闭 
        // Window Closed 
        protected override void OnClosed(EventArgs e)
        {
            //若码流未停止，先停止码流
            if (m_bStartGrab)
            {
                btnClose_Click(null, null);
            }
            m_bShowLoop = false;
            readerThread.Join();
            m_bGrabLoop = false;
            grabThread.Join();
            if (m_dev != null)
            {
                m_dev.Dispose();
                m_dev = null;
            }
            if (_g != null)
            {
                _g.Dispose();
                _g = null;
            }
            LogHelper.Instance.Dispose();
            base.OnClosed(e);
        }

        //显示线程
        //display thread routine
        private void ShowThread()
        {
            while (m_bShowLoop)
            {
                if (m_frameList.Count == 0)
                {
                    Thread.Sleep(10);
                    continue;
                }

                if (m_frameList.Count > 0) //高效取图时
                {
                    m_mutex.WaitOne();
                    IFrameRawData frame = m_frameList[0];
                    m_frameList.Remove(frame);
                    m_mutex.ReleaseMutex();

                    // 控制显示最高帧率为25FPS 
                    // control frame display rate to be 25 FPS 
                    if (false == isTimeToDisplay())
                    {
                        // 必须调用Dispose()主动释放驱动缓存
                        // Must call Dispose() to actively release the driver cache
                        if (frame != null)
                        {
                            frame.Dispose();
                        }
                        continue;
                    }

                    try
                    {
                        if (CreateOrUpdateMemory(frame) && ImageConvert(frame))
                        {
                            // 使用GDI绘图 
                            // create graphic object 
                            if (_g == null)
                            {
                                _g = pictureBoxShow.CreateGraphics();
                            }
                            _g.DrawImage(m_bitmap, m_pictureBoxRect, m_bitmapRect, GraphicsUnit.Pixel);
                        }
                    }
                    catch (Exception exception)
                    {
                        Catcher.Show(exception);
                    }
                    finally
                    {
                        // 必须调用Dispose()主动释放驱动缓存
                        // Must call Dispose() to actively release the driver cache
                        if (frame != null)
                        {
                            frame.Dispose();
                        }
                    }
                }
            }
        }

        private void Form1_Resize(object sender, EventArgs e)
        {
            if (_g != null)
            {
                _g.Dispose();
                _g = null;
            }
            _g = pictureBoxShow.CreateGraphics();
            m_pictureBoxRect.Width = pictureBoxShow.Width;
            m_pictureBoxRect.Height = pictureBoxShow.Height;
        }

        // 申请非托管内存保存图像数据
        // Apply for unmanaged memory to save image data
        private bool CreateOrUpdateMemory(IFrameRawData frame)
        {
            if (frame.Width != m_framewidth || frame.Height != m_frameheight)
            {
                if (m_pDstRGB != IntPtr.Zero)
                {
                    Marshal.FreeHGlobal(m_pDstRGB);
                    m_pDstRGB = IntPtr.Zero;
                }

                //转目标内存
                var ImgSize = RGBFactory.EncodeLen(frame.Width, frame.Height, true);

                //当内存申请失败，进行下一轮运算
                try
                {
                    m_pDstRGB = Marshal.AllocHGlobal(ImgSize);
                }
                catch
                {
                    frame.Dispose();
                    return false;
                }
                if (m_pDstRGB == IntPtr.Zero)
                {
                    frame.Dispose();
                    return false;
                }

                m_framewidth = frame.Width;
                m_frameheight = frame.Height;
            }
            return true;
        }

        //对图像进行转码操作
        //Transcoding the image
        private bool ImageConvert(IFrameRawData frame)
        {
            // 转码参数
            m_oParam.width = frame.Width;
            m_oParam.height = frame.Height;
            m_oParam.paddingX = 0;
            m_oParam.paddingY = 0;
            m_oParam.dataSize = frame.RawSize;
            m_oParam.pixelForamt = (uint)frame.PixelFmt;

            int nDesDataSize = 0;
            int ret = IMGCNV_ConvertToBGR24_Ex(frame.RawData, ref m_oParam, m_pDstRGB, ref nDesDataSize, IMGCNV_EBayerDemosaic.IMGCNV_DEMOSAIC_NEAREST_NEIGHBOR);
            if (ret != 0)
            {
                // 转码出错
                frame.Dispose(); //释放驱动缓存
                return false;
            }

            // 更新Bitmap
            CreateOrUpdateBitmap(frame);
            return true;
        }

        private void CreateOrUpdateBitmap(IFrameRawData frame)
        {
            // 用BGR24数据生成Bitmap
            if (m_bitmap == null || m_bitmap.Width != frame.Width || m_bitmap.Height != frame.Height)
            {
                if (m_bitmap != null)
                {
                    m_bitmap.Dispose();
                    m_bitmap = null;
                }
                m_bitmap = new Bitmap(frame.Width, frame.Height, PixelFormat.Format24bppRgb);
            }
            if (m_bitmapRect.Width != m_bitmap.Width || m_bitmapRect.Height != m_bitmap.Height)
            {
                m_bitmapRect.Height = m_bitmap.Height;
                m_bitmapRect.Width = m_bitmap.Width;
            }
            m_bmpData = m_bitmap.LockBits(m_bitmapRect, ImageLockMode.ReadWrite, m_bitmap.PixelFormat);
            CopyMemory(m_bmpData.Scan0, m_pDstRGB, m_bmpData.Stride * m_bitmap.Height);
            m_bitmap.UnlockBits(m_bmpData);
        }

        const int DEFAULT_INTERVAL = 40;
        Stopwatch m_stopWatch = new Stopwatch();

        // 判断是否应该做显示操作 
        // calculate interval to determine if it's show time now 
        private bool isTimeToDisplay()
        {
            m_stopWatch.Stop();
            long m_lDisplayInterval = m_stopWatch.ElapsedMilliseconds;
            if (m_lDisplayInterval <= DEFAULT_INTERVAL)
            {
                m_stopWatch.Start();
                return false;
            }
            else
            {
                m_stopWatch.Reset();
                m_stopWatch.Start();
                return true;
            }
        }
    }
}


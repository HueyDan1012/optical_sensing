using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Drawing.Imaging;
using System.Threading;
using System.Diagnostics;
using System.Runtime.InteropServices;
using ThridLibray;

namespace Record
{
    public partial class Form1 : Form
    {
        Thread grabThread = null;           // 取流线程 | image grab thread
        bool m_bStartGrab = false;          // 取流控制变量 | grab flag    
        bool m_bGrabLoop = true;            // 线程控制变量 | thread looping flag  
        IFrameRawData m_data;
        private Record.RecordControl.RECORD_SFrameInfo m_RecordFrameInfoParam;   //视频图像参数 | Record Frame Info Param     
        private RecordControl m_RecordControl;

        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            m_RecordFrameInfoParam = new Record.RecordControl.RECORD_SFrameInfo();

            btnClose.Enabled = false;

            if (null == grabThread)
            {
                grabThread = new Thread(new ThreadStart(GrabThread));
                grabThread.Start();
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
                if (m_dev != null && m_dev.WaitForFrameTriggerReady(out m_data, 1000))
                {
                    try
                    {
                        //设置视频图像参数
                        //set Record Frame Info Param
                        m_RecordFrameInfoParam.pData = m_data.RawData;
                        m_RecordFrameInfoParam.size = (uint)m_data.RawSize;
                        m_RecordFrameInfoParam.paddingX = m_data.ImagePaddingX;
                        m_RecordFrameInfoParam.paddingY = m_data.ImagePaddingY;
                        m_RecordFrameInfoParam.pixelformat = (int)m_data.PixelFmt;

                        //录制一帧视频
                        //record one frame
                        if (m_RecordControl != null)
                        {
                            m_RecordControl.AddRecordFrame(ref m_RecordFrameInfoParam);
                        }

                        // 必须调用Dispose()主动释放驱动缓存
                        // Must call Dispose() to actively release the driver cache
                        m_data.Dispose();
                    }
                    catch (Exception exception)
                    {
                        if (m_data != null)
                        {
                            m_data.Dispose();
                        }
                        Catcher.Show(exception);
                    }
                #endregion
                }
            }
        }

        // 设备对象 
        // device object 
        private IDevice m_dev;

        // 相机打开回调 
        // camera open event callback 
        private void OnCameraOpen(object sender, EventArgs e)
        {
            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = false;
                btnClose.Enabled = true;
            }));
        }

        // 相机关闭回调 
        // camera close event callback 
        private void OnCameraClose(object sender, EventArgs e)
        {
            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = true;
                btnClose.Enabled = false;
            }));
        }

        // 相机丢失回调 
        // camera disconnect event callback 
        private void OnConnectLoss(object sender, EventArgs e)
        {
            m_bStartGrab = false;

            if (m_RecordControl != null)
            {
                CloseRecord();
                m_RecordControl = null;
            }

            m_dev.ShutdownGrab();
            m_dev.Dispose();
            m_dev = null;

            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = true;
                btnClose.Enabled = false;
            }));
        }

        private void btnOpen_Click(object sender, EventArgs e)
        {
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

                    m_RecordControl = new RecordControl();

                    long width, height;

                    // 获取宽度值 
                    // get Width 
                    using (IIntegraParameter p = m_dev.ParameterCollection[ParametrizeNameSet.ImageWidth])
                    {
                        width = p.GetValue();
                    }

                    // 获取高度值 
                    // get Height 
                    using (IIntegraParameter p = m_dev.ParameterCollection[ParametrizeNameSet.ImageHeight])
                    {
                        height = p.GetValue();
                    }

                    //设置录像参数
                    //set record param
                    Record.RecordControl.RECORD_RecordParam m_RecordParam = new Record.RecordControl.RECORD_RecordParam();

                    //视频图像宽，必须是2的倍数
                    //video image width, must be an integer multiple of 2.
                    m_RecordParam.width = (uint)width;

                    //设置图像高，必须是2的倍数
                    //video image height, must be an integer multiple of 2.
                    m_RecordParam.height = (uint)height;

                    // 帧率(大于0)。请设置成实际取流帧率。
                    // frame rate(greater than 0). Please set to the actual streaming frame rate.
                    m_RecordParam.frameRate = 20;

                    // 视频质量(1-100)。参数越大，视频越清晰，但体积也越大。
                    // video quality(1-100). The larger the parameter, the clearer the video, but the larger the volume.
                    m_RecordParam.quality = 30;

                    // 视频格式
                    // video format
                    m_RecordParam.recordFmtType = Record.RecordControl.RECORD_EVideoFormatType.RECORD_VIDEO_FMT_AVI;

                    // 如果是绝对路径，例如"D:/Test/Record.avi"，请确保路径确实存在。
                    // if it is a full path like "D:/Test/Record.avi", please make sure that the path does exist.
                    string savepath = "record.avi";
                    m_RecordParam.recordFilePath = Marshal.StringToHGlobalAnsi(savepath);

                    //// 打开录像句柄
                    // open the record handle
                    int result = m_RecordControl.OpenRecord(ref m_RecordParam);
                    if (result != 0)
                    {
                        MessageBox.Show("OpenEcord failed!");
                        m_dev.Close();
                        m_dev = null;
                        return;
                    }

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

        // 停止码流 
        // stop grabbing 
        private void btnClose_Click(object sender, EventArgs e)
        {
            try
            {
                if (m_dev == null)
                {
                    throw new InvalidOperationException("Device is invalid");
                }

                m_bStartGrab = false;
                m_dev.ShutdownGrab();                                       // 停止码流 | stop grabbing             

                if (m_RecordControl != null)
                {
                    CloseRecord();
                }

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
            if (m_dev != null)
            {
                m_dev.Dispose();
                m_dev = null;
            }

            m_bGrabLoop = false;
            grabThread.Join();

            if (m_RecordControl != null)
            {
                CloseRecord();
                m_RecordControl = null;
            }

            base.OnClosed(e);
        }

        /// <summary>
        /// 停止取流，关闭录像句柄
        /// </summary>
        private void CloseRecord()
        {
            Thread.Sleep(500); //防止还在录制视频导致报错
            if (m_RecordControl.IsRecording)
            {
                m_RecordControl.CloseRecord();                                //关闭录像句柄 | close the record handle
                m_RecordControl = null;
            }
        }
    }
}

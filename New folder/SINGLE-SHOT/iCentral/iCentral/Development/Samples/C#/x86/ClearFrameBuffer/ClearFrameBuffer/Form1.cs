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

namespace SoftwareTrigger
{
    public partial class Form1 : Form
    {
        List<IGrabbedRawData> m_frameList = new List<IGrabbedRawData>();        // 图像缓存列表 | frame data list 
        Thread renderThread = null;         // 显示线程 | image display thread 
        bool m_bShowLoop = true;            // 线程控制变量 | thread looping flag 
        Mutex m_mutex = new Mutex();        // 锁，保证多线程安全 | mutex 
        private Graphics _g = null;
        bool m_bShowByGDI;                  // 是否使用GDI绘图 | flag of using GDI to show image 

        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            btnClose.Enabled = false;

            if (null == renderThread)
            {
                renderThread = new Thread(new ThreadStart(ShowThread));
                renderThread.Start();
            }
            m_stopWatch.Start();
        }

        // 转码显示线程 
        // display thread routine 
        private void ShowThread()
        {
            while (m_bShowLoop)
            {
                if (m_frameList.Count == 0)
                {
                    Thread.Sleep(10);
                    continue;
                }

                // 图像队列取第一帧 
                // always get the first frame in list 
                m_mutex.WaitOne();
                IGrabbedRawData frame = m_frameList.ElementAt(0);
                m_frameList.Remove(frame);
                m_mutex.ReleaseMutex();

                // 主动调用回收垃圾 
                // call garbage collection 
                GC.Collect();

                // 控制显示最高帧率为25FPS 
                // control frame display rate to be 25 FPS 
                if (false == isTimeToDisplay())
                {
                    continue;
                }

                try
                {
                    // 图像转码成bitmap图像 
                    // raw frame data converted to bitmap 
                    var bitmap = frame.ToBitmap(false);

                    // 使用GDI绘图 
                    // create graphic object 
                    if (_g == null)
                    {
                        _g = pbImage.CreateGraphics();
                    }
                    _g.DrawImage(bitmap, new Rectangle(0, 0, pbImage.Width, pbImage.Height),
                    new Rectangle(0, 0, bitmap.Width, bitmap.Height), GraphicsUnit.Pixel);
                    bitmap.Dispose();
                }
                catch (Exception exception)
                {
                    Catcher.Show(exception);
                }
            }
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

                    // 设置Trigger为关闭状态 
                    // Set Trigger Close
                    m_dev.TriggerSet.Close();

                    // 设置图像格式 
                    // set PixelFormat 
                    using (IEnumParameter p = m_dev.ParameterCollection[ParametrizeNameSet.ImagePixelFormat])
                    {
                        p.SetValue("Mono8");
                    }

                    // 设置曝光 
                    // set ExposureTime 
                    using (IFloatParameter p = m_dev.ParameterCollection[ParametrizeNameSet.ExposureTime])
                    {
                        p.SetValue(1000);
                    }

                    // 设置增益 
                    // set Gain 
                    using (IFloatParameter p = m_dev.ParameterCollection[ParametrizeNameSet.GainRaw])
                    {
                        p.SetValue(1.0);
                    }

                    // 设置缓存个数为8（默认值为16） 
                    // set buffer count to 8 (default 16) 
                    m_dev.StreamGrabber.SetBufferCount(8);

                    // 开启码流 
                    // start grabbing 
                    if (!m_dev.StreamGrabber.Start(GrabStrategyEnum.grabStrartegySequential, GrabLoop.ProvidedByUser))
                    {
                        MessageBox.Show(@"Start grabbing failed");
                        return;
                    }

                    //连续取流模式切换成触发模式进行清除帧数据缓存
                    //Clear frame buffer from continous mode to trigger mode
                    if(!ContiousToTriggerClearFrameBuffer())
                    {
                        return;
                    }

                    //触发模式下清除帧数据缓存
                    //Clear frame buffer on trigger mode
                    if(!TriggerModeClearFrameBuffer())
                    {
                        return;
                    }

                }
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
            }
        }

        private bool ContiousToTriggerClearFrameBuffer()
        {
            bool ret = true;

            //取图1秒
            //get frame 1 seconds
            Thread.Sleep(1000);

            //设置软触发模式
            //Set software trigger config
            ret = m_dev.TriggerSet.Open(TriggerSourceEnum.Software);
            if(!ret)
            {
                MessageBox.Show(@"Set software trigger failed");
                return ret;
            }

            //连续取流模式需要完全接收网络中残留的帧数据
            //Continuous mode need to fully receive the ramaining frame data in the network
            Thread.Sleep(500);

            //清除帧数据缓存
            //Clear frame buffer
            ret = m_dev.StreamGrabber.clearFrameBuffer();
            if(!ret)
            {
                MessageBox.Show(@"Clear frame buffer failed");
                return ret;
            }

            //执行软触发
            //Execute soft trigger
            ret = m_dev.TriggerSet.ExecuteSoftwareTrigger();
            if(!ret)
            {
                MessageBox.Show(@"Execute soft trigger failed");
                return ret;
            }

            //获取一帧图像
            //Get a frame image
            IGrabbedRawData data;
            ret = m_dev.WaitForFrameTriggerReady(out data, 1000);
            if (ret)
            {
                m_mutex.WaitOne();
                m_frameList.Add(data.Clone());
                m_mutex.ReleaseMutex();
            }
            else
            {
                MessageBox.Show(@"Gtet a frame image failed");
                return ret;
            }

            return ret;
        }

        private bool TriggerModeClearFrameBuffer()
        {
            bool ret = true;

            //执行软触发
            //Execute soft trigger
            ret = m_dev.TriggerSet.ExecuteSoftwareTrigger();
            if (!ret)
            {
                MessageBox.Show(@"Execute soft trigger failed");
                return ret;
            }

            //等待触发
            //wait Trigger
            Thread.Sleep(200);

            //清除帧数据缓存
            //Clear frame buffer
            ret = m_dev.StreamGrabber.clearFrameBuffer();
            if (!ret)
            {
                MessageBox.Show(@"Clear frame buffer failed");
                return ret;
            }

            //再次执行软触发
            //Execute soft trigger again
            ret = m_dev.TriggerSet.ExecuteSoftwareTrigger();
            if (!ret)
            {
                MessageBox.Show(@"Execute soft trigger failed");
                return ret;
            }

            //获取一帧图像
            //Get a frame image
            IGrabbedRawData data;
            ret = m_dev.WaitForFrameTriggerReady(out data, 1000);
            if (ret)
            {
                m_mutex.WaitOne();
                m_frameList.Add(data.Clone());
                m_mutex.ReleaseMutex();
            }
            else
            {
                MessageBox.Show(@"Gtet a frame image failed");
                return ret;
            }

            return ret;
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
            if (m_dev != null)
            {
                m_dev.Dispose();
                m_dev = null;
            }

            m_bShowLoop = false;
            renderThread.Join();
            if (_g != null)
            {
                _g.Dispose();
                _g = null;
            }
            base.OnClosed(e);
        }
    }
}

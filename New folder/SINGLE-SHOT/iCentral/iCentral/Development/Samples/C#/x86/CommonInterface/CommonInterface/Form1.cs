using System;
using System.Collections.Generic;
using System.Drawing;
//using System.Threading.Tasks;
using System.Threading;
using System.Windows.Forms;
using System.Diagnostics;
using ThridLibray;

namespace CommonInterface
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            btnOpen.Enabled = false;
            btnClose.Enabled = false;
            cmb_PixelFormat.Enabled = false;
            textBox_AcquisitionFrameCount.Enabled = false;
            textBox_ExposureTime.Enabled = false;
            comboBox_SharpnessAuto.Enabled = false;
            textBox_Model.ReadOnly = true;

            // 设备搜索 
            // device search 
            List<IDeviceInfo> li = Enumerator.EnumerateDevices();
            if (li.Count > 0)
            {
                for (int i = 0; i < li.Count; i++)
                {
                    comboBox_DevList.Items.Add(li[i].Key);
                }
                comboBox_DevList.Text = li[0].Key;
                btnOpen.Enabled = true;
            }
        }

        // 设备对象 
        // device object 
        private ThridLibray.IDevice m_dev;

        // 相机打开回调 
        // camera open event callback 
        private void OnCameraOpen(object sender, EventArgs e)
        {
            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = false;
                btnClose.Enabled = true;

                cmb_PixelFormat.Enabled = true;
                textBox_AcquisitionFrameCount.Enabled = true;
                textBox_ExposureTime.Enabled = true;
                comboBox_SharpnessAuto.Enabled = true;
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
                cmb_PixelFormat.Enabled = false;
                textBox_AcquisitionFrameCount.Enabled = false;
                textBox_ExposureTime.Enabled = false;
                comboBox_SharpnessAuto.Enabled = false;
            }));
        }

        // 相机丢失回调 
        // camera disconnect event callback 
        private void OnConnectLoss(object sender, EventArgs e)
        {
            m_dev.Dispose();
            m_dev = null;

            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = true;
                btnClose.Enabled = false;
                cmb_PixelFormat.Enabled = false;
                textBox_AcquisitionFrameCount.Enabled = false;
                textBox_ExposureTime.Enabled = false;
                comboBox_SharpnessAuto.Enabled = false;
            }));
        }

        // 打开相机 
        // open camera 
        private void btnOpen_Click(object sender, EventArgs e)
        {
            try
            {
                // 获取搜索到的第一个设备 
                // get the first searched device 
                m_dev = Enumerator.GetDeviceByIndex(comboBox_DevList.SelectedIndex);

                // 注册连接事件 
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

                // DeviceModelName 
                {
                    using (IStringParameter p = m_dev.ParameterCollection[new StringName("DeviceModelName")])
                    {
                        Trace.WriteLine(string.Format("DeviceModelName value: {0}", p.GetValue()));
                        textBox_Model.Text = p.GetValue();
                    }
                }

                // AcquisitionFrameCount 
                {
                    using (IIntegraParameter p = m_dev.ParameterCollection[new IntegerName("AcquisitionFrameCount")])
                    {
                        Trace.WriteLine(string.Format("AcquisitionFrameCount value: {0}", p.GetValue()));
                        textBox_AcquisitionFrameCount.Text = p.GetValue().ToString();
                    }
                }

                // ExposureTime 
                {
                    using (IFloatParameter p = m_dev.ParameterCollection[new FloatName("ExposureTime")])
                    {
                        Trace.WriteLine(string.Format("ExposureTime value: {0}", p.GetValue()));
                        textBox_ExposureTime.Text = p.GetValue().ToString("f2");
                    }
                }

                // SharpnessAuto 
                {
                    using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("SharpnessEnabled")])
                    {
                        if (false == p.SetValue("On"))
                        {
                            Trace.WriteLine("set SharpnessEnabled failed");
                        }
                    }

                    using (IBooleanParameter p = m_dev.ParameterCollection[new BooleanName("SharpnessAuto")])
                    {
                        string strText;
                        if (true == p.GetValue())
                        {
                            strText = "True";
                        }
                        else
                        {
                            strText = "False";
                        }
                        comboBox_SharpnessAuto.Text = strText;
                    }
                }

                // PixelFormat 
                {
                    cmb_PixelFormat.Items.Clear();
                    using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("PixelFormat")])
                    {
                        Trace.WriteLine(string.Format("PixelFormat value: {0}", p.GetValue()));
                        List<string> list = new List<string>();
                        list = p.GetAllValues();
                        for (int i = 0; i < list.Count; i++)
                        {
                            cmb_PixelFormat.Items.Add(list[i]);
                            Trace.WriteLine(list[i]);
                        }
                        cmb_PixelFormat.Text = p.GetValue();
                    }
                }
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
            }
        }

        // 关闭相机 
        // close camera 
        private void btnClose_Click(object sender, EventArgs e)
        {
            try
            {
                if (m_dev == null)
                {
                    throw new InvalidOperationException("Device is invalid");
                }

                m_dev.Close();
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
            base.OnClosed(e);
        }

        // PixelFormat 
        private void cmb_PixelFormat_SelectedIndexChanged(object sender, EventArgs e)
        {
            string strValue = cmb_PixelFormat.SelectedItem.ToString();
            using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("PixelFormat")])
            {
                p.SetValue(strValue);
            }
        }

        // SharpnessAuto 
        private void comboBox_SharpnessAuto_SelectedIndexChanged(object sender, EventArgs e)
        {
            string strValue = cmb_PixelFormat.SelectedItem.ToString();
            using (IBooleanParameter p = m_dev.ParameterCollection[new BooleanName("SharpnessAuto")])
            {
                if ("True" == strValue)
                {
                    p.SetValue(true);
                }
                else
                {
                    p.SetValue(false);
                }
            }
        }

        // Set AcquisitionFrameCount 
        private void textBox_AcquisitionFrameCount_Validated(object sender, EventArgs e)
        {
            try
            {
                int nValue = int.Parse(textBox_AcquisitionFrameCount.Text);
                using (IIntegraParameter p = m_dev.ParameterCollection[new IntegerName("AcquisitionFrameCount")])
                {
                    p.SetValue(nValue);
                    Trace.WriteLine(string.Format("AcquisitionFrameCount value: {0}", p.GetValue()));
                }
            }
            catch
            {
                return;
            }
        }

        // Set ExposureTime 
        private void textBox_ExposureTime_Validated(object sender, EventArgs e)
        {
            try
            {
                float fValue = float.Parse(textBox_ExposureTime.Text);
                using (IFloatParameter p = m_dev.ParameterCollection[new FloatName("ExposureTime")])
                {
                    p.SetValue(fValue);
                    Trace.WriteLine(string.Format("ExposureTime value: {0}", p.GetValue()));
                }
            }
            catch
            {
                return;
            }
        }
    }
}
using System;
using System.Collections.Generic;
using System.Drawing;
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
            cmb_LineSelector.Enabled = false;
            cmb_LineMode.Enabled = false;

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
        private string m_LineModeValue = string.Empty;

        // 相机打开回调 
        // camera open event callback 
        private void OnCameraOpen(object sender, EventArgs e)
        {
            this.Invoke(new Action(() =>
            {
                btnOpen.Enabled = false;
                btnClose.Enabled = true;
                cmb_LineSelector.Enabled = true;
                cmb_LineMode.Enabled = true;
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
                cmb_LineSelector.Enabled = false;
                cmb_LineMode.Enabled = false;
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
                cmb_LineSelector.Enabled = false;
                cmb_LineMode.Enabled = false;
            }));
            this.cmb_LineMode.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);           
            this.cmb_LineSelector.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineSelector_SelectedIndexChanged);
            this.cmb_LineMode.SelectionChangeCommitted -= new System.EventHandler(this.cmb_LineMode_SelectionChangeCommitted);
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

                // LineSelector 
                {
                    cmb_LineSelector.Items.Clear();
                    using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("LineSelector")])
                    {
                        Trace.WriteLine(string.Format("LineSelector value: {0}", p.GetValue()));
                        List<string> list = new List<string>();
                        list = p.GetAllValues();
                        for (int i = 0; i < list.Count; i++)
                        {
                            cmb_LineSelector.Items.Add(list[i]);
                            Trace.WriteLine(list[i]);
                        }
                        cmb_LineSelector.Text = p.GetValue();
                    }
                }

                //LineMode
                {
                    cmb_LineMode.Items.Clear();
                    using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("LineMode")])
                    {
                        Trace.WriteLine(string.Format("LineMode value: {0}", p.GetValue()));
                        List<string> list = new List<string>();
                        list = p.GetAllValues();
                        for (int i = 0; i < list.Count; i++)
                        {
                            cmb_LineMode.Items.Add(list[i]);
                            Trace.WriteLine(list[i]);
                        }
                        cmb_LineMode.Text = p.GetValue();
                    }
                }

                this.cmb_LineMode.SelectedIndexChanged += new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
                this.cmb_LineSelector.SelectedIndexChanged += new System.EventHandler(this.cmb_LineSelector_SelectedIndexChanged);
                this.cmb_LineMode.SelectionChangeCommitted += new System.EventHandler(this.cmb_LineMode_SelectionChangeCommitted);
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
                this.cmb_LineMode.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
                this.cmb_LineSelector.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineSelector_SelectedIndexChanged);
                this.cmb_LineMode.SelectionChangeCommitted -= new System.EventHandler(this.cmb_LineMode_SelectionChangeCommitted);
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

        //LineSelector
        private void cmb_LineSelector_SelectedIndexChanged(object sender, EventArgs e)
        {
            string strValue = cmb_LineSelector.SelectedItem.ToString();
            using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("LineSelector")])
            {
                p.SetValue(strValue);
            }

            this.cmb_LineMode.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
            this.cmb_LineMode.SelectionChangeCommitted -= new System.EventHandler(this.cmb_LineMode_SelectionChangeCommitted);
            m_LineModeValue = string.Empty;
            //LineMode
            {
                cmb_LineMode.Items.Clear();
                using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("LineMode")])
                {
                    Trace.WriteLine(string.Format("LineMode value: {0}", p.GetValue()));
                    List<string> list = new List<string>();
                    list = p.GetAllValues();
                    for (int i = 0; i < list.Count; i++)
                    {
                        cmb_LineMode.Items.Add(list[i]);
                        Trace.WriteLine(list[i]);
                    }
                    cmb_LineMode.Text = p.GetValue();
                }
            }
            this.cmb_LineMode.SelectedIndexChanged += new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
            this.cmb_LineMode.SelectionChangeCommitted += new System.EventHandler(this.cmb_LineMode_SelectionChangeCommitted);
        }

        //LineMode
        private void cmb_LineMode_SelectedIndexChanged(object sender, EventArgs e)
        {
            string strValue = cmb_LineMode.SelectedItem.ToString();
            using (IEnumParameter p = m_dev.ParameterCollection[new EnumName("LineMode")])
            {
                if(!p.SetValue(strValue))
                {
                    MessageBox.Show(string.Format("set LineMode fail, value:{0}", strValue));

                    //当前值设置失败，将cmb_LineMode的值返回修改前的值，与实际情况保持一致
                    if (!string.IsNullOrEmpty(m_LineModeValue))
                    {
                        this.cmb_LineMode.SelectedIndexChanged -= new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
                        cmb_LineMode.Text = m_LineModeValue;
                        this.cmb_LineMode.SelectedIndexChanged += new System.EventHandler(this.cmb_LineMode_SelectedIndexChanged);
                    }
                }
            }
        }

        private void cmb_LineMode_SelectionChangeCommitted(object sender, EventArgs e)
        {
            m_LineModeValue = cmb_LineMode.Text;
        }
    }
}
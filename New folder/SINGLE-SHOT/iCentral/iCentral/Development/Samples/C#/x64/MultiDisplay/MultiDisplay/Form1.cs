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

namespace MultiDisplay
{
    public partial class Form1 : Form
    {
        List<PictureBox> pictureboxList = new List<PictureBox>();  //PictureBox列表
        DHCamera[] cameraList;          // 相机数组
        const int CameraNumMax = 4;     // 最大支持相机个数
        int findCameraNum = 0;          // 发现的相机个数

        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Shown(object sender, EventArgs e)
        {
            btnClose.Enabled = false;

            pictureboxList.Add(pbImage1);
            pictureboxList.Add(pbImage2);
            pictureboxList.Add(pbImage3);
            pictureboxList.Add(pbImage4);

            cameraList = new DHCamera[CameraNumMax];
            for (int i = 0; i < CameraNumMax; i++)
            {
                cameraList[i] = new DHCamera();
            }
        }

        // 开始码流 
        // start grabbing 
        private void btnOpen_Click(object sender, EventArgs e)
        {
            // 设备搜索 
            // device search 
            List<IDeviceInfo> li = Enumerator.EnumerateDevices();
            findCameraNum = li.Count;

            for (int i = 0; i < CameraNumMax; i++)
            {
                if (i < findCameraNum)
                {
                    if (cameraList[i].Open(i, pictureboxList[i]))
                    {
                        btnOpen.Enabled = false;
                        btnClose.Enabled = true;
                    }
                }
            }
        }

        // 停止码流 
        // stop grabbing 
        private void btnClose_Click(object sender, EventArgs e)
        {
            for (int i = 0; i < CameraNumMax; i++)
            {
                if (i < findCameraNum)
                {
                    if (cameraList[i].Close())
                    {
                        btnOpen.Enabled = true;
                        btnClose.Enabled = false;
                    }
                }
            }
        }

        // 窗口关闭 
        // Window Closed 
        protected override void OnClosed(EventArgs e)
        {
            for (int i = 0; i < CameraNumMax; i++)
            {
                cameraList[i].Dispose();
            }

            base.OnClosed(e);
        }
    }
}

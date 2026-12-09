using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using ThridLibray;
using System.Drawing;
using System.Drawing.Imaging;

namespace SaveImage
{
    static class Program
    {
        private static IDevice m_dev;
        private const string SdkFilePath = @".\ImageConvert.dll";
        private static string m_binSavePath = System.Environment.CurrentDirectory + @"\Bins";
        private static string m_bitMapSavePath = System.Environment.CurrentDirectory + @"\BitMaps";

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

        public enum CameraType
        {
            typeGigeCamera = 0,						///< \~chinese GIGE相机				\~english GigE Vision Camera
            typeU3vCamera = 1,						///< \~chinese USB3.0相机			\~english USB3.0 Vision Camera
            typeCLCamera = 2,						///< \~chinese CAMERALINK 相机		\~english Cameralink camera
            typePCIeCamera = 3,						///< \~chinese PCIe相机				\~english PCIe Camera
            typeUndefinedCamera = 255				///< \~chinese 未知类型				\~english Undefined Camera
        }

        static void Main()
        {
            try
            {
                // 设备搜索 
                // device search 
                List<IDeviceInfo> li = Enumerator.EnumerateDevices();
                if (li.Count == 0)
                {
                    Console.WriteLine("no camera");
                    Console.ReadKey();
                    return;
                }

                // 打印相机基本信息（序号,类型,制造商信息,型号,序列号,用户自定义ID,IP地址） 
                // Print camera info (Index, Type, Vendor, Model, Serial number, DeviceUserID, IP Address) 
                DisplayDeviceInfo(li);

                // 选择需要连接的相机 
                // Select one camera to connect to  
                Int32 nDevIndex = 0;
                Console.Write("Please input the camera index:");
                while (true)
                {
                    try
                    {
                        nDevIndex = Convert.ToInt32(Console.ReadLine());
                    }
                    catch
                    {
                        Console.Write("Input invalid! Please input the camera index: ");
                        continue;
                    }
                    if (nDevIndex > li.Count || nDevIndex < 1)
                    {
                        Console.Write("Input invalid! Please input the camera index: ");
                        continue;
                    }
                    break;
                }

                // 获取选择的设备 
                // get the selected device 
                m_dev = Enumerator.GetDeviceByIndex(nDevIndex - 1);

                // 打开设备 
                // open device 
                if (!m_dev.Open())
                {
                    Console.WriteLine("Open camera failed");
                    Console.ReadKey();
                    return;
                }

                // 开启码流 
                // start grabbing 
                if (!m_dev.StreamGrabber.Start(GrabStrategyEnum.grabStrartegySequential, GrabLoop.ProvidedByUser))
                {
                    Console.WriteLine("Start grabbing failed");
                    Console.ReadKey();
                    return;
                }

                //取图
                //get frame 
                IFrameRawData data;
                if (!m_dev.WaitForFrameTriggerReady(out data, 1000))
                {
                    Console.WriteLine("Get frame failed");
                    Console.ReadKey();
                    return;
                }

                //保存bin文件
                //save bin file
                if (!SaveToBin(data))
                {
                    Console.WriteLine("Save Bin failed");
                    Console.ReadKey();
                    return;
                }

                //保存bitmap文件
                //save to bitmap
                if (!SaveToBitmap(data))
                {
                    Console.WriteLine("Save Bitmap failed");
                    Console.ReadKey();
                    return;
                }

                Console.WriteLine("Save image Successfully");

                // 必须调用Dispose()主动释放驱动缓存
                // Must call Dispose() to actively release the driver cache                    
                data.Dispose();

                // 停止拉流 
                // Stop grabbing 
                if (!m_dev.ShutdownGrab())
                {
                    Console.WriteLine("Stop grabbing failed");
                    Console.ReadKey();
                    return;
                }

                // 关闭相机
                // Close camera 
                if (!m_dev.Close())
                {
                    Console.WriteLine("Close camera failed");
                    Console.ReadKey();
                    return;
                }

                if (m_dev != null)
                {
                    m_dev.Dispose();
                    m_dev = null;
                }

                Console.WriteLine("Press enter to exit");
                Console.ReadKey();
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
            }
        }

        // ***********开始： 这部分处理与SDK操作相机无关，用于显示设备列表 ***********
        // ***********BEGIN: These functions are not related to API call and used to display device info***********
        static void DisplayDeviceInfo(List<IDeviceInfo> li)
        {
            IDeviceInfo DevInfo;
            string deviceinfostr;

            // 打印Title行 
            // Print title line 
            Console.WriteLine("\nIdx Type Vendor     Model      S/N             DeviceUserID    IP Address    \n");
            Console.WriteLine("------------------------------------------------------------------------------");

            for (int cameraIndex = 0; cameraIndex < li.Count; cameraIndex++)
            {
                DevInfo = li[cameraIndex];
                deviceinfostr = string.Empty;
                // 设备列表的相机索引  最大表示字数：3
                // Camera index in device list, display in 3 characters 
                deviceinfostr += (cameraIndex + 1).ToString();
                for (int i = 0; i < 4 - (cameraIndex + 1).ToString().Length; i++)
                {
                    deviceinfostr += " ";
                }
                // 相机的设备类型（GigE，U3V，CL，PCIe）
                // Camera type 
                switch ((CameraType)DevInfo.DeviceType)
                {
                    case CameraType.typeGigeCamera: deviceinfostr += "GigE "; break;
                    case CameraType.typeU3vCamera: deviceinfostr += "U3V  "; break;
                    case CameraType.typeCLCamera: deviceinfostr += "CL   "; break;
                    case CameraType.typePCIeCamera: deviceinfostr += "PCIe "; break;
                    default: deviceinfostr += "      "; break;
                }

                // 制造商信息  最大表示字数：10 
                // Camera vendor name, display in 10 characters 
                string vendorname;
                if (DevInfo.Vendor.Length > 10)
                {
                    vendorname = DevInfo.Vendor;
                    vendorname = vendorname.Substring(0, 7);
                    vendorname = vendorname + "...";
                }
                else
                {
                    vendorname = DevInfo.Vendor;
                }
                deviceinfostr += vendorname;
                for (int i = 0; i <= 10 - vendorname.Length; i++)
                {
                    deviceinfostr += " ";
                }

                // 相机的型号信息 最大表示字数：10 
                // Camera model name, display in 10 characters 
                string modelname;
                if (DevInfo.Model.Length > 10)
                {
                    modelname = DevInfo.Model;
                    modelname = modelname.Substring(0, 7);
                    modelname = modelname + "...";
                }
                else
                {
                    modelname = DevInfo.Model;
                }
                deviceinfostr += modelname;
                for (int i = 0; i <= 10 - modelname.Length; i++)
                {
                    deviceinfostr += " ";
                }


                // 相机的序列号 最大表示字数：15 
                // Camera serial number, display in 15 characters 
                deviceinfostr += DevInfo.SerialNumber;
                for (int i = 0; i <= 15 - DevInfo.SerialNumber.Length; i++)
                {
                    deviceinfostr += " ";
                }

                // 自定义用户ID 最大表示字数：15 
                // Camera user id, display in 15 characters 
                string cameraname;
                if (DevInfo.Name.Length > 15)
                {
                    cameraname = DevInfo.Name;
                    cameraname = cameraname.Substring(0, 12);
                    cameraname = cameraname + "...";
                }
                else
                {
                    cameraname = DevInfo.Name;
                }
                deviceinfostr += DevInfo.Name;
                for (int i = 0; i <= 15 - cameraname.Length; i++)
                {
                    deviceinfostr += " ";
                }

                // GigE相机时获取IP地址 
                // IP address of GigE camera 
                if ((CameraType)DevInfo.DeviceType == CameraType.typeGigeCamera)
                {
                    IGigeDeviceInfo gigeDeviceInfo = Enumerator.GigeCameraInfo(cameraIndex);
                    deviceinfostr += gigeDeviceInfo.IpAddress;
                }

                Console.WriteLine(deviceinfostr);
            }

            return;
        }

        //保存为bin文件
        //Save to Bin
        static bool SaveToBin(IFrameRawData frame)
        {
            byte[] pBuffer = new byte[frame.RawSize];
            Marshal.Copy(frame.RawData, pBuffer, 0, frame.RawSize);
            if (!System.IO.Directory.Exists(m_binSavePath))
            {
                System.IO.Directory.CreateDirectory(m_binSavePath);
            }
            try
            {
                string binPath = m_binSavePath + @"\" + frame.BlockID + ".bin";
                using (Stream filePath = new FileStream(binPath, FileMode.Create))
                {
                    using (BinaryWriter sw = new BinaryWriter(filePath))        //建立二进制文件流
                    {
                        sw.Write(pBuffer);
                    }
                }
                Console.WriteLine(string.Format("Save bin Successfully!Save path is [{0}]", binPath));
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
                return false;
            }
            return true;
        }

        //保存为Bitmap
        //Save to Bitmap
        static bool SaveToBitmap(IFrameRawData frame)
        {
            Bitmap bitmap = null;
            if (!ConvertToBitmap(frame, ref bitmap))
            {
                return false;
            }
            if (!System.IO.Directory.Exists(m_bitMapSavePath))
            {
                System.IO.Directory.CreateDirectory(m_bitMapSavePath);
            }
            try
            {
                string imageName = m_bitMapSavePath + @"\" + frame.BlockID + ".bmp";
                bitmap.Save(imageName);
                bitmap.Dispose();
                Console.WriteLine(string.Format("Save bitmap Successfully!Save path is [{0}]", imageName));
            }
            catch (Exception exception)
            {
                Catcher.Show(exception);
                if (bitmap != null)
                {
                    bitmap.Dispose();
                }
                return false;
            }
            return true;
        }

        static bool ConvertToBitmap(IFrameRawData frame, ref Bitmap bitmap)
        {
            IntPtr pDstRGB;
            BitmapData bmpData;
            Rectangle bitmapRect = new Rectangle();

            //转目标内存
            var ImgSize = RGBFactory.EncodeLen(frame.Width, frame.Height, true);

            //当内存申请失败，返回false
            try
            {
                pDstRGB = Marshal.AllocHGlobal(ImgSize);
            }
            catch
            {
                frame.Dispose();
                return false;
            }
            if (pDstRGB == IntPtr.Zero)
            {
                frame.Dispose();
                return false;
            }

            // 转码参数
            IMGCNV_SOpenParam oParam = new IMGCNV_SOpenParam();
            oParam.width = frame.Width;
            oParam.height = frame.Height;
            oParam.paddingX = 0;
            oParam.paddingY = 0;
            oParam.dataSize = frame.RawSize;
            oParam.pixelForamt = (uint)frame.PixelFmt;

            int nDesDataSize = 0;
            int ret = IMGCNV_ConvertToBGR24_Ex(frame.RawData, ref oParam, pDstRGB, ref nDesDataSize, IMGCNV_EBayerDemosaic.IMGCNV_DEMOSAIC_NEAREST_NEIGHBOR);
            if (ret != 0)
            {
                // 转码出错
                frame.Dispose(); //释放驱动缓存
                return false;
            }

            // 用BGR24数据生成Bitmap
            bitmap = new Bitmap(frame.Width, frame.Height, PixelFormat.Format24bppRgb);

            bitmapRect.Height = bitmap.Height;
            bitmapRect.Width = bitmap.Width;
            bmpData = bitmap.LockBits(bitmapRect, ImageLockMode.ReadWrite, bitmap.PixelFormat);
            CopyMemory(bmpData.Scan0, pDstRGB, bmpData.Stride * bitmap.Height);
            bitmap.UnlockBits(bmpData);

            Marshal.FreeHGlobal(pDstRGB);

            return true;
        }
    }
}

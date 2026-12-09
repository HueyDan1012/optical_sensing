using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;

namespace Record
{
    public class RecordControl
    {

        private const string SdkFilePath = @".\RecordVideo.dll";
        private IntPtr m_RecordHandle;
        private bool m_IsRecording;

        /// <summary>
        /// 打开录像
        /// </summary>
        /// <param name="pHandle">
        /// 录像句柄
        /// </param>
        /// <param name="pRecoedParam">
        /// 打开录像句柄所需要的参数
        /// </param>
        /// <returns>成功返回0</returns>
        [DllImport(SdkFilePath, CallingConvention = CallingConvention.StdCall)]
        public static extern int openRecord(ref RECORD_RecordParam pRecoedParam, ref IntPtr pHandle);

        /// <summary>
        /// 录制一帧录像
        /// </summary>
        /// <param name="handle">
        /// 录像句柄
        /// </param>
        /// <param name="pFrameInfo">
        /// 录制一帧图像所需要的参数
        /// </param>
        /// <returns>成功返回0</returns>
        [DllImport(SdkFilePath, CallingConvention = CallingConvention.StdCall)]
        public static extern int inputOneFrame(IntPtr handle, ref RECORD_SFrameInfo pFrameInfo);

        /// <summary>
        /// 关闭录像
        /// </summary>
        /// <param name="handle">
        /// 录像句柄
        /// </param>
        /// <returns>成功返回0</returns>
        [DllImport(SdkFilePath, CallingConvention = CallingConvention.StdCall)]
        public static extern int closeRecord(IntPtr handle);

        /// <summary>
        /// 打开录像句柄所需参数
        /// </summary>
        [Serializable]
        [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
        public struct RECORD_RecordParam
        {
            public uint width;                                ///< 图像宽 Image width
            public uint height;                               ///< 图像高 Image Height
            public float frameRate;                           ///<帧率(大于0) frame rate(greater than 0)
            public uint quality;                              ///视频质量(1-100) video quality(1-100)
            public RECORD_EVideoFormatType recordFmtType;     ///< 视频格式 video format                           
            public IntPtr recordFilePath;                     ///< 保存路径 save path

            [MarshalAs(UnmanagedType.ByValArray, SizeConst = 26, ArraySubType = UnmanagedType.U4)]
            public uint[] nReserved;                          ///< 预留 Reserved
        }

        /// <summary>
        /// 视频格式
        /// </summary>
        public enum RECORD_EVideoFormatType
        {
            RECORD_VIDEO_FMT_AVI = 0,               ///< avi格式 format avi
            RECORD_VIDEO_FMT_NOT_SUPPORT = 255      ///< 不支持 Not support
        }

        /// <summary>
        /// 录制一帧图像所需要的参数
        /// </summary>
        [Serializable]
        [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
        public struct RECORD_SFrameInfo
        {
            public IntPtr pData;                              ///< 图像数据指针 Image data pointer
            public uint size;                                 ///< 图像的长度 Size of image
            public uint paddingX;                             ///<图像宽填充 Padding X
            public uint paddingY;                             ///图像高填充 Padding Y
            public int pixelformat;                           ///< 图像格式 Image format

            [MarshalAs(UnmanagedType.ByValArray, SizeConst = 27, ArraySubType = UnmanagedType.U4)]
            public uint[] nReserved;                          ///< 预留 Reserved
        }

        public RecordControl()
        {
            m_RecordHandle=IntPtr.Zero;
        }

        public int OpenRecord(ref RECORD_RecordParam pRecoedParam)
        {
            int result = openRecord(ref pRecoedParam, ref m_RecordHandle);
            if(result == 0)
            {
                m_IsRecording = true;
            }
            return result;
        }

        public int AddRecordFrame(ref RECORD_SFrameInfo pFrameInfo)
        {
            return inputOneFrame(m_RecordHandle, ref pFrameInfo);
        }

        public int CloseRecord()
        {
            int result = closeRecord(m_RecordHandle);
            if(result ==0 )
            {
                m_IsRecording = false;
                m_RecordHandle = IntPtr.Zero;
            }
            return result;
        }

        public bool IsRecording
        {
            get { return m_IsRecording; }
        }
    }
}

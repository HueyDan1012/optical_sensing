/// \file
/// \~chinese
/// \brief 录像示例
/// \example Record.cpp
/// \~english
/// \brief record sample
/// \example Record.cpp

//**********************************************************************
// 本Demo为简单演示SDK的使用，没有附加修改相机IP的代码，在运行之前，请使
// 用相机客户端修改相机IP地址的网段与主机的网段一致。                 
// This Demo shows how to use GenICam API(C) to write a simple program.
// Please make sure that the camera and PC are in the same subnet before running the demo.
// If not, you can use camera client software to modify the IP address of camera to the same subnet with PC. 
//**********************************************************************
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <Windows.h>
#include <process.h>
#include "IMVApi.h"

unsigned __stdcall frameGrabbingProc(void* pUserData)
{
	int i = 0;
	uint64_t imageCount = 0;
	int ret = IMV_OK;
	IMV_HANDLE devHandle = (IMV_HANDLE*)pUserData;
	IMV_Frame frame;
	IMV_RecordFrameInfoParam stRecordFrameInfoParam;

	if (!devHandle)
	{
		return 0;
	}

	for (i = 0; i < 200; i++)
	{
		// 获取一帧图像
		// Get a frame image
		ret = IMV_GetFrame(devHandle, &frame, 500);
		if (IMV_OK != ret)
		{
			printf("Get frame failed! ErrorCode[%d]\n", ret);
			continue;
		}

		memset(&stRecordFrameInfoParam, 0, sizeof(stRecordFrameInfoParam));
		stRecordFrameInfoParam.pData = frame.pData;
		stRecordFrameInfoParam.nDataLen = frame.frameInfo.size;
		stRecordFrameInfoParam.nPaddingX = frame.frameInfo.paddingX;
		stRecordFrameInfoParam.nPaddingY = frame.frameInfo.paddingY;
		stRecordFrameInfoParam.ePixelFormat = frame.frameInfo.pixelFormat;

		// 录制一帧图像
		// record one frame
		ret = IMV_InputOneFrame(devHandle, &stRecordFrameInfoParam);
		if (IMV_OK == ret)
		{
			printf("record frame %llu successfully!\n", ++imageCount);
		}
		else
		{
			printf("record failed! ErrorCode[%d]\n", ret);
		}

		// 释放图像缓存
		// Free image buffer
		ret = IMV_ReleaseFrame(devHandle, &frame);
		if (IMV_OK != ret)
		{
			printf("Release frame failed! ErrorCode[%d]\n", ret);
		}
	}

	return 0;
}

// ***********开始： 这部分处理与SDK操作相机无关，用于显示设备列表 ***********
// ***********BEGIN: These functions are not related to API call and used to display device info***********
static void displayDeviceInfo(IMV_DeviceList deviceInfoList)
{
	IMV_DeviceInfo*	pDevInfo = NULL;
	unsigned int cameraIndex = 0;
	char vendorNameCat[11];
	char cameraNameCat[16];

	// 打印Title行 
	// Print title line 
	printf("\nIdx Type Vendor     Model      S/N             DeviceUserID    IP Address    \n");
	printf("------------------------------------------------------------------------------\n");

	for (cameraIndex = 0; cameraIndex < deviceInfoList.nDevNum; cameraIndex++)
	{
		pDevInfo = &deviceInfoList.pDevInfo[cameraIndex];
		// 设备列表的相机索引  最大表示字数：3
		// Camera index in device list, display in 3 characters 
		printf("%-3d", cameraIndex + 1);

		// 相机的设备类型（GigE，U3V，CL，PCIe）
		// Camera type 
		switch (pDevInfo->nCameraType)
		{
		case typeGigeCamera:printf(" GigE"); break;
		case typeU3vCamera:printf(" U3V "); break;
		case typeCLCamera:printf(" CL  "); break;
		case typePCIeCamera:printf(" PCIe"); break;
		default:printf("     "); break;
		}

		// 制造商信息  最大表示字数：10 
		// Camera vendor name, display in 10 characters 
		if (strlen(pDevInfo->vendorName) > 10)
		{
			memcpy(vendorNameCat, pDevInfo->vendorName, 7);
			vendorNameCat[7] = '\0';
			strcat(vendorNameCat, "...");
			printf(" %-10.10s", vendorNameCat);
		}
		else
		{
			printf(" %-10.10s", pDevInfo->vendorName);
		}

		// 相机的型号信息 最大表示字数：10 
		// Camera model name, display in 10 characters 
		printf(" %-10.10s", pDevInfo->modelName);

		// 相机的序列号 最大表示字数：15 
		// Camera serial number, display in 15 characters 
		printf(" %-15.15s", pDevInfo->serialNumber);

		// 自定义用户ID 最大表示字数：15 
		// Camera user id, display in 15 characters 
		if (strlen(pDevInfo->cameraName) > 15)
		{
			memcpy(cameraNameCat, pDevInfo->cameraName, 12);
			cameraNameCat[12] = '\0';
			strcat(cameraNameCat, "...");
			printf(" %-15.15s", cameraNameCat);
		}
		else
		{
			printf(" %-15.15s", pDevInfo->cameraName);
		}

		// GigE相机时获取IP地址 
		// IP address of GigE camera 
		if (pDevInfo->nCameraType == typeGigeCamera)
		{
			printf(" %s", pDevInfo->DeviceSpecificInfo.gigeDeviceInfo.ipAddress);
		}

		printf("\n");
	}

	return;
}

static char* trim(char* pStr)
{
	char* pDst = pStr;
	char* pTemStr = NULL;

	if (pDst != NULL)
	{
		pTemStr = pDst + strlen(pStr) - 1;
		while (*pDst == ' ')
		{
			pDst++;
		}
		while ((pTemStr > pDst) && (*pTemStr == ' '))
		{
			*pTemStr-- = '\0';
		}
	}

	return pDst;
}

static int isInputValid(char* pInpuStr)
{
	char numChar;
	char* pStr = pInpuStr;
	while (*pStr != '\0')
	{
		numChar = *pStr;
		if ((numChar > '9') || (numChar < '0'))
		{
			return -1;
		}
		pStr++;
	}

	return 0;
}

static unsigned int selectDevice(unsigned int cameraCnt)
{
	char inputStr[256];
	char* pTrimStr;
	int inputIndex = -1;
	int ret = -1;
	char* find = NULL;

	printf("\nPlease input the camera index: ");
	while (1)
	{
		memset(inputStr, 0, sizeof(inputStr));
		fgets(inputStr, sizeof(inputStr), stdin);
		// 清空输入缓存
		// clear flush
		fflush(stdin);

		// fgets比gets多吃一个换行符号，取出换行符号 
		// fgets eats one more line feed symbol than gets, and takes out the line feed symbol
		find = strchr(inputStr, '\n');
		if (find) { *find = '\0'; }

		pTrimStr = trim(inputStr);
		ret = isInputValid(pTrimStr);
		if (ret == 0)
		{
			inputIndex = atoi(pTrimStr);
			// 输入的序号从1开始 
			// Input index starts from 1 
			inputIndex -= 1;
			if ((inputIndex >= 0) && (inputIndex < (int)cameraCnt))
			{
				break;
			}
		}

		printf("Input invalid! Please input the camera index: ");
	}

	return (unsigned int)inputIndex;
}

// ***********结束： 这部分处理与SDK操作相机无关，用于显示设备列表 ***********
// ***********END: These functions are not related to API call and used to display device info***********

int main()
{
	int ret = IMV_OK;
	unsigned int cameraIndex = 0;
	int64_t nWidth = 0;
	int64_t nHeight = 0;
	IMV_HANDLE devHandle = NULL;
	HANDLE threadHandle = NULL;
	IMV_RecordParam stRecordParam;

	// 发现设备 
	// discover camera 
	IMV_DeviceList deviceInfoList;
	ret = IMV_EnumDevices(&deviceInfoList, interfaceTypeAll);
	if (IMV_OK != ret)
	{
		printf("Enumeration devices failed! ErrorCode[%d]\n", ret);
		getchar();
		return -1;
	}

	if (deviceInfoList.nDevNum < 1)
	{
		printf("no camera\n");
		getchar();
		return -1;
	}

	// 打印相机基本信息（序号,类型,制造商信息,型号,序列号,用户自定义ID,IP地址） 
	// Print camera info (Index, Type, Vendor, Model, Serial number, DeviceUserID, IP Address) 
	displayDeviceInfo(deviceInfoList);

	// 选择需要连接的相机 
	// Select one camera to connect to  
	cameraIndex = selectDevice(deviceInfoList.nDevNum);

	do
	{
		// 创建设备句柄
		// Create Device Handle
		ret = IMV_CreateHandle(&devHandle, modeByIndex, (void*)&cameraIndex);
		if (IMV_OK != ret)
		{
			printf("Create devHandle failed! ErrorCode[%d]\n", ret);
			break;
		}

		// 打开相机 
		// Connect to camera 
		ret = IMV_Open(devHandle);
		if (IMV_OK != ret)
		{
			printf("Open camera failed! ErrorCode[%d]\n", ret);
			break;
		}

		// 宽和高必须是2的整数倍
		// The width and height must be an integer multiple of 2.
		if (!IMV_FeatureIsValid(devHandle, "Width"))
		{
			printf("Width feature is invalid!\n");
			break;
		}

		ret = IMV_GetIntFeatureValue(devHandle, "Width", &nWidth);
		if (IMV_OK != ret)
		{
			printf("Get width feature value failed! ErrorCode[%d]\n", ret);
			break;
		}

		if (!IMV_FeatureIsValid(devHandle, "Height"))
		{
			printf("Height feature is invalid!\n");
			break;
		}

		ret = IMV_GetIntFeatureValue(devHandle, "Height", &nHeight);
		if (IMV_OK != ret)
		{
			printf("Get height feature value failed! ErrorCode[%d]\n", ret);
			break;
		}

		memset(&stRecordParam, 0, sizeof(stRecordParam));

		// 视频图像宽
		// video image width
		stRecordParam.nWidth = (unsigned int)nWidth;

		// 视频图像高
		// video image height
		stRecordParam.nHeight = (unsigned int)nHeight;

		// 帧率(大于0)。请设置成实际取流帧率。
		// frame rate(greater than 0). Please set to the actual streaming frame rate.
		stRecordParam.fFameRate = 20;

		// 视频质量(1-100)。参数越大，视频越清晰，但体积也越大。
		// video quality(1-100). The larger the parameter, the clearer the video, but the larger the volume.
		stRecordParam.nQuality = 30;

		// 视频格式
		// video format
		stRecordParam.recordFormat = typeVideoFormatAVI;

		// 如果是绝对路径，例如"D:/Test/Record.avi"，请确保路径确实存在。
		// if it is a full path like "D:/Test/Record.avi", please make sure that the path does exist.
		stRecordParam.pRecordFilePath = (const char*)"record.avi";

		// 打开录像句柄
		// open the record handle
		ret = IMV_OpenRecord(devHandle, &stRecordParam);
		if (IMV_OK != ret)
		{
			// 如果打开失败，请用管理权限执行
			// If opefailed, Run as Administrator
			printf("OpenRecord failed! ErrorCode[%d]\n", ret);
			break;
		}

		// 开始拉流 
		// Start grabbing 
		ret = IMV_StartGrabbing(devHandle);
		if (IMV_OK != ret)
		{
			printf("Start grabbing failed! ErrorCode[%d]\n", ret);
			// 关闭录像句柄
			// close the record handle
			IMV_CloseRecord(devHandle);
			break;
		}

		// 创建拉流线程 
		// Create frame grabbing thread 
		threadHandle = (HANDLE)_beginthreadex(NULL,
			0,
			frameGrabbingProc,
			(void*)devHandle,
			CREATE_SUSPENDED,
			NULL);

		if (!threadHandle)
		{
			printf("Failed to create getFrame thread!\n");
			// 关闭录像句柄
			// close the record handle
			IMV_CloseRecord(devHandle);
			break;
		}

		// 启动拉流线程 
		// Start grabbing thread 
		ResumeThread(threadHandle);
		// 等待退出录像线程 
		// Waiting exit record thread 
		WaitForSingleObject(threadHandle, INFINITE);
		CloseHandle(threadHandle);

		// 关闭录像句柄
		// close the record handle
		IMV_CloseRecord(devHandle);

		// 停止拉流 
		// Stop grabbing 
		ret = IMV_StopGrabbing(devHandle);
		if (IMV_OK != ret)
		{
			printf("Stop grabbing failed! ErrorCode[%d]\n", ret);
			break;
		}

		// 关闭相机
		// Close camera 
		ret = IMV_Close(devHandle);
		if (IMV_OK != ret)
		{
			printf("Close camera failed! ErrorCode[%d]\n", ret);
			break;
		}
	} while (false);

	if (devHandle != NULL)
	{
		// 销毁设备句柄
		// Destroy Device Handle
		IMV_DestroyHandle(devHandle);
	}

	printf("Press enter key to exit...\n");
	getchar();

	return 0;
}
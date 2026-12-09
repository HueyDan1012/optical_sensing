# Khai báo các modul/thư viện sử dụng:
import cv2 # thư viện/ modul xử lý ảnh 
import time
import os # thư viện/modul liên quan tới hệ điều hành
import clr # thư viện/modul pythonnet liên quan tới hệ điều hành
import numpy as np # thư viện/modul numpy sử dụng để tính toán ma trận -> cụ thể hơn là để dùng cho việc lưu và trừ ảnh

import camsApi # thư viện/modul được sử dụng để thao tác với camera -> nâng cấp từ MVSDK và ImageConvert

from ctypes import * # thư viện ctpyes được sử dụng để xử lý các lệnh cần kiểu dữ liệu liên quan tới ngôn ngữ họ C

# Thư viện maplotlib sử dụng cho việc vẽ đồ thị 
from matplotlib.backends.backend_qt5agg import FigureCanvasQTAgg as FigureCanvas
from matplotlib.figure import Figure

# Thư viện PyQt5 sử dụng cho việc xây dựng giao diện chương trình
from PyQt5 import QtCore, QtGui, QtWidgets
from PyQt5.QtMultimediaWidgets import QCameraViewfinder
from PyQt5.QtMultimedia import QCamera, QCameraInfo
from PyQt5.QtCore import Qt, pyqtSlot
from PyQt5.QtGui import QImage, QPixmap
from PyQt5.QtWidgets import QApplication, QMainWindow, QSizePolicy, QVBoxLayout, QWidget

# Thư viện lấy ngày giờ phục vụ cho việc lưu ảnh 
from datetime import datetime
# Thư viện bàn phím
#import keyboard

# Thư viện để vẽ đồ thị 3D trong Matplotlib
from mpl_toolkits.mplot3d import Axes3D

# Thực hiện thêm các thư viện dạng Dynamic link library của động cơ phục vụ cho việc điều khiển
clr.AddReference("C:\Program Files\Thorlabs\Kinesis\Thorlabs.MotionControl.DeviceManagerCLI.dll")
clr.AddReference("C:\Program Files\Thorlabs\Kinesis\Thorlabs.MotionControl.GenericMotorCLI.dll")
clr.AddReference("C:\Program Files\Thorlabs\Kinesis\ThorLabs.MotionControl.KCube.DCServoCLI.dll")



# from Thorlabs.MotionControl.DeviceManagerCLI import *
# from Thorlabs.MotionControl.GenericMotorCLI import *
# from Thorlabs.MotionControl.GenericMotorCLI.ControlParameters import JogParametersBase
# from Thorlabs.MotionControl.KCube.DCServoCLI import *
# from sys import Decimal


# Các đường dẫn tới các file liên quan 
dirFile = r'C:\2D-SingleShot\Program_file'
dirImage = r'C:\2D-SingleShot\Images'
dirAutoImage = r'C:\2D-SingleShot\saveAutoImg'






# Giao diện chương trình
class Ui_MainWindow(object):
    
    
    
    
    # Khai báo các biến liên quan tới hệ thống:
    
    
    # 1. Các biến liên quan đến Camera:
    Cam_Connection = 0 # Biến biểu diễn sự kết nối với Camera
    
    Cam_IsOpened = False # Biến lưu trạng thái kết nối với Camera
    
    Cam_cnt = 0 # Biến đếm số lượng Camera được kết nối 
    
    Cam_List = [] # Danh sách lưu các Camera được kết nối 
    
    Camera = 0 # Biến thực hiện kết nối và lấy dữ liệu từ Camera
     
    et_value = 60 # Biến lưu giá trị thời gian phơi sáng của Camera (Exposure time)
    
    afr_value = 60 # Biến lưu giá trị số khung hình đọc trong 1 giây của Camera (Aquisition frame rate)
    
    gr_value = 100 # Biến lưu giá trị mức tăng sáng trực tiếp của ảnh (Gain raw)
    
    
    
    # 2. Các biến liên quan đến ảnh:
    img = 0 # Biến lưu dữ liệu hình ảnh hiển thị lên giao diện chương trình
    
    frame = 0 # Biến lưu dữ liệu thu được từ Camera bằng hàm đọc dữ liệu trong thư viện camApi
    
    gray_frame = 0 # Biến lưu hình ảnh xám chuyển đổi từ ảnh thu được từ Camera
    
    background = np.zeros((1200, 1920, 3)) # Khởi tạo ma trận hình ảnh để lưu giá trị ảnh nền cho phép trừ nền thủ công (Manual Numpy và OpenCV)
    
    element = 0 # Biến đóng vai trò làm ma trận mặt nạ (kernel) cho quá trình co ảnh (erode) và giãn ảnh (dilate)
    
    index_img = 0 # Biến đếm thứ tự ảnh đơn chụp được qua phần chạy thử 1 bước (test 1 step)
    
    index_autoimg = 0 # Biến đếm thứ tự trong quá trình chạy tự động (auto mode)
    
    h = 0 # Biến lưu giá trị chiều cao của ảnh 
    
    w = 0 # Biến lưu giá trị chiều ngang của ảnh
    
    
    
    # 3. Các biến liên quan tới động cơ:
    # DeviceManagerCLI.BuildDeviceList() # Khởi tạo danh sách các thiết bị (động cơ, bộ điều khiển) được kết nối

    controller_serial_number = str('27257677') # Biến lưu mã số của bộ điều khiển động cơ để thực hiện kết nối

    # controller = KCubeDCServo.CreateKCubeDCServo(controller_serial_number) # Khởi tạo bộ điều khiển với mã số đã được khai báo

    config = 0 # Khởi tạo biến lưu các cấu hình dành cho bộ điều khiển và động cơ

    jog_params = 0 # Khởi tạo biến để lấy các giá trị cho chế độ chạy bước (jog mode)

    step_size = 0.5 # Khởi tạo giá trị của bước chạy

    max_velo = 2.4 # Khởi tạo giá trị vận tốc lớn nhất của động cơ

    accel = 1.5 # Khởi tạo giá trị gia tốc của đọng cơ

    
    
    # 4. Các biến liên quan tới các nút trên giao diện:
    title_SubtractButton = 'Subtract' # Biến lưu tiêu đề của nút Subtract
    
    title_ExportButton = 'Export charts' # Biến lưu tiêu đề của nút Export plot
    
    title_Take_save_img_Button = 'Take and save Image' # Biến lưu tiêu đề nút Take and save image
    
    index_SaveBackgroundButton = 0 # Biến lưu số lần bấm nút Save Background
    
    index_SubtractButton = 0 # Biến lưu số lần bấm nút Subtract phục vụ cho việc trừ ảnh 
    
    index_ExportButton = 0 # Biến lưu số lần bấm nút Export
    
    index_Gray = 0 # biến liên quan tới chuyển đổi ảnh xám 
    
    index_SBButton = 0 # Biến lưu số lần bấm nút Subtract để phục vụ cho việc thay đổi tên nút
    
    index_Take_save_img_Button = 0 # Biến lưu số lần bấm nút Take and Save Image
    
    # 5. Các biến liên quan tới đồ thị vẽ trên giao diện:
    
    # Các biến lưu thông tin đồ thị 
    canvas1 = 0 # Biến lưu thông tin đồ thị của đường ngang thứ nhất
    
    canvas2 = 0 # Biến lưu thông tin đồ thị của đường ngang thứ hai 
    
    # Các biến lưu tọa độ phục vụ cho việc vẽ đồ thị 
    # Giá trị hoành độ của 2 điểm sử dụng vẽ đường theo phương dọc 
    x1 = 0 
    x2 = 0 
    # Giá trị tung độ của 2 điểm sử dụng để vẽ đường theo phương ngang 
    y1 = 0 
    y2 = 0 
    
    # Giá trị tọa độ của các điểm sử dụng để vẽ đường thẳng trên ảnh 
    # Đường ngang thứ 1
    Point1_Horline1 = (0, 0)
    Point2_Horline1 = (0, 0)
    
    # Đường ngang thứ 2 
    Point1_Horline2 = (0, 0)
    Point2_Horline2 = (0, 0)
    
    # Đường dọc thứ 1
    Point1_Verline1 = (0, 0)
    Point2_Verline1 = (0, 0)
    
    # Đường dọc thứ 2
    Point1_Verline2 = (0, 0)
    Point2_Verline2 = (0, 0)
    
    
    # Thiết lập độ dày các đường thẳng
    thick_Horline1 = 1 
    thick_Horline2 = 1 
    thick_Verline1 = 1 
    thick_Verline2 = 1 
    
    
    
    
    # Hàm khởi tạo giao diện
    def setupUi(self, MainWindow):
        
        # Tạo ra cửa sổ của giao diện với tên MainWWindow, Kích cỡ ngang x dọc = 1482 x 925
        MainWindow.setObjectName("MainWindow")
        MainWindow.resize(1482, 925)
        
        self.centralwidget = QtWidgets.QWidget(MainWindow)
        self.centralwidget.setObjectName("centralwidget")
        self.centralwidget.setStyleSheet("background-color: white;")
        
        # ô Cămera
        self._CameraBox_ = QtWidgets.QGroupBox(self.centralwidget)
        self._CameraBox_.setGeometry(QtCore.QRect(10, 10, 831, 671))
        self._CameraBox_.setObjectName("_CameraBox_")
        

        self._CamFrame_ = QtWidgets.QGroupBox(self._CameraBox_)
        self._CamFrame_.setGeometry(QtCore.QRect(20, 20, 791, 491))
        self._CamFrame_.setObjectName("_CamFrame_")
        
        
        self._FrameLim2 = QtWidgets.QFrame(self._CamFrame_)
        self._FrameLim2.setGeometry(QtCore.QRect(90, 40, 600, 40))
        self._FrameLim2.setFrameShape(QtWidgets.QFrame.HLine)
        self._FrameLim2.setFrameShadow(QtWidgets.QFrame.Sunken)
        self._FrameLim2.setObjectName("_FrameLim2")
        
        self._FrameLim3 = QtWidgets.QFrame(self._CamFrame_)
        self._FrameLim3.setGeometry(QtCore.QRect(680, 60, 20, 375))
        self._FrameLim3.setFrameShape(QtWidgets.QFrame.VLine)
        self._FrameLim3.setFrameShadow(QtWidgets.QFrame.Sunken)
        self._FrameLim3.setObjectName("_FrameLim3")
        
        self._FrameLim4 = QtWidgets.QFrame(self._CamFrame_)
        self._FrameLim4.setGeometry(QtCore.QRect(90, 420, 600, 31))
        self._FrameLim4.setFrameShape(QtWidgets.QFrame.HLine)
        self._FrameLim4.setFrameShadow(QtWidgets.QFrame.Sunken)
        self._FrameLim4.setObjectName("_FrameLim4")
        
        self._FrameLim1 = QtWidgets.QFrame(self._CamFrame_)
        self._FrameLim1.setGeometry(QtCore.QRect(80, 60, 20, 375))
        self._FrameLim1.setFrameShape(QtWidgets.QFrame.VLine)
        self._FrameLim1.setFrameShadow(QtWidgets.QFrame.Sunken)
        self._FrameLim1.setObjectName("_FrameLim1")
        
        self._CamCap = QtWidgets.QLabel(self._CamFrame_)
        self._CamCap.setGeometry(QtCore.QRect(90, 60, 600, 375))
        self._CamCap.setText("")
        self._CamCap.setObjectName("_CamCap")
        
        self._HorSlide1 = QtWidgets.QSlider(self._CamFrame_)
        self._HorSlide1.setGeometry(QtCore.QRect(90, 440, 601, 22))
        self._HorSlide1.setMaximum(1919)
        self._HorSlide1.setOrientation(QtCore.Qt.Horizontal)
        self._HorSlide1.setObjectName("_HorSlide1")
        
        self.val_Horizontal1 = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Horizontal1.setGeometry(QtCore.QRect(310, 460, 61, 22))
        self.val_Horizontal1.setMaximum(1919)
        self.val_Horizontal1.setObjectName("val_Horizontal1")
        
        self._HorSlide2 = QtWidgets.QSlider(self._CamFrame_)
        self._HorSlide2.setGeometry(QtCore.QRect(90, 30, 601, 22))
        self._HorSlide2.setMaximum(1919)
        self._HorSlide2.setOrientation(QtCore.Qt.Horizontal)
        self._HorSlide2.setObjectName("_HorSlide2")
        
        self.val_Horizontal2 = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Horizontal2.setGeometry(QtCore.QRect(310, 10, 61, 22))
        self.val_Horizontal2.setMaximum(1919)
        self.val_Horizontal2.setObjectName("val_Horizontal2")
        
        self._VerSlide2 = QtWidgets.QSlider(self._CamFrame_)
        self._VerSlide2.setGeometry(QtCore.QRect(700, 60, 31, 381))
        self._VerSlide2.setMaximum(1199)
        self._VerSlide2.setOrientation(QtCore.Qt.Vertical)
        self._VerSlide2.setInvertedAppearance(True)
        self._VerSlide2.setObjectName("_VerSlide2")
        
        self.val_Vertical2 = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Vertical2.setGeometry(QtCore.QRect(730, 210, 51, 22))
        self.val_Vertical2.setMaximum(1199)
        self.val_Vertical2.setObjectName("val_Vertical2")
        
        self._VerSlide1 = QtWidgets.QSlider(self._CamFrame_)
        self._VerSlide1.setGeometry(QtCore.QRect(60, 60, 22, 371))
        self._VerSlide1.setMaximum(1199)
        self._VerSlide1.setOrientation(QtCore.Qt.Vertical)
        self._VerSlide1.setInvertedAppearance(True)
        self._VerSlide1.setObjectName("_VerSlide1")
        
        self.val_Vertical1 = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Vertical1.setGeometry(QtCore.QRect(10, 210, 51, 22))
        self.val_Vertical1.setMaximum(1199)
        self.val_Vertical1.setObjectName("val_Vertical1")
        
        self.xLine1 = QtWidgets.QLabel(self._CamFrame_)
        self.xLine1.setGeometry(QtCore.QRect(10, 190, 51, 21))
        self.xLine1.setObjectName("xLine1")
        
        self.thick_Ver1 = QtWidgets.QLabel(self._CamFrame_)
        self.thick_Ver1.setGeometry(QtCore.QRect(10, 250, 55, 16))
        self.thick_Ver1.setObjectName("thick_Ver1")
        
        self.val_Ver1Thick = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Ver1Thick.setGeometry(QtCore.QRect(10, 270, 51, 22))
        self.val_Ver1Thick.setMinimum(1)
        self.val_Ver1Thick.setObjectName("val_Ver1Thick")
        
        self.val_Hor1Thick = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Hor1Thick.setGeometry(QtCore.QRect(460, 460, 61, 22))
        self.val_Hor1Thick.setMinimum(1)
        self.val_Hor1Thick.setObjectName("val_Hor1Thick")
        
        self.yLine1 = QtWidgets.QLabel(self._CamFrame_)
        self.yLine1.setGeometry(QtCore.QRect(250, 460, 51, 20))
        self.yLine1.setObjectName("yLine1")
        
        self.xLine2 = QtWidgets.QLabel(self._CamFrame_)
        self.xLine2.setGeometry(QtCore.QRect(730, 190, 55, 16))
        self.xLine2.setObjectName("xLine2")
        
        self.thick_Ver2 = QtWidgets.QLabel(self._CamFrame_)
        self.thick_Ver2.setGeometry(QtCore.QRect(730, 250, 55, 16))
        self.thick_Ver2.setObjectName("thick_Ver2")
        
        self.val_Ver2Thick = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Ver2Thick.setGeometry(QtCore.QRect(730, 270, 51, 22))
        self.val_Ver2Thick.setMinimum(1)
        self.val_Ver2Thick.setObjectName("val_Ver2Thick")
        
        self.thick_Hor1 = QtWidgets.QLabel(self._CamFrame_)
        self.thick_Hor1.setGeometry(QtCore.QRect(410, 460, 55, 21))
        self.thick_Hor1.setObjectName("thick_Hor1")
        
        self.yLine2 = QtWidgets.QLabel(self._CamFrame_)
        self.yLine2.setGeometry(QtCore.QRect(250, 10, 55, 21))
        self.yLine2.setObjectName("yLine2")
        
        self.val_Hor2Thick = QtWidgets.QSpinBox(self._CamFrame_)
        self.val_Hor2Thick.setGeometry(QtCore.QRect(460, 10, 61, 22))
        self.val_Hor2Thick.setMinimum(1)
        self.val_Hor2Thick.setObjectName("val_Hor2Thick")
        
        self.thick_Hor2 = QtWidgets.QLabel(self._CamFrame_)
        self.thick_Hor2.setGeometry(QtCore.QRect(410, 10, 51, 21))
        self.thick_Hor2.setObjectName("thick_Hor2")
        
        self._SelectCam_ = QtWidgets.QGroupBox(self._CameraBox_)
        self._SelectCam_.setGeometry(QtCore.QRect(20, 520, 141, 141))
        self._SelectCam_.setObjectName("_SelectCam_")
        
        self._DeviceLabel_ = QtWidgets.QLabel(self._SelectCam_)
        self._DeviceLabel_.setGeometry(QtCore.QRect(10, 20, 111, 21))
        self._DeviceLabel_.setObjectName("_DeviceLabel_")
        
        self._CamName_ = QtWidgets.QComboBox(self._SelectCam_)
        self._CamName_.setGeometry(QtCore.QRect(10, 50, 121, 71))
        self._CamName_.setObjectName("_CamName_")
        
        self._ActWCam_ = QtWidgets.QGroupBox(self._CameraBox_)
        self._ActWCam_.setGeometry(QtCore.QRect(170, 520, 151, 141))
        self._ActWCam_.setObjectName("_ActWCam_")
        
        self._StartCapButton_ = QtWidgets.QPushButton(self._ActWCam_)
        self._StartCapButton_.setGeometry(QtCore.QRect(20, 20, 111, 51))
        self._StartCapButton_.setObjectName("_StartCapButton_")
        
        self._StopCapButton_ = QtWidgets.QPushButton(self._ActWCam_)
        self._StopCapButton_.setGeometry(QtCore.QRect(20, 80, 111, 51))
        self._StopCapButton_.setObjectName("_StopCapButton_")
        
        self._SubtractBox_ = QtWidgets.QGroupBox(self._CameraBox_)
        self._SubtractBox_.setGeometry(QtCore.QRect(490, 520, 321, 141))
        self._SubtractBox_.setObjectName("_SubtractBox_")
        
        self._SaveBackgroundButton_ = QtWidgets.QPushButton(self._SubtractBox_)
        self._SaveBackgroundButton_.setGeometry(QtCore.QRect(180, 20, 111, 51))
        self._SaveBackgroundButton_.setObjectName("_SaveBackgroundButton_")
        
        self._BSMethod_ = QtWidgets.QComboBox(self._SubtractBox_)
        self._BSMethod_.setGeometry(QtCore.QRect(20, 40, 131, 31))
        self._BSMethod_.setObjectName("_BSMethod_")
        self._BSMethod_.addItem("")
        self._BSMethod_.addItem("")
        self._BSMethod_.addItem("")
        self._BSMethod_.addItem("")
        
        self._MethodLabel_ = QtWidgets.QLabel(self._SubtractBox_)
        self._MethodLabel_.setGeometry(QtCore.QRect(20, 20, 55, 16))
        self._MethodLabel_.setObjectName("_MethodLabel_")
        
        self._SubtractButton_ = QtWidgets.QPushButton(self._SubtractBox_)
        self._SubtractButton_.setGeometry(QtCore.QRect(180, 80, 111, 51))
        self._SubtractButton_.setObjectName("_SubtractButton_")
        
        self._BlurLabel_ = QtWidgets.QLabel(self._SubtractBox_)
        self._BlurLabel_.setGeometry(QtCore.QRect(20, 80, 55, 16))
        self._BlurLabel_.setObjectName("_BlurLabel_")
        
        self.BlurBox = QtWidgets.QComboBox(self._SubtractBox_)
        self.BlurBox.setGeometry(QtCore.QRect(20, 100, 131, 31))
        self.BlurBox.setObjectName("BlurBox")
        self.BlurBox.addItem("")
        self.BlurBox.addItem("")
        self.BlurBox.addItem("")
        self.BlurBox.addItem("")
        
        self._DisplayBox_ = QtWidgets.QGroupBox(self._CameraBox_)
        self._DisplayBox_.setGeometry(QtCore.QRect(330, 520, 151, 141))
        self._DisplayBox_.setObjectName("_DisplayBox_")
        
        self._GrayButton_ = QtWidgets.QPushButton(self._DisplayBox_)
        self._GrayButton_.setGeometry(QtCore.QRect(20, 20, 111, 51))
        self._GrayButton_.setObjectName("_GrayButton_")
        
        self._ColorButton_ = QtWidgets.QPushButton(self._DisplayBox_)
        self._ColorButton_.setGeometry(QtCore.QRect(20, 80, 111, 51))
        self._ColorButton_.setObjectName("_ColorButton_")
        
        self._ControllerBox_ = QtWidgets.QGroupBox(self.centralwidget)
        self._ControllerBox_.setGeometry(QtCore.QRect(850, 460, 621, 411))
        self._ControllerBox_.setObjectName("_ControllerBox_")
        
        self._MotorValuesBox_ = QtWidgets.QGroupBox(self._ControllerBox_)
        self._MotorValuesBox_.setGeometry(QtCore.QRect(10, 20, 311, 271))
        self._MotorValuesBox_.setObjectName("_MotorValuesBox_")
        
        self._TravelValue_ = QtWidgets.QLabel(self._MotorValuesBox_)
        self._TravelValue_.setGeometry(QtCore.QRect(10, 30, 121, 21))
        self._TravelValue_.setObjectName("_TravelValue_")
        
        self._JogStep_ = QtWidgets.QLabel(self._MotorValuesBox_)
        self._JogStep_.setGeometry(QtCore.QRect(10, 70, 55, 21))
        self._JogStep_.setObjectName("_JogStep_")
        
        self.val_jogstep = QtWidgets.QLineEdit(self._MotorValuesBox_)
        self.val_jogstep.setGeometry(QtCore.QRect(80, 70, 151, 21))
        self.val_jogstep.setObjectName("val_jogstep")
        
        self._Velo_ = QtWidgets.QLabel(self._MotorValuesBox_)
        self._Velo_.setGeometry(QtCore.QRect(10, 110, 55, 21))
        self._Velo_.setObjectName("_Velo_")
        
        self._Accel_ = QtWidgets.QLabel(self._MotorValuesBox_)
        self._Accel_.setGeometry(QtCore.QRect(10, 150, 61, 21))
        self._Accel_.setObjectName("_Accel_")
        
        self.val_velo = QtWidgets.QLineEdit(self._MotorValuesBox_)
        self.val_velo.setGeometry(QtCore.QRect(80, 110, 151, 22))
        self.val_velo.setObjectName("val_velo")
        
        self.val_accel = QtWidgets.QLineEdit(self._MotorValuesBox_)
        self.val_accel.setGeometry(QtCore.QRect(80, 150, 151, 22))
        self.val_accel.setObjectName("val_accel")
        
        self.unit_jogstep = QtWidgets.QLabel(self._MotorValuesBox_)
        self.unit_jogstep.setGeometry(QtCore.QRect(250, 70, 21, 21))
        self.unit_jogstep.setObjectName("unit_jogstep")
        
        self.unit_velo = QtWidgets.QLabel(self._MotorValuesBox_)
        self.unit_velo.setGeometry(QtCore.QRect(250, 110, 41, 21))
        self.unit_velo.setObjectName("unit_velo")
        
        self.unit_accel = QtWidgets.QLabel(self._MotorValuesBox_)
        self.unit_accel.setGeometry(QtCore.QRect(250, 150, 51, 21))
        self.unit_accel.setObjectName("unit_accel")
        
        self._ResetButton_ = QtWidgets.QPushButton(self._MotorValuesBox_)
        self._ResetButton_.setGeometry(QtCore.QRect(160, 190, 141, 71))
        self._ResetButton_.setObjectName("_ResetButton_")
        
        self._ApplyButton_ = QtWidgets.QPushButton(self._MotorValuesBox_)
        self._ApplyButton_.setGeometry(QtCore.QRect(10, 190, 141, 71))
        self._ApplyButton_.setObjectName("_ApplyButton_")
        
        self._AutoModeBox_ = QtWidgets.QGroupBox(self._ControllerBox_)
        self._AutoModeBox_.setGeometry(QtCore.QRect(340, 20, 261, 271))
        self._AutoModeBox_.setObjectName("_AutoModeBox_")
        
        self._AutoButton_ = QtWidgets.QPushButton(self._AutoModeBox_)
        self._AutoButton_.setGeometry(QtCore.QRect(40, 190, 191, 61))
        self._AutoButton_.setObjectName("_AutoButton_")
        
        self._MoveAmount_ = QtWidgets.QLabel(self._AutoModeBox_)
        self._MoveAmount_.setGeometry(QtCore.QRect(20, 30, 111, 16))
        self._MoveAmount_.setObjectName("_MoveAmount_")
        
        self.val_move = QtWidgets.QSpinBox(self._AutoModeBox_)
        self.val_move.setGeometry(QtCore.QRect(50, 60, 171, 31))
        self.val_move.setMaximum(9999)
        self.val_move.setObjectName("val_move")
        
        self.label = QtWidgets.QLabel(self._AutoModeBox_)
        self.label.setGeometry(QtCore.QRect(44, 100, 151, 20))
        self.label.setText("")
        self.label.setObjectName("label")
        
        self.Total_Move = QtWidgets.QLineEdit(self._AutoModeBox_)
        self.Total_Move.setGeometry(QtCore.QRect(50, 140, 161, 31))
        self.Total_Move.setObjectName("Total_Move")
        
        self._TotalMove_ = QtWidgets.QLabel(self._AutoModeBox_)
        self._TotalMove_.setGeometry(QtCore.QRect(20, 110, 111, 16))
        self._TotalMove_.setObjectName("_TotalMove_")
        
        self._ServoCalibBox_ = QtWidgets.QGroupBox(self._ControllerBox_)
        self._ServoCalibBox_.setGeometry(QtCore.QRect(10, 300, 311, 101))
        self._ServoCalibBox_.setObjectName("_ServoCalibBox_")
        
        self._HomeButton_ = QtWidgets.QPushButton(self._ServoCalibBox_)
        self._HomeButton_.setGeometry(QtCore.QRect(10, 20, 141, 71))
        self._HomeButton_.setObjectName("_HomeButton_")
        
        self._TestButton_ = QtWidgets.QPushButton(self._ServoCalibBox_)
        self._TestButton_.setGeometry(QtCore.QRect(160, 20, 141, 71))
        self._TestButton_.setObjectName("_TestButton_")
        
        self.Take_save_img_Button = QtWidgets.QPushButton(self._ControllerBox_)
        self.Take_save_img_Button.setGeometry(QtCore.QRect(340, 307, 261, 91))
        font = QtGui.QFont()
        font.setPointSize(14)
        self.Take_save_img_Button.setFont(font)
        self.Take_save_img_Button.setContextMenuPolicy(QtCore.Qt.DefaultContextMenu)
        self.Take_save_img_Button.setObjectName("Take_save_img_Button")
        self.Take_save_img_Button.setObjectName("red-button")
        self.Take_save_img_Button.setStyleSheet("""QPushButton#red-button {background-color: red;color: white;}""")
        
        self._ChartBox_ = QtWidgets.QGroupBox(self.centralwidget)
        self._ChartBox_.setGeometry(QtCore.QRect(849, 10, 621, 441))
        self._ChartBox_.setObjectName("_ChartBox_")
        
        self._Create3DButton_ = QtWidgets.QPushButton(self._ChartBox_)
        self._Create3DButton_.setGeometry(QtCore.QRect(320, 20, 131, 41))
        self._Create3DButton_.setObjectName("_Create3DButton_")
        
        self._ExportButton_ = QtWidgets.QPushButton(self._ChartBox_)
        self._ExportButton_.setGeometry(QtCore.QRect(470, 20, 131, 41))
        self._ExportButton_.setObjectName("_ExportButton_")
        
        self._CollumsBox_ = QtWidgets.QGroupBox(self._ChartBox_)
        self._CollumsBox_.setGeometry(QtCore.QRect(20, 70, 581, 171))
        self._CollumsBox_.setObjectName("_CollumsBox_")
        
        self.verticalLayoutWidget = QtWidgets.QWidget(self._CollumsBox_)
        self.verticalLayoutWidget.setGeometry(QtCore.QRect(10, 20, 561, 141))
        self.verticalLayoutWidget.setObjectName("verticalLayoutWidget")
        
        self.verticalLayout = QtWidgets.QVBoxLayout(self.verticalLayoutWidget)
        self.verticalLayout.setContentsMargins(0, 0, 0, 0)
        self.verticalLayout.setObjectName("verticalLayout")
        
        self._RowsBox_ = QtWidgets.QGroupBox(self._ChartBox_)
        self._RowsBox_.setGeometry(QtCore.QRect(20, 250, 581, 171))
        self._RowsBox_.setObjectName("_RowsBox_")
        
        self.verticalLayoutWidget_2 = QtWidgets.QWidget(self._RowsBox_)
        self.verticalLayoutWidget_2.setGeometry(QtCore.QRect(10, 20, 561, 141))
        self.verticalLayoutWidget_2.setObjectName("verticalLayoutWidget_2")
        
        self.verticalLayout_2 = QtWidgets.QVBoxLayout(self.verticalLayoutWidget_2)
        self.verticalLayout_2.setContentsMargins(0, 0, 0, 0)
        self.verticalLayout_2.setObjectName("verticalLayout_2")
        
        self._CamSetBox_ = QtWidgets.QGroupBox(self.centralwidget)
        self._CamSetBox_.setGeometry(QtCore.QRect(10, 690, 831, 181))
        self._CamSetBox_.setObjectName("_CamSetBox_")
        
        self._AFR_ = QtWidgets.QLabel(self._CamSetBox_)
        self._AFR_.setGeometry(QtCore.QRect(20, 90, 131, 16))
        self._AFR_.setObjectName("_AFR_")
        
        self._ET_ = QtWidgets.QLabel(self._CamSetBox_)
        self._ET_.setGeometry(QtCore.QRect(20, 40, 91, 16))
        self._ET_.setObjectName("_ET_")
        
        self._GR_ = QtWidgets.QLabel(self._CamSetBox_)
        self._GR_.setGeometry(QtCore.QRect(20, 140, 55, 16))
        self._GR_.setObjectName("_GR_")
        
        self._AFRSlider_ = QtWidgets.QSlider(self._CamSetBox_)
        self._AFRSlider_.setGeometry(QtCore.QRect(160, 90, 551, 22))
        self._AFRSlider_.setMaximum(1000)
        self._AFRSlider_.setMinimum(60)
        self._AFRSlider_.setOrientation(QtCore.Qt.Horizontal)
        self._AFRSlider_.setObjectName("_AFRSlider_")
        
        self._ETSlider_ = QtWidgets.QSlider(self._CamSetBox_)
        self._ETSlider_.setGeometry(QtCore.QRect(160, 40, 551, 22))
        self._ETSlider_.setMinimum(60)
        self._ETSlider_.setMaximum(3000)
        self._ETSlider_.setOrientation(QtCore.Qt.Horizontal)
        self._ETSlider_.setObjectName("_ETSlider_")
        
        self._GRSlider_ = QtWidgets.QSlider(self._CamSetBox_)
        self._GRSlider_.setGeometry(QtCore.QRect(160, 140, 551, 22))
        self._GRSlider_.setMaximum(600)
        self._GRSlider_.setMinimum(100)
        self._GRSlider_.setSingleStep(1)
        self._GRSlider_.setPageStep(2)
        self._GRSlider_.setOrientation(QtCore.Qt.Horizontal)
        self._GRSlider_.setObjectName("_GRSlider_")
        
        self.val_AFR = QtWidgets.QSpinBox(self._CamSetBox_)
        self.val_AFR.setGeometry(QtCore.QRect(740, 90, 61, 22))
        self.val_AFR.setMaximum(1000)
        self.val_AFR.setMinimum(60)
        self.val_AFR.setObjectName("val_AFR")
        
        self.val_ET = QtWidgets.QSpinBox(self._CamSetBox_)
        self.val_ET.setGeometry(QtCore.QRect(740, 40, 61, 22))
        self.val_ET.setMinimum(60)
        self.val_ET.setMaximum(3000)
        self.val_ET.setObjectName("val_ET")
        
        self.val_GR = QtWidgets.QSpinBox(self._CamSetBox_)
        self.val_GR.setGeometry(QtCore.QRect(740, 140, 62, 22))
        self.val_GR.setMaximum(600)
        self.val_GR.setMinimum(100)
        self.val_GR.setSingleStep(1)
        self.val_GR.setObjectName("val_GR")
        
        MainWindow.setCentralWidget(self.centralwidget)
        
        self.menubar = QtWidgets.QMenuBar(MainWindow)
        self.menubar.setGeometry(QtCore.QRect(0, 0, 1482, 26))
        self.menubar.setObjectName("menubar")
        
        MainWindow.setMenuBar(self.menubar)
        
        self.statusbar = QtWidgets.QStatusBar(MainWindow)
        self.statusbar.setObjectName("statusbar")
        
        MainWindow.setStatusBar(self.statusbar)

        self.retranslateUi(MainWindow)
        QtCore.QMetaObject.connectSlotsByName(MainWindow)
        
        
        
        # Các hàm thực hiện tìm bộ điều kiển động cơ và Camera:
        
        # Hàm thực hiện tìm bộ điều khiển và động cơ 
        self._findController_()
        
        # Hàm thực hiện tìm Camera:
        self._findCamera_()
        
        
        # 1. Thiết lập liên kết thanh trượt và ô Spinbox để lấy giá trị 
        self._VerSlide1.valueChanged.connect(self.val_Vertical1.setValue)
        self.val_Vertical1.valueChanged.connect(self._VerSlide1.setValue)
        
        self._VerSlide2.valueChanged.connect(self.val_Vertical2.setValue)
        self.val_Vertical2.valueChanged.connect(self._VerSlide2.setValue)
        
        self._HorSlide1.valueChanged.connect(self.val_Horizontal1.setValue)
        self.val_Horizontal1.valueChanged.connect(self._HorSlide1.setValue)
        
        self._HorSlide2.valueChanged.connect(self.val_Horizontal2.setValue)
        self.val_Horizontal2.valueChanged.connect(self._HorSlide2.setValue)
        
        # 2. Kết nối thanh trượt và ô nhận giá trị để thay đổi thông số Camera:
        self._AFRSlider_.valueChanged.connect(self.val_AFR.setValue)
        self.val_AFR.valueChanged.connect(self._AFRSlider_.setValue)
        
        self._ETSlider_.valueChanged.connect(self.val_ET.setValue)
        self.val_ET.valueChanged.connect(self._ETSlider_.setValue)
        
        self._GRSlider_.valueChanged.connect(self.val_GR.setValue)
        self.val_GR.valueChanged.connect(self._GRSlider_.setValue)
        
        # Các công viiejc thực hiện khi các nút được bấm:
        
        # 1. Các nút liên quan tới Camera:
        self._StartCapButton_.clicked.connect(self._startCap_)
        self._StopCapButton_.clicked.connect(self._stopCap_)
        self._SaveBackgroundButton_.clicked.connect(self._SaveBackground_)
        self._SubtractButton_.clicked.connect(self._Subtract_)
        self._GrayButton_.clicked.connect(self._Gray_)
        self._ColorButton_.clicked.connect(self._Color_)
        self._ExportButton_.clicked.connect(self._Export_)
        self._Create3DButton_.clicked.connect(self._Create3D_)
        self.Take_save_img_Button.clicked.connect(self._TaS_img_)
        
        # 2. Các nút liên quan tới động cơ 
        self._HomeButton_.clicked.connect(self._HomeMotor_)
        self._TestButton_.clicked.connect(self._TestMotor_)
        self._ApplyButton_.clicked.connect(self._ApplyParams_)
        self._ResetButton_.clicked.connect(self._ResetParams_)
        self._AutoButton_.clicked.connect(self._AutoMove_)
        
        
        
        
        
    # Hàm cập nhật giao diện
    def retranslateUi(self, MainWindow):
        _translate = QtCore.QCoreApplication.translate
        MainWindow.setWindowTitle(_translate("MainWindow", "MainWindow"))
        self._CameraBox_.setTitle(_translate("MainWindow", "Camera "))
        self._CamFrame_.setTitle(_translate("MainWindow", "Capturing frame"))
        self.xLine1.setText(_translate("MainWindow", "Hor. line 1"))
        self.thick_Ver1.setText(_translate("MainWindow", "Thickness"))
        self.yLine1.setText(_translate("MainWindow", "Ver. line 1"))
        self.xLine2.setText(_translate("MainWindow", "Hor. line 2"))
        self.thick_Ver2.setText(_translate("MainWindow", "Thickness"))
        self.thick_Hor1.setText(_translate("MainWindow", "Thickness"))
        self.yLine2.setText(_translate("MainWindow", "Ver. line 2"))
        self.thick_Hor2.setText(_translate("MainWindow", "Thickness"))
        self._SelectCam_.setTitle(_translate("MainWindow", "Select camera"))
        self._DeviceLabel_.setText(_translate("MainWindow", "Device name:"))
        self._ActWCam_.setTitle(_translate("MainWindow", "Connect/ Disconnect camera"))
        self._StartCapButton_.setText(_translate("MainWindow", "Start capturing"))
        self._StopCapButton_.setText(_translate("MainWindow", "Stop capturing"))
        self._SubtractBox_.setTitle(_translate("MainWindow", "Subtract option"))
        self._SaveBackgroundButton_.setText(_translate("MainWindow", "Save background"))
        self._BSMethod_.setItemText(0, _translate("MainWindow", "Manual - Numpy"))
        self._BSMethod_.setItemText(1, _translate("MainWindow", "Manual - OpenCV"))
        self._BSMethod_.setItemText(2, _translate("MainWindow", "Auto - MOG2"))
        self._BSMethod_.setItemText(3, _translate("MainWindow", "Auto - KNN"))
        self._MethodLabel_.setText(_translate("MainWindow", "Method:"))
        self._SubtractButton_.setText(_translate("MainWindow", self.title_SubtractButton))
        self._BlurLabel_.setText(_translate("MainWindow", "Blur:"))
        self.BlurBox.setItemText(0, _translate("MainWindow", "None"))
        self.BlurBox.setItemText(1, _translate("MainWindow", "Normalize"))
        self.BlurBox.setItemText(2, _translate("MainWindow", "Gaussian"))
        self.BlurBox.setItemText(3, _translate("MainWindow", "Median"))
        self._DisplayBox_.setTitle(_translate("MainWindow", "Display option"))
        self._GrayButton_.setText(_translate("MainWindow", "Gray"))
        self._ColorButton_.setText(_translate("MainWindow", "Color"))
        self._ControllerBox_.setTitle(_translate("MainWindow", "Controller "))
        self._MotorValuesBox_.setTitle(_translate("MainWindow", "Values"))
        self._TravelValue_.setText(_translate("MainWindow", "Travel max: 50 mm"))
        self._JogStep_.setText(_translate("MainWindow", "Jog step:"))
        self._Velo_.setText(_translate("MainWindow", "Velocity:"))
        self._Accel_.setText(_translate("MainWindow", "Acceleration"))
        self.unit_jogstep.setText(_translate("MainWindow", "mm"))
        self.unit_velo.setText(_translate("MainWindow", "mm/s"))
        self.unit_accel.setText(_translate("MainWindow", "mm/s^2"))
        self._ResetButton_.setText(_translate("MainWindow", "Reset values"))
        self._ApplyButton_.setText(_translate("MainWindow", "Apply new values"))
        self._AutoModeBox_.setTitle(_translate("MainWindow", "Auto mode"))
        self._AutoButton_.setText(_translate("MainWindow", "Auto move and image"))
        self._MoveAmount_.setText(_translate("MainWindow", "Number of move"))
        self._TotalMove_.setText(_translate("MainWindow", "Total movement:"))
        self._ServoCalibBox_.setTitle(_translate("MainWindow", "Calibration"))
        self._HomeButton_.setText(_translate("MainWindow", "Homing motor"))
        self._TestButton_.setText(_translate("MainWindow", "Test 1 step"))
        self.Take_save_img_Button.setText(_translate("MainWindow", "Take and save Image"))
        self._ChartBox_.setTitle(_translate("MainWindow", "Charts"))
        self._Create3DButton_.setText(_translate("MainWindow", "Create 3D"))
        self._ExportButton_.setText(_translate("MainWindow", "Export plot"))
        self._CollumsBox_.setTitle(_translate("MainWindow", "Row 1"))
        self._RowsBox_.setTitle(_translate("MainWindow", "Row 2"))
        self._CamSetBox_.setTitle(_translate("MainWindow", "Camera settings"))
        self._AFR_.setText(_translate("MainWindow", "Acquision frame rate:"))
        self._ET_.setText(_translate("MainWindow", "Exposure time:"))
        self._GR_.setText(_translate("MainWindow", "Gain raw:"))


    # Hàm khởi tạo lại toàn bộ giao diện khi xảy ra lỗi:
    def _resetUI_(self):
        
        # Thay đổi biến trạng thái kết nối của Camera để dừng vòng lặp vì xảy ra lỗi
        self.Cam_IsOpened = False
        
        # Thay đổi lại trạng thái các nút
        self._StartCapButton_.setEnabled(True)
        self._StopCapButton_.setEnabled(False)
        self._GrayButton_.setEnabled(False)
        self._ColorButton_.setEnabled(False)
        self._SaveBackgroundButton_.setEnabled(False)
        self._SubtractButton_.setEnabled(False)
        self._ExportButton_.setEnabled(False)
        self._Create3DButton_.setEnabled(False)
        self.Take_save_img_Button.setEnabled(False)
        
        # Khởi tạo lại chữ hiển thị trên các nút
        self.title_SubtractButtton = 'Subtract'
        self.title_ExportButton = 'Export charts'
        
        self.BlurBox.setCurrentIndex(0)
        self._BSMethod_.setCurrentIndex(0)
        
        self.index_img = 0
        self.index_autoimg = 0
        self.index_ExportButton = 0 
        self.index_SubtractButton = 0
        self.index_SaveBackgroundButton = 0
        self.index_Gray = 0 
        
        # Cập nhật lại giao diện với các thay đổi ở trên
        self.retranslateUi(MainWindow)
        
        
    # Các hàm liên quan tới động cơ 
    
    # 1. Hàm thực hiện tìm và kết nối động cơ (bao gồm cả việc đưa về động cơ về điểm gốc):
    def _findController_(self):
        
        print("Finding Controller...")
        
        # Kiểm tra kết nối với động cơ và bộ điều khiển
        try:
            
            # Thực hiện tìm và kết nối động cơ dựa trên Serial Number trên thiết bị
            print('Connecting to Controller...')
            
            if not self.controller == None:
                self.controller.Connect(self.controller_serial_number)
                
                if not self.controller.IsSettingsInitialized():
                    self.controller.WaitForSettingsInitialized(3000)
                    
                self.controller.StartPolling(50)
                time.sleep(.25)
                
                self.controller.EnableDevice()
                time.sleep(.25)
                
                # self.config = self.controller.LoadMotorConfiguration(self.controller_serial_number, DeviceConfiguration.DeviceSettingsUseOptionType.UseFileSettings)
                self.config.DeviceSettingName = str('MTZ50/M-Z8')
                self.config.UpdateCurrentConfiguration()

                self.controller.SetSettings(self.controller.MotorDeviceSettings, True, False)

                self.jog_params = self.controller.GetJogParams()
                
        # Nếu kết nối thất bại (không tìm thấy thiết bị, không có kết nối, lỗi bất ngờ phát sinh, ...) sẽ cảnh báo
        except:
            
            print('No Controller found!')
            
        # Nếu kết nối thành công thì chạy các lâu lệnh ở dưới
        else:
            
            print('Connect Controller successfully')
            
            # Khởi tạo giá trị đầu vào mặc định của động cơ 
            self.val_velo.setText('2.4')
            self.val_accel.setText('1.5')
            self.val_jogstep.setText('0.5')

            # Khởi tạo các nút chức năng liên quan tới động cơ
            self._HomeButton_.setEnabled(True)
            self._ApplyButton_.setEnabled(True)
            self._ResetButton_.setEnabled(True)
            self._TestButton_.setEnabled(True)
            self._AutoButton_.setEnabled(True)

            # Đưa động cơ về điểm gốc
            self.controller.Home(60000)

            print('Homing Motor...')

            print('Done connecting to Controller!')
            print()
            
            
    # 2. Hàm thực hiện đưa động cơ về điểm gốc 
    def _HomeMotor_(self):    

        print('Homing Motor...')

        self.controller.Home(60000)

        print('Done homing Motor!')
        print()
        
        
    # 3. Hàm thực hiện lấy các thông số gửi về bộ điều khiển:
    def _setParams_(self, controller,jog_params, step_size, max_velo, accel):
        
        print('Getting parameters for Motor...')
        
        # Gán các giá trị bước chạy, tốc độ lớn nhất, gia tốc vào biến jog_params lưu các thông số gửi bộ điều khiển
        # jog_params.StepSize = Decimal(float(step_size))
        # jog_params.MaxVelocity = Decimal(float(max_velo))
        # jog_params.Acceleration = Decimal(float(accel))
        
        # Thực hiện gửi các giá trị về bộ điều khiển
        controller.SetJogParams(jog_params)

        print('Done getting parameters for Motor!')
        print()
        
        
    # 4. Hàm thực hiện khởi tạo các giá trị gửi về bộ điều khiển:
    def _ResetParams_(self):
        
        print('Reseting parameters for Motor...')
        
        # Khởi tạo lại các giá trị bước chạy, vận tốc lớn nhất, gia tốc
        self.step_size = 0.5
        self.max_velo = 2.4
        self.accel = 1.5
        
        # Gán giá trị khởi tạo của các thông số lên giao diện chương trình 
        self.val_jogstep.setText('0.5')
        self.val_velo.setText('2.4')
        self.val_accel.setText('1.5')
        
        # In các giá trị được khởi tạo lên cửa sổ Terminal 
        print('Step size: {} mm'.format(self.step_size))
        print('Maximum velocity: {} mm/s'.format(self.max_velo))
        print('Acceleration: {} mm/s^2'.format(self.accel))

        # Thực hiện lấy các giá trị đã khởi tạo gửi về bộ điều khiển
        self._setParams_(self.controller, self.jog_params, self.step_size, self.max_velo, self.accel)

        print('Done reseting parameters for Motor!')
        print()
        
        
    # 5. Hàm thực hiện cập nhật giá trị mới từ giao diện vào bộ điều khiển 
    def _ApplyParams_(self):
        
        print('Applying new parameters for Motor...')
        
        # Lấy các giá trị bước chạy (step_size), vận tốc lớn nhất (max_velo) và gia tốc (accel) từ giao diện chương trình
        self.step_size = float(self.val_jogstep.text())
        self.max_velo = float(self.val_velo.text())
        self.accel = float(self.val_accel.text())

        # In các giá trị lấy từ giao diện lên cửa sổ Terminal
        print('Step size: {} mm'.format(self.step_size))
        print('Maximum velocity: {} mm/s'.format(self.max_velo))
        print('Acceleration: {} mm/s^2'.format(self.accel))

        # Thực hiện lấy các giá trị đã lấy từ giao diện gửi về bộ điều khiển
        self._setParams_(self.controller, self.jog_params, self.step_size, self.max_velo, self.accel)

        print('Done applying new parameters for Motor!')
        print()
        
        #   6. Hàm thực hiện chạy thử động cơ 1 bước và đưa động cơ về điểm gốc sau đó
    def _TestMotor_(self):
        
        print('Test 1 step only...')

        # # Thực hiện di chuyển động cơ 1 bước về phía trước
        # print('Moving forward 1 step...')
        # self.controller.MoveJog(MotorDirection.Forward, 60000)

        # # Thực hiện di chuyển động cơ 1 bước về phía sau
        # print('Moving backward 1 step...')
        # self.controller.MoveJog(MotorDirection.Backward, 60000)

        # Thực hiện đưa động cơ về điểm gốc 
        print('Homing Motor...')
        self.controller.Home(60000)

        print('Done testing!')
        print()


    #   7. Hàm thực hiện chế độ chạy tự động 1 bước chụp 1 ảnh và sau đó đưa động cơ về điểm gốc
    def _AutoMove_(self):
        
        # Nhận giá trị số bước chạy từ giao diện
        steps = int(self.val_move.text())

        # Tính toán tổng lượng dịch chuyển của động cơ
        total_movement = self.step_size * steps

        # In giá trị tính toán được lên giao diện cho người dùng
        self.Total_Move.setText(str(total_movement))

        # Kiểm tra điều kiện tổng lượng dịch chuyển
        if total_movement >= 50:
            
            # Nếu điều kiện tổng dịch chuyển không thỏa mãn ( >= 50 mm)
            print('Invalid movement!')
        
        else:
            
            # Nếu điều kiện tổng dịch chuyển thỏa mãn ( < 50 mm)
            print('Auto mode: On')

            # Thay đổi đường dẫn sang thư mục lưu các ảnh chụp được theo chế độ tự động
            os.chdir(dirAutoImage)

            # Ứng với mỗi bước chạy sẽ chụp ảnh 1 lần
            for i in range(steps):

                # self.controller.MoveJog(MotorDirection.Forward, 60000)
                print("Step: {}".format(i))

            # Thêm phần chụp ảnh

            # # Sau khi hoàn thành chế độ chạy tự động, thực hiện đưa động cơ về mốc 0
            # print('Homing Motor...')
            # self.controller.MoveTo(Decimal(0), 60000)
            # self.controller.Home(60000)

            # Thay đổi lại đường dẫn về thư mục gốc của chương trình
            os.chdir(dirFile)

            print('Done auto move!')
            print()
            
            
    # Các hàm liên quan tới Camera và xử lý ảnh 
    
    # 1. Hàm thực hiện tìm các Camera được kết nối và liệt kê
    def _findCamera_(self):
        
        print('Finding Camera...')
        
        # Kiểm tra kết nối với Camera 
        try:
            
            # Thực hiện kết nối với Camera 
            self.Cam_Connection = camsApi.Camera(debug = True)
            
        except:
            
            # Nếu không kết nối hoặc tìm được Camera thì sẽ báo lỗi 
            print('No Camera found!')
            self._CamName_.addItem('No Camera found!')
            
        else:
            
            # Nếu kết nối thành công thì sẽ thực hiện liệt kê các Camera được kết nối để lựa chọn 
            print('Connect Camera successfully!')
            print()
            
            self.Cam_IsOpened = True
            
            self.Cam_cnt, self.Cam_List = self.Cam_Connection.enumerate_cameras()
            
            for i in range(0, self.Cam_cnt):
                self.Camera = self.Cam_List[i]
                
                print('Camera index: {}'.format(i))
                print('Camera name: {}'.format(self.Camera.getModelName(self.Camera)))
                
                # Thêm tên Camera đã được tìm thấy vào ComboBox để lựa chọn Camera sẽ sử dụng
                self._CamName_.addItem('Camera {}'.format(self.Camera.getModelName(self.Camera)))
                # Ngắt kết nối với Camera đã được thêm vào danh sách
                self.Cam_Connection.close_camera()
            
            print('Done finding Cameras!')
            print()
            
    
    # 2. Hàm thực hiện lấy các thông số cho Camera
    def _CamParams_(self, Camera, et_value, afr_value, gr_value):
        
        try:
            Camera.property('ExposureTime', et_value)
            Camera.property('AcquisitionFrameRate', afr_value)
            Camera.property('GainRaw', gr_value)
            
        except:
            
            print('Fail setting Camera parameters!')
            
            # Thay đổi biến trạng thái kết nối của Camera để dừng vòng lặp vì xảy ra lỗi
            self.Cam_IsOpened = False
            
            # Thực hiện khởi tạo lại giao diện 
            self._resetUI_()
            
            # Thực hiện ngắt kết nối Camera
            Camera.close_camera()
            
            
    # 3. hàm thực hiện cập nhật các giá trị tọa độ, độ dày đoạn thẳng từ giao diện và thực hiện vẽ đường thẳng lên hình ảnh thu được 
    def _setLine_(self, frame, h, w, val_Horizontal1, val_Horizontal2, val_Vertical1, val_Vertical2, val_Hor1Thick, val_Hor2Thick, val_Ver1Thick, val_Ver2Thick):
        
        x1 = val_Horizontal1.value()
        x2 = val_Horizontal2.value()
        y1 = val_Vertical1.value()
        y2 = val_Vertical2.value()
        
        self.x1 = x1 
        self.x2 = x2
        self.y1 = y1
        self.y2 = y2
        
        Point1_HorLine1 = (x1, h)
        Point2_HorLine1 = (x1, 0)

        Point1_HorLine2 = (x2, h)
        Point2_HorLine2 = (x2, 0)

        Point1_VerLine1 = (0, y1)
        Point2_VerLine1 = (w, y1)

        Point1_VerLine2 = (0, y2)
        Point2_VerLine2 = (w, y2)

        thick_HorLine1 = int(val_Hor1Thick.value())
        thick_HorLine2 = int(val_Hor2Thick.value())
        thick_VerLine1 = int(val_Ver1Thick.value())
        thick_VerLine2 = int(val_Ver2Thick.value())

        img1 = cv2.line(frame, Point1_HorLine1, Point2_HorLine1, (0, 0, 255), thick_HorLine1)
        img2 = cv2.line(img1, Point1_HorLine2, Point2_HorLine2, (0, 255, 0), thick_HorLine2)
        img3 = cv2.line(img2, Point1_VerLine1, Point2_VerLine1, (255, 0, 0), thick_VerLine1)
        img4 = cv2.line(img3, Point1_VerLine2, Point2_VerLine2, (0, 255, 255), thick_VerLine2)

        return img4
    
    
    # 4. Hàm thực hiện hiển thị hình ảnh lên giao diện chương trình
    def _displayImage_(self, img, display_place, index_gray):
        
        # Chuyển đổi hình ảnh thu được sang kiểu dữ liệu QImage để thực hiện hiển thị trên giao diện PyQT
        display_img = QImage(img, img.shape[1], img.shape[0], QImage.Format_RGB888)
        
        # Chuyển đổi hình ảnh thu được về dạng RGB (trong cv2 thường ở dạng BRG)
        display_img = display_img.rgbSwapped()
        
        # Định lại kích thước cho ảnh hiển thị để đảm bảo đúng tỉ lệ và vừa khung hình
        display_img = display_img.scaled(576, 360, Qt.KeepAspectRatio)
        
        if index_gray == 1:
            
            display_img = display_img.convertToFormat(QtGui.QImage.Format_Grayscale8)
            
        # Đặt hình ảnh thu được lên giao diện tại vị trí cần hiển thị
        display_place.setPixmap(QPixmap.fromImage(display_img))
        
    
    # 5. Hàm thực hiện kết nối với Camera và bắt đầu hiển thị dữ liệu thu được lên giao diện:
    def _startCap_(self):
        
        print('Start connecting Camera and displaying images from Camera...')
        
        # Thực hiện và kết nối Camera
        try:
            self.Camera = camsApi.Camera(debug = True)
            
        except:
            
            print('Fail connecting Camera!')
            
        else:
            
            print('Connect Camera successfully!')
            
            # Khởi tạo lại trạng thái các nút:
            self._StartCapButton_.setEnabled(False)
            self._StopCapButton_.setEnabled(True)
            self._GrayButton_.setEnabled(True)
            self._ColorButton_.setEnabled(True)
            self._ExportButton_.setEnabled(True)
            self._SaveBackgroundButton_.setEnabled(True)
            self._Create3DButton_.setEnabled(True)
            self.Take_save_img_Button.setEnabled(True)
            
            # Khởi tạo biến vòng lặp để thực hiện hiển thị hình ảnh thu được từ Camera lên giao diện liên tục 
            self.Cam_IsOpened = True
            
            # Khởi tạo biến ma trận mặt nạ để thực hiện các việc co ảnh (erode) và giãn ảnh (dilate)
            self.element = cv2.getStructuringElement(cv2.MORPH_RECT,(3, 3))
            
            # Khởi tạo thông số độ phân giải hình ảnh thu được từ Camera: ảnh có chiều ngang 1920 điểm ảnh, chiều cao 1200 điểm ảnh và có 3 kênh màu
            self.Camera.set_camera_resolution(1920, 1200, img_channels = 3, centre_resolution = False)
            
            # Thực hiện kích hoạt Camera
            self.Camera.activate()
            
            # Lấy các thông số chiều ngang (width - w) và chiều cao (hight - h) của ảnh để phục vụ việc tạo ảnh nền và lấy giá trị điểm ảnh vẽ đồ thị 
            self.h = self.Camera.property('SensorHeight')
            self.w = self.Camera.property('SensorWidth')
            
            print('h: {}'.format(self.h) + 'w: {}'.format(self.w))
            
            # Vòng lặp thực hiện đọc dữ liệu từ Camera và hiển thị hình ảnh
            while (self.Cam_IsOpened == True):
                
                # Thực hiện đọc dữ liệu từ Camera và lưu lại 
                self.frame = self.Camera.grab_image()
                
                # Chuyển đổi hình ảnh đọc được từ kiểu BGR sang ảnh xám (Gray)
                self.gray_frame = cv2.cvtColor(self.frame, cv2.COLOR_BGR2GRAY)
                
                # Thực hiện lấy dữ liệu của thời gian phơi sáng (ET), tốc độ bắt khung hình (AFR) và mức tăng sáng (GR) và gán vào Camera
                self.et_value = int(self.val_ET.text())
                self.afr_value = int(self.val_AFR.text())
                self.gr_value = int(self.val_GR.text())/100
                self._CamParams_(self.Camera, self.et_value, self.afr_value, self.gr_value)
                
                # Hàm lấy tọa độ và lấy độ dày để vẽ đường thẳng trên hình ảnh
                display_img = self._setLine_(self.frame, self.h, self.w, self.val_Horizontal1, self.val_Horizontal2, self.val_Vertical1, self.val_Vertical2, self.val_Hor1Thick, self.val_Hor2Thick, self.val_Ver1Thick, self.val_Ver2Thick)
                
                display_img = self._Blur_(self.frame, self.BlurBox.currentText())
                
                display_img = self._SubtractImage_(display_img, self.background, self._BSMethod_.currentText(), self.index_SubtractButton)
                
                # Thêm hàm thực hiện sẽ đồ thị lên giao diện 
                self._drawCharts_(self.gray_frame, self.w, self.y1, self.y2)
                
                # Thêm hàm hiển thị ảnh trên giao diện 
                self._displayImage_(display_img,self._CamCap, self.index_Gray)
                cv2.waitKey()
                
                
                #keyboard.on_press_key("space", lambda _: self.spacebar_handler())
                #keyboard.wait("esc")
                
                
                
                
    # 6. Hàm thực hiện ngắt kết nối Camera và khởi tạo lại các nút trên giao diện
    def _stopCap_(self):
        
        print('Disconnecting Camera...')
        
        # Thực hiện khởi tạo lại biến lưu ảnh nền
        self.background = np.zeros((1200, 1920, 3))
        
        # Thay đổi biến lưu trạng thái kết nối của Camera để dừng vòng lặp
        self.Cam_IsOpened = False
        
        # Thực hiện khởi tạo lại giao diện 
        self._resetUI_()
        
        # Thực hiện ngắt kết nối Camera
        self.Camera.close_camera()
        
        
    # 7. Hàm thực hiện vẽ biểu đồ lên giao diện:
    def _drawCharts_(self, gray_frame, w, y1, y2):
        
        # lần đầu nút Export được bấm -> Thực hiện xóa các đồ thị cũ nếu có 
        if self.index_ExportButton == 1:
            if self.canvas1 != 0:
                self.verticalLayout.removeWidget(self.canvas1)
                
            if self.canvas2 != 0:
                self.verticalLayout_2.removeWidget(self.canvas2)
                
            HorLine1 = y1
            HorLine2 = y2

            HorPixel1_value = []
            HorPixel2_value = []

            HorPixel1_index = []
            HorPixel2_index = []

            for i in range(w):
                HorPixel1_value.append(gray_frame[HorLine1, i])
                HorPixel1_index.append(i)

                HorPixel2_value.append(gray_frame[HorLine2, i])
                HorPixel2_index.append(i)

            # Thực hiện vẽ đồ thị giá trị của các pixel thuộc đường thứ nhất
            fig = Figure(figsize = (5, 5), dpi = 100)
            ax = fig.add_subplot(111)
            ax.plot(HorPixel1_index, HorPixel1_value)

            self.canvas1 = FigureCanvas(fig)
            self.canvas1.setSizePolicy(QSizePolicy.Expanding, QSizePolicy.Expanding)

            # Thêm phần đồ thị đã vẽ được vào giao diện màn hình
            self.verticalLayout.addWidget(self.canvas1)
            self.verticalLayoutWidget.setLayout(self.verticalLayout)


            # Thực hiện vẽ đồ thị giá trị của các pixel thuộc đường thứ hai
            fig2 = Figure(figsize = (5, 5), dpi = 100)
            ax2 = fig2.add_subplot(111)
            ax2.plot(HorPixel2_index, HorPixel2_value)

            self.canvas2 = FigureCanvas(fig2)
            self.canvas2.setSizePolicy(QSizePolicy.Expanding, QSizePolicy.Expanding)

            # Thêm phần đồ thị đã vẽ được vào giao diện màn hình
            self.verticalLayout_2.addWidget(self.canvas2)   
            self.verticalLayoutWidget_2.setLayout(self.verticalLayout_2)

        else:
                
            # Cập nhật biến đếm số lần bấm nút Export
            self.index_ExportPlotButton = 0

            # Loại bỏ các đồ thị đã vẽ khỏi giao diện
            if self.canvas1 != 0:
                self.verticalLayout.removeWidget(self.canvas1)
            
            if self.canvas2 != 0:
                self.verticalLayout_2.removeWidget(self.canvas2)  
                
                
                
    #   8. Hàm thực hiện lọc nhiễu ảnh theo yêu cầu:
    def _Blur_(self, frame, Blur_Method):

        img = frame

        if Blur_Method == 'Normalize':

            img = cv2.blur(frame, (3, 3))
            
        elif Blur_Method == 'Gaussian':

            img = cv2.GaussianBlur(frame, (3, 3), 0)
            
        elif Blur_Method == 'Median':

            img = cv2.medianBlur(frame, 3)
            
        elif Blur_Method == 'Bilateral':

            img = cv2.bilateralFilter(frame, 3, 75, 75)
        
        return img
    

    #   9. Hàm thực hiện trừ ảnh theo yêu cầu:
    def _SubtractImage_(self, image, background, Subtract_Method, index_Subtract):

        if index_Subtract == 1:
            
            if 'Numpy' in Subtract_Method:

                result = np.subtract(image, background)
                
            elif 'Subtract' in Subtract_Method:

                result = cv2.subtract(image, background)
                
            else:

                result = cv2.absdiff(image, background)

        else:

            result = image
        
        result = cv2.erode(result, cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3)), iterations = 1)
        result = cv2.dilate(result, cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3)), iterations = 1)

        return result   
    
    
    
    # Các hàm liên quan tới các nút bấm
    
    #   1. Hàm thực hiện khi ấn nút Subtract:
    def _Subtract_(self):

        # Nút Subtract được bấm lần 1 -> Cập nhật biến đếm số lần bấm và chữ hiển thị trên nút
        if self.index_SubtractButton == 0:

            print('Apply subtract method!')

            self.index_SubtractButton = 1

            self.title_SubtractButton = 'Unsubtract'

            self.retranslateUi(MainWindow)

        # Nút Subtract đã được bấm rồi, bấm lần nữa -> Cập nhật lại biến đếm số lần bấm và chữ hiển thị trên nút
        else:

            print('Unsubtract image!')

            self.index_SubtractButton = 0

            self.title_SubtractButton = 'Subtract'

            self.retranslateUi(MainWindow)

    
    #   2. Hàm thực hiện lấy ảnh nền bằng ảnh thu được của Camera tại thời điểm ấn nút Save Background
    def _SaveBackground_(self):

        print('Saving background...')

        self.index_SaveBackgroundButton = 1

        self._SubtractButton_.setEnabled(True)
        
        # Lấy hình ảnh tại thời điểm bấm nút Save Background làm ảnh nền và lưu về hệ thống
        self.background = self.Camera.grab_image()
        cv2.waitKey(0)

        print('Done saving background!')

    
    #   3. Hàm thực hiện khi ấn nút Export:
    def _Export_(self):

        if self.index_ExportButton == 0:

            print('Draw charts of intensity of pixels on the two lines!')

            self.index_ExportButton = 1
            
            self.title_ExportButton = 'Stop exporting'
            
            self.retranslateUi(MainWindow)
        
        else:

            print('Stop exporting charts!')
            
            self.index_ExportButton = 0
            
            self.title_ExportButton = 'Export'
            
            self.retranslateUi(MainWindow)

    
    # 4.  Hàm thực hiện khi ấn nút Gray - chuyển đổi ảnh sang ảnh xám
    def _Gray_(self):

        self.index_Gray = 1
    

    # 5.  Hàm thực hiện khi ấn nút Color - chuyển đổi ảnh sang ảnh màu
    def _Color_(self):

        self.index_Gray = 0
        
        
    # 6. Hàm thực hiện lưu lại ảnh đang hiển thị trên giao diện 
    def _TaS_img_(self):
        print('Taking and saving image...')
        
        current_time = datetime.now().strftime("%d%M%Y")
        image_name = f"image_{self.index_Take_save_img_Button}_{current_time}.jpg"
        
        # Kiểm tra pixmap có tồn tại hay không
        picture = self._CamCap.pixmap()
        if picture is None:
            print("Failed to grab image!")
            return
            
        # Chuyển đổi pixmap thành ảnh numpy
        result = picture.toImage()
        result = result.convertToFormat(result.Format_RGB888)
        width = result.width()
        height = result.height()
        buffer = result.bits().asstring(width * height * 3)
        save_img = np.frombuffer(buffer, dtype=np.uint8).reshape((height, width, 3))
        
        # Đường dẫn lưu ảnh
        save_path = os.path.join(dirImage, image_name)

        # Hiển thị ảnh
        cv2.imshow("SAVED IMAGE", save_img)
        cv2.waitKey(0)
        
        # Lưu ảnh
        cv2.imwrite(save_path, save_img)
        print(f"Image saved to {save_path}")

        # Tăng chỉ số
        self.index_Take_save_img_Button += 1
            
    #def spacebar_handler(self):
    # Thực hiện công việc khi nhấn nút cách trên bàn phím
        #print("Chạy công việc khi nhấn nút cách")
        #self._TaS_img_()    

        
    # 7. Hàm thực hiện khi bấm nút Create3d - xây dựng mô hình 3d vật thể
    def _Create3D_(self):
        
        print('Drawing model 3D...')
        
        
        
        
        
        
        
        
        
         
# Hàm thực hiện chạy chương trình điều khiển và hiển thị lên giao diện 
if __name__ == "__main__":
    import sys
    app = QtWidgets.QApplication(sys.argv)
    MainWindow = QtWidgets.QMainWindow()
    ui = Ui_MainWindow()
    ui.setupUi(MainWindow)
    MainWindow.show()
    sys.exit(app.exec_())

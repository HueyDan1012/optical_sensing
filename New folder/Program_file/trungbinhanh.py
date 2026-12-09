import cv2
import numpy as np
from tkinter import Tk
from tkinter.filedialog import askopenfilenames

# Tạo cửa sổ Tkinter ẩn (để không hiển thị cửa sổ Tkinter)
Tk().withdraw()

# Hiển thị hộp thoại để chọn nhiều ảnh
file_paths = askopenfilenames(title='Select Images', filetypes=[('Image Files', '*.jpg;*.jpeg;*.png;*.bmp;*.tiff')])

# Đọc tất cả các ảnh từ các tệp đã chọn
images = []

for file_path in file_paths:
    img = cv2.imread(file_path)
    if img is not None:
        images.append(img)
    else:
        print(f"Warning: Unable to read {file_path}")

# Kiểm tra nếu không có ảnh nào đọc được
if not images:
    print("Error: No images were read. Please check the selected files.")
else:
    # Chuyển đổi danh sách ảnh thành mảng numpy
    images_array = np.array(images)

    # Tính trung vị của các pixel
    median_image = np.median(images_array, axis=0).astype(np.uint8)

    # Sử dụng Non-Local Means Denoising để giảm nhiễu thêm
    denoised_image = cv2.fastNlMeansDenoisingColored(median_image, None, 25, 10, 7, 21)

    # Tạo kernel để sharpen ảnh
    kernel = np.array([[0, -1, 0],
                       [-1, 9,-1],
                       [0, -1, 0]])

    # Áp dụng kernel để sharpen ảnh
    sharpened_image = cv2.filter2D(denoised_image, -1, kernel)

    # Hiển thị ảnh kết quả
    cv2.imshow('Sharpened Image', sharpened_image)

    # Đợi cho đến khi người dùng nhấn phím bất kỳ
    cv2.waitKey(0)

    # Đóng tất cả các cửa sổ
    cv2.destroyAllWindows()

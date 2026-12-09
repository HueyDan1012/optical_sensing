import cv2

# Đọc hình ảnh từ tệp Image  lưu vào biến img
img = cv2.imread("M:\tốt nghiệp\Program_file\Image")

# Áp dụng thuật toán phát hiện biên Canny lên hình ảnh img với ngưỡng dưới là 50 ngưỡng trên là 150.
canny = cv2.Canny(img, 50, 300)

# Hiển thị hình ảnh kết quả 'canny' trong cửa sổ tiêu đề "canny"
cv2.imshow("canny", canny)

cv2.waitKey(0)
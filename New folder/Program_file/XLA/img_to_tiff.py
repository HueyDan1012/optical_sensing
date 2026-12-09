import cv2
import os

# Đường dẫn tới thư mục chứa hình ảnh JPG
input_folder = r"M:\tốt nghiệp\Program_file\Image"

# Đường dẫn tới thư mục lưu trữ hình ảnh TIFF
output_folder = r"M:\tốt nghiệp\Program_file\Image\TIFF"

# Tạo thư mục đầu ra nếu chưa tồn tại
os.makedirs(output_folder, exist_ok=True)

# Lặp qua tất cả các tệp trong thư mục đầu vào
for filename in os.listdir(input_folder):
    if filename.endswith(".jpg"):
        # Đường dẫn tới tệp hình ảnh đầu vào
        input_path = os.path.join(input_folder, filename)
        
        # Đường dẫn tới tệp hình ảnh đầu ra với cùng tên và định dạng TIFF
        output_path = os.path.join(output_folder, os.path.splitext(filename)[0] + ".tif")

        # Đọc hình ảnh từ định dạng JPG
        img = cv2.imread(input_path)

        if img is not None:
            # Chuyển đổi và lưu hình ảnh dưới định dạng TIFF
            cv2.imwrite(output_path, img)
            print(f"Đã chuyển đổi và lưu {filename} thành công dưới định dạng TIFF.")
        else:
            print(f"Lỗi đọc hình ảnh {filename}.")

print("Quá trình chuyển đổi hoàn thành.")
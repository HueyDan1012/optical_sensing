import tkinter as tk
from tkinter import filedialog
from PIL import Image, ImageTk
import cv2
import numpy as np

def open_image():
    filepath = filedialog.askopenfilename(filetypes=[("Image Files", "*.jpg;*.jpeg;*.png;*.bmp")])
    if filepath:
        # Đọc ảnh sử dụng OpenCV
        image = cv2.imread(filepath, cv2.IMREAD_GRAYSCALE)
        process_image(image, filepath)

def process_image(image, filepath):
    # Tính giá trị mức xám cao nhất
    max_gray = np.max(image)
    
    # Ngưỡng 40% của mức xám cao nhất
    threshold = 0.4 * max_gray
    
    # Phân ngưỡng ảnh
    processed_image = np.where(image > threshold, 255, 0).astype(np.uint8)
    
    # Thực hiện thuật toán giãn ảnh (dilation)
    dilated_image = cv2.dilate(processed_image, None, iterations=1)
    
    # Tìm contours
    contours, _ = cv2.findContours(dilated_image, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    
    # Tạo ảnh màu để vẽ contours và bounding boxes
    contour_image = cv2.cvtColor(dilated_image, cv2.COLOR_GRAY2BGR)
    
    # Tìm diện tích của bounding box lớn nhất
    max_area = 0
    bounding_boxes = []
    for contour in contours:
        x, y, w, h = cv2.boundingRect(contour)
        area = w * h
        bounding_boxes.append((x, y, w, h, area))
        if area > max_area:
            max_area = area
    
    # Vẽ các bounding box có diện tích lớn hơn 2.5% diện tích của bounding box lớn nhất
    filtered_boxes = []
    for x, y, w, h, area in bounding_boxes:
        if area > 0.03 * max_area:
            cv2.rectangle(contour_image, (x, y), (x + w, y + h), (255, 0, 0), 2)
            cv2.drawContours(contour_image, [contour], -1, (0, 255, 0), 2)
            filtered_boxes.append((x, y, w, h, area))

    # Nếu không có bounding box nào vượt qua ngưỡng, dừng lại
    if not filtered_boxes:
        display_image(contour_image, "No Bounding Boxes Found")
        return

    # Chia bounding boxes thành hai nhóm theo chiều ngang của ảnh
    image_height, image_width = image.shape
    midpoint = image_width // 2

    left_boxes = [box for box in filtered_boxes if box[0] + box[2] // 2 < midpoint]
    right_boxes = [box for box in filtered_boxes if box[0] + box[2] // 2 >= midpoint]
    
    # Mở rộng bounding boxes theo chiều dọc
    if left_boxes:
        min_x1 = min(box[0] for box in left_boxes)
        min_y1 = min(box[1] for box in left_boxes)
        max_x1 = max(box[0] + box[2] for box in left_boxes)
        max_y1 = image_height  # Mở rộng xuống đáy ảnh
        cv2.rectangle(contour_image, (min_x1, min_y1), (max_x1, max_y1), (0, 0, 255), 2)
        left_bbox_coords = (min_x1, min_y1, max_x1, max_y1)
        print("Left bounding box coordinates:", left_bbox_coords)
    else:
        left_bbox_coords = None

    if right_boxes:
        min_x2 = min(box[0] for box in right_boxes)
        min_y2 = 0  # Mở rộng lên đỉnh ảnh
        max_x2 = max(box[0] + box[2] for box in right_boxes)
        max_y2 = max(box[1] + box[3] for box in right_boxes)
        cv2.rectangle(contour_image, (min_x2, min_y2), (max_x2, max_y2), (0, 255, 255), 2)
        right_bbox_coords = (min_x2, min_y2, max_x2, max_y2)
        print("Right bounding box coordinates:", right_bbox_coords)
    else:
        right_bbox_coords = None
          
    # Vẽ bounding boxes mở rộng trên ảnh gốc
    original_image = cv2.imread(filepath)
    if left_boxes:
        cv2.rectangle(original_image, (min_x1, min_y1), (max_x1, max_y1), (0, 0, 255), 2)
    if right_boxes:
        cv2.rectangle(original_image, (min_x2, min_y2), (max_x2, max_y2), (0, 255, 255), 2)
    
    # Hiển thị ảnh gốc và ảnh đã xử lý với bounding boxes mở rộng
    display_image(original_image, "Original Image with Extended Bounding Boxes")
    display_image(contour_image, "Processed Image with Extended Bounding Boxes")

def display_image(image, title):
    # Chuyển đổi ảnh từ định dạng OpenCV sang định dạng Image của PIL để hiển thị với Tkinter
    image_pil = Image.fromarray(cv2.cvtColor(image, cv2.COLOR_BGR2RGB) if len(image.shape) == 3 else image)
    image_tk = ImageTk.PhotoImage(image_pil)
    
    # Tạo cửa sổ mới để hiển thị ảnh
    window = tk.Toplevel(root)
    window.title(title)
    
    # Tạo và gắn nhãn để hiển thị ảnh
    label = tk.Label(window, image=image_tk)
    label.image = image_tk
    label.pack()

# Tạo cửa sổ chính
root = tk.Tk()
root.title("Image Thresholding with Erosion and Dilation")

# Tạo nút để mở hộp thoại chọn ảnh
btn_open = tk.Button(root, text="Open Image", command=open_image)
btn_open.pack()

# Bắt đầu vòng lặp chính của Tkinter
root.mainloop()

import os
import cv2
import numpy as np
import matplotlib.pyplot as plt
from sklearn.model_selection import train_test_split
import tensorflow as tf
from tensorflow.keras.layers import Conv2D, Input
from tensorflow.keras.models import Model
from tensorflow.keras.optimizers import Adam

# Đường dẫn đến thư mục chứa ảnh nhiễu và ảnh sạch
noisy_image_folder = 'M:/go_out/noise_img'  # Cập nhật đường dẫn đến thư mục chứa ảnh nhiễu của bạn
clean_image_folder = 'M:/go_out/clean_img'  # Cập nhật đường dẫn đến thư mục chứa ảnh sạch của bạn

# Hàm tải ảnh từ thư mục
def load_images_from_folder(noisy_folder, clean_folder):
    noisy_images = []
    clean_images = []
    for filename in os.listdir(noisy_folder):
        if filename.endswith('.jpg'):
            noisy_img = cv2.imread(os.path.join(noisy_folder, filename), cv2.IMREAD_GRAYSCALE)
            clean_img = cv2.imread(os.path.join(clean_folder, filename), cv2.IMREAD_GRAYSCALE)
            if noisy_img is not None and clean_img is not None:
                noisy_images.append(noisy_img)
                clean_images.append(clean_img)
    return np.array(noisy_images), np.array(clean_images)

# Tải ảnh từ thư mục
noisy_images, clean_images = load_images_from_folder(noisy_image_folder, clean_image_folder)

# Chuẩn bị dữ liệu cho mô hình
noisy_images = noisy_images / 255.0
clean_images = clean_images / 255.0

noisy_images = np.expand_dims(noisy_images, axis=-1)
clean_images = np.expand_dims(clean_images, axis=-1)

# Xây dựng mô hình CNN
input_img = Input(shape=(None, None, 1))  # Không cần chỉ định kích thước cụ thể
x = Conv2D(32, (3, 3), activation='relu', padding='same')(input_img)
x = Conv2D(32, (3, 3), activation='relu', padding='same')(x)
output_img = Conv2D(1, (3, 3), activation='sigmoid', padding='same')(x)

model = Model(inputs=input_img, outputs=output_img)
model.compile(optimizer=Adam(learning_rate=0.001), loss='mean_squared_error')

# Huấn luyện mô hình trên toàn bộ dữ liệu
model.fit(noisy_images, clean_images, epochs=10, batch_size=1)

# Lưu mô hình đã huấn luyện
model.save('denoising_cnn_model.h5')

# Tải mô hình đã lưu
model = tf.keras.models.load_model('denoising_cnn_model.h5')

# Dự đoán và hiển thị kết quả
predicted_images = model.predict(noisy_images)

# Hiển thị kết quả
for i in range(min(5, len(noisy_images))):
    plt.figure(figsize=(12, 4))
    plt.subplot(1, 3, 1)
    plt.title('Noisy Image')
    plt.imshow(noisy_images[i].reshape(noisy_images[i].shape[0], noisy_images[i].shape[1]), cmap='gray')
    plt.subplot(1, 3, 2)
    plt.title('Clean Image')
    plt.imshow(clean_images[i].reshape(clean_images[i].shape[0], clean_images[i].shape[1]), cmap='gray')
    plt.subplot(1, 3, 3)
    plt.title('Denoised Image')
    plt.imshow(predicted_images[i].reshape(predicted_images[i].shape[0], predicted_images[i].shape[1]), cmap='gray')
    plt.show()

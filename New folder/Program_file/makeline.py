import sys
from PyQt5.QtWidgets import QApplication, QMainWindow, QPushButton, QLabel, QFileDialog, QVBoxLayout, QWidget
from PyQt5.QtGui import QPixmap, QImage
from PIL import Image
import numpy as np

class ImageAveragingApp(QMainWindow):
    def __init__(self):
        super().__init__()
        self.initUI()

    def initUI(self):
        self.setWindowTitle('Image Averaging Tool')

        self.central_widget = QWidget()
        self.setCentralWidget(self.central_widget)
        self.layout = QVBoxLayout(self.central_widget)

        self.open_button = QPushButton('Open Images', self)
        self.open_button.clicked.connect(self.open_files)
        self.layout.addWidget(self.open_button)

        self.save_button = QPushButton('Save Result', self)
        self.save_button.clicked.connect(self.save_result)
        self.layout.addWidget(self.save_button)

        self.result_label = QLabel(self)
        self.layout.addWidget(self.result_label)

        self.setGeometry(100, 100, 800, 600)

    def open_files(self):
        options = QFileDialog.Options()
        files, _ = QFileDialog.getOpenFileNames(self, "Open Image Files", "", 
                                                "Image Files (*.png *.jpg *.jpeg *.bmp *.gif)", options=options)
        if files:
            self.process_images(files)

    def process_images(self, filepaths):
        images = [Image.open(fp).convert("RGB") for fp in filepaths]
        widths, heights = zip(*(img.size for img in images))

        # Check if all images have the same dimensions
        if len(set(widths)) > 1 or len(set(heights)) > 1:
            self.result_label.setText("All images must have the same dimensions.")
            return

        width, height = widths[0], heights[0]
        np_images = [np.array(img) for img in images]

        # Calculate the average brightness of each pixel
        avg_image = np.mean(np_images, axis=0).astype(np.uint8)
        result_image = Image.fromarray(avg_image)

        # Convert result image to QImage and display
        qimage = QImage(result_image.tobytes(), result_image.width, result_image.height, result_image.width * 3, QImage.Format_RGB888)
        pixmap = QPixmap.fromImage(qimage)
        self.result_label.setPixmap(pixmap)
        self.result_label.setScaledContents(True)
        self.result_image = result_image

    def save_result(self):
        if hasattr(self, 'result_image'):
            save_path, _ = QFileDialog.getSaveFileName(self, "Save Result Image", "", 
                                                        "PNG Files (*.png);;JPEG Files (*.jpg *.jpeg);;BMP Files (*.bmp)", options=QFileDialog.Options())
            if save_path:
                self.result_image.save(save_path)

def main():
    app = QApplication(sys.argv)
    ex = ImageAveragingApp()
    ex.show()
    sys.exit(app.exec_())

if __name__ == '__main__':
    main()

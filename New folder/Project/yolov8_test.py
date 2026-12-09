from ultralytics import YOLO
model = YOLO('yolov8n.pt')

model.predict(show=True, source='zidane.jpg', conf=0.25)
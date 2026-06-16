from ultralytics import YOLO
import os

print(os.listdir("train_images/train/images"))

model = YOLO("yolov8n.pt")  # bukan seg!

model.train(
    data="data.yaml",
    epochs=50,
    imgsz=224,
    batch=2,
    device="cpu",
    workers=0,
    augment=False,
    mosaic=0.0
)
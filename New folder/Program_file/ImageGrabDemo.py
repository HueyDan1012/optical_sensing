import cv2
import camsApi
import numpy as np
#

# want to create a function that sets the image width and then sets the offset according to what is left not being used
# I dont think you can just set any image width - I believe it needs to be divisible by 4??
# check this...

# TODO: With the latest additions, all you need to do is set the image and height.  Channels is now 3 by default and
#  you dont need to even set it. Ideally, you should select PAL or NTSC supported resolutions
#  others work, but its a bit hit and miss - your frame width and heights should be divisible by 4
img_width = 1920
img_height = 1200
channels = 3
# this is here to show that you probably should set the framerate of the camera and the framerate
# of the cv2 window the same.  I had problems here and this appeared to resolve them
target_framerate = 50
framerate_cv2_window = int(1000/target_framerate)
camera = camsApi.Camera(debug=True)
# TODO: Once you create your camera instance as above, then you can set your resolution as per below
#  if img_channels is not included, it will automatically be 3
#  if centre_resolution is not included, it will automatically be set to true (I'd normally have resolution centred)
camera.set_camera_resolution(img_width, img_height, img_channels=3, centre_resolution=False)
# TODO: Additionally, you can also set properties as per below
print("setting some properties")
camera.property("AcquisitionFrameRate", target_framerate)
camera.property("DeviceTemperatureSelector", "Sensor")
# TODO: the following have been left here as an example - they are not deprecated - more superseded by the new high
#  level function set_camera_resolution
# camera.property("OffsetX", offset_x)
# camera.property("OffsetY", offset_y)
# camera.property("Width", img_width)
# camera.property("Height", img_height)
camera.property("TriggerSource", "Software")
camera.property("TriggerSelector", "FrameStart")
camera.property("AcquisitionMode", "Continuous")
# activates the camera - light should start flashing on the back
camera.property("TriggerMode", "On")
camera.activate()
camera.property("ExposureAuto", "Off")
camera.property("ExposureTime", 100)
camera.property("Brightness", 20)
print("done!")
brand_name = camera.property("DeviceVendorName")
model_name = camera.property("DeviceModelName")
temp = camera.property("DeviceTemperature")
color = list(np.random.random(size=3) * 256)
camera_name = camera.property("DeviceUserID")
counter = 0
print('Get sensor width, height')
# TODO: where do I get this info from??
#  Check in iCentral under "Features" - don't forget to select Guru
sensor_width = camera.property("SensorWidth")
sensor_height = camera.property("SensorHeight")

#-------- son edit 2023-03-15
# # Test YoloV3
# # Load Yolo
# net = cv2.dnn.readNet("module/yolov3_custom_1000.weights", "module/yolov3_custom.cfg")
#
# classes = []
# with open("module/classes.names", "r") as f:
#     classes = [line.strip() for line in f.readlines()]
# layer_names = net.getLayerNames()
# output_layers = [layer_names[i - 1] for i in net.getUnconnectedOutLayers()]
# #colors = np.random.uniform(0, 255, size=(len(classes), 3))
# color = [0, 255, 0]
# ---------------end

#Testing MOG2 method for background subtracting
fgbg = cv2.createBackgroundSubtractorMOG2()
fgbg2 = cv2.createBackgroundSubtractorKNN()
kernel = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (3, 3))

print(fgbg)


while True:
    if counter > target_framerate * 5:
        temp = camera.property("DeviceTemperature")  # dont grab temp every frame
        color = list(np.random.random(size=3) * 256)
        counter = 0
    image = camera.grab_image()

    # Applying background subtractor using MOG2 and KNN
    fgmask = fgbg.apply(image)
    fgmask = cv2.morphologyEx(fgmask, cv2.MORPH_OPEN, kernel)
    fgmask = cv2.resize(fgmask, (480, 300))

    fgmask2 = fgbg2.apply(image)
    fgmask2 = cv2.resize(fgmask2, (480, 300))

    cv2.imshow('Mask using MOG2', fgmask)
    cv2.imshow('Mask using KNN', fgmask2)

    # #----------son edit 2023-03-15
    # blob = cv2.dnn.blobFromImage(image, 0.00392, (416,416), (0,0,0), True, crop=False)
    # net.setInput(blob)
    # outs = net.forward(output_layers)
    # # Showing informations on the screen
    # class_ids = []
    # confidences = []
    # boxes = []
    # for out in outs:
    #     for detection in out:
    #         scores = detection[5:]
    #         class_id = np.argmax(scores)
    #         confidence = scores[class_id]
    #         if confidence > 0.5:
    #             # Object detected
    #             center_x = int(detection[0] * img_width)
    #             center_y = int(detection[1] * img_height)
    #             w = int(detection[2] * img_width)
    #             h = int(detection[3] * img_height)
    #
    #             # Rectangle coordinates
    #             x = int(center_x - w / 2)
    #             y = int(center_y - h / 2)
    #
    #             boxes.append([x, y, w, h])
    #             confidences.append(float(confidence))
    #             class_ids.append(class_id)
    #
    # indexes = cv2.dnn.NMSBoxes(boxes, confidences, 0.5, 0.4)
    # # print(indexes)
    # # print(len(boxes))
    # font = cv2.FONT_HERSHEY_SIMPLEX
    # for i in range(len(boxes)):
    #     if i in indexes:
    #         x, y, w, h = boxes[i]
    #         label = str(classes[class_ids[i]])
    #         cx = int(w / 2 + x)
    #         cy = int(h / 2 + y)
    #         # color = colors[class_ids[i]]
    #         cv2.circle(image, (cx, cy), 4, color, 6)
    #         cv2.rectangle(image, (x, y), (x + w, y + h), color, 2)
    #         cv2.putText(image, label, (x + 30, y + 30), font, 0.5, color, 1)
    #
    #         cv2.putText(image, f"{len(indexes)}", (30, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.5, (0, 0, 255), 2)
            # print(len(indexes))
    #-----------------------end

    cv2.putText(image, f'{target_framerate}fps', (img_width - 125, 30), cv2.FONT_HERSHEY_DUPLEX, 1, color)
    cv2.putText(image, f'Temp {temp}c', (30, 30), cv2.FONT_HERSHEY_DUPLEX, 1, color)
    image = cv2.resize(image, (480, 300))
    cv2.imshow(f'{brand_name} {model_name} USB3 Vision Camera => {camera_name}', image)
    k = cv2.waitKey(framerate_cv2_window)
    counter += 1
    if k == 27:  # Esc key to stop
        break

camera.deactivate()








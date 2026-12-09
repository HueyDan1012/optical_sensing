import cv2

img = cv2.imread(r"M:\tốt nghiệp\Project\24_09_2020\image_tif")
canny = cv2.Canny(img, 50, 150)
cv2.imshow("canny", canny)

cv2.waitKey(0)
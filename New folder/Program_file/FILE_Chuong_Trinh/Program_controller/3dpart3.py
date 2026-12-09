import tkinter as tk
from tkinter import filedialog
from PIL import Image, ImageTk
import cv2
import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d.art3d import Poly3DCollection
from mpl_toolkits.mplot3d import Axes3D, art3d


selected_images = []  # List of selected images
z_offset = 0  # Global z-offset

def open_image():
    global z_offset
    filepaths = filedialog.askopenfilenames(filetypes=[("Image Files", "*.jpg;*.jpeg;*.png;*.bmp")])
    if filepaths:
        for filepath in filepaths:
            # Read the image using OpenCV
            image = cv2.imread(filepath, cv2.IMREAD_GRAYSCALE)
            selected_images.append((image, filepath))  # Add image and its path to the list

def process_images():
    global z_offset
    all_left_pixel_info = []
    all_right_pixel_info = []

    for image, filepath in selected_images:
        left_pixel_info, right_pixel_info = process_image(image, filepath, z_offset)
        if left_pixel_info and right_pixel_info:
            # Add z_offset to each pixel's z-coordinate
            all_left_pixel_info.append([(x, y, z_offset) for x, y in left_pixel_info])
            all_right_pixel_info.append([(x, y, z_offset) for x, y in right_pixel_info])
        z_offset += 1  # Increase z-offset for the next image

    # Build and display the final 3D model
    build_3d_model(all_left_pixel_info, all_right_pixel_info)

def process_image(image, filepath, z_offset):
    # Compute the highest gray value
    max_gray = np.max(image)

    # 40% threshold of the highest gray value
    threshold = 0.4 * max_gray

    # Threshold the image
    processed_image = np.where(image > threshold, 255, 0).astype(np.uint8)

    # Perform image dilation
    dilated_image = cv2.dilate(processed_image, None, iterations=1)

    # Find contours
    contours, _ = cv2.findContours(dilated_image, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    # Create color image to draw contours and bounding boxes
    contour_image = cv2.cvtColor(dilated_image, cv2.COLOR_GRAY2BGR)

    # Find the largest bounding box area
    max_area = 0
    bounding_boxes = []
    for contour in contours:
        x, y, w, h = cv2.boundingRect(contour)
        area = w * h
        bounding_boxes.append((x, y, w, h, area))
        if area > max_area:
            max_area = area

    # Draw bounding boxes with area greater than 2.5% of the largest bounding box
    filtered_boxes = []
    for x, y, w, h, area in bounding_boxes:
        if area > 0.03 * max_area:
            cv2.rectangle(contour_image, (x, y), (x + w, y + h), (255, 0, 0), 2)
            cv2.drawContours(contour_image, [contour], -1, (0, 255, 0), 2)
            filtered_boxes.append((x, y, w, h, area))

    # If no bounding box passes the threshold, stop
    if not filtered_boxes:
        #display_image(contour_image, "No Bounding Boxes Found")
        return None, None

    # Split bounding boxes into two groups by the image's horizontal midpoint
    image_height, image_width = image.shape
    midpoint = image_width // 2

    left_boxes = [box for box in filtered_boxes if box[0] + box[2] // 2 < midpoint]
    right_boxes = [box for box in filtered_boxes if box[0] + box[2] // 2 >= midpoint]

    # Extend bounding boxes vertically
    if left_boxes:
        min_x1 = min(box[0] for box in left_boxes)
        min_y1 = min(box[1] for box in left_boxes)
        max_x1 = max(box[0] + box[2] for box in left_boxes)
        max_y1 = image_height  # Extend to the bottom of the image
        cv2.rectangle(contour_image, (min_x1, min_y1), (max_x1, max_y1), (0, 0, 255), 2)
        left_bbox_coords = (min_x1, min_y1, max_x1, max_y1)
    else:
        left_bbox_coords = None

    if right_boxes:
        min_x2 = min(box[0] for box in right_boxes)
        min_y2 = 0  # Extend to the top of the image
        max_x2 = max(box[0] + box[2] for box in right_boxes)
        max_y2 = max(box[1] + box[3] for box in right_boxes)
        cv2.rectangle(contour_image, (min_x2, min_y2), (max_x2, max_y2), (0, 255, 255), 2)
        right_bbox_coords = (min_x2, min_y2, max_x2, max_y2)
    else:
        right_bbox_coords = None

    # Draw extended bounding boxes on the original image
    origin_image = cv2.imread(filepath)
    max_gray = np.max(origin_image)
    if left_boxes:
        cv2.rectangle(origin_image, (min_x1, min_y1), (max_x1, max_y1), (0, 0, 255), 2)
    if right_boxes:
        cv2.rectangle(origin_image, (min_x2, min_y2), (max_x2, max_y2), (0, 255, 255), 2)

    # Display the original image and the processed image with extended bounding boxes
    #display_image(origin_image, "Original Image with Extended Bounding Boxes")
    #display_image(contour_image, "Processed Image with Extended Bounding Boxes")

    if left_bbox_coords:
        left_pixel_info = extract_pixel_info(image, max_gray, left_bbox_coords)
    else:
        left_pixel_info = []

    if right_bbox_coords:
        right_pixel_info = extract_pixel_info(image, max_gray, right_bbox_coords)
    else:
        right_pixel_info = []

    return left_pixel_info, right_pixel_info

def extract_pixel_info(image, max_value, bbox_coords):
    min_x, min_y, max_x, max_y = bbox_coords
    region = image[min_y:max_y, min_x:max_x]
    half_max = max_value * 0.4

    pixel_info = []
    for y in range(region.shape[0]):
        for x in range(region.shape[1]):
            pixel_value = region[y, x]
            absolute_x = min_x + x
            absolute_y = min_y + y
            if pixel_value > half_max:  # check pixel value
                pixel_info.append((absolute_x, absolute_y))
    return pixel_info

def build_3d_model(all_left_pixel_info, all_right_pixel_info):
    
    #print(all_left_pixel_info)
    #print(all_right_pixel_info)
    
    if all_left_pixel_info and all_right_pixel_info:
        fig = plt.figure()
        ax = fig.add_subplot(111, projection='3d')

        # Create lines for left pixel info
        for i in range(len(all_left_pixel_info) - 1):
            current_layer = all_left_pixel_info[i]
            next_layer = all_left_pixel_info[i + 1]
            draw_lines_between_layers(ax, current_layer, next_layer)
            draw_surface(ax, current_layer, next_layer)  # Add this line

        # Create lines for right pixel info
        for i in range(len(all_right_pixel_info) - 1):
            current_layer = all_right_pixel_info[i]
            next_layer = all_right_pixel_info[i + 1]
            draw_lines_between_layers(ax, current_layer, next_layer)
            draw_surface(ax, current_layer, next_layer)  # Add this line

        # Connect points with max y in left_pixel_info to min y in right_pixel_info
        max_y_right_points = get_max_y_points(all_right_pixel_info)
        min_y_left_points = get_min_y_points(all_left_pixel_info)
        all_points = np.concatenate((max_y_right_points, min_y_left_points))


        # Add surfaces for max_y_left_points and min_y_right_points
        draw_lines_between_max_min(ax, max_y_right_points, min_y_left_points)
        draw_surface(ax, max_y_right_points, min_y_left_points)
        
        
        ax.set_xlabel('X')
        ax.set_ylabel('Y')
        ax.set_zlabel('Z')
        ax.set_title('3D Model with Mesh')

        plt.show()
    else:
        print("No pixel information available to build 3D model.")


def draw_lines_between_layers(ax, current_layer, next_layer):
    # Create dictionaries to hold points grouped by x and y coordinates
    current_layer_by_x = {}
    current_layer_by_y = {}
    next_layer_by_x = {}
    next_layer_by_y = {}

    for x, y, z in current_layer:
        if x not in current_layer_by_x:
            current_layer_by_x[x] = []
        if y not in current_layer_by_y:
            current_layer_by_y[y] = []
        current_layer_by_x[x].append((x, y, z))
        current_layer_by_y[y].append((x, y, z))

    for x, y, z in next_layer:
        if x not in next_layer_by_x:
            next_layer_by_x[x] = []
        if y not in next_layer_by_y:
            next_layer_by_y[y] = []
        next_layer_by_x[x].append((x, y, z))
        next_layer_by_y[y].append((x, y, z))

    # Create lines for current layer
    for key, points in current_layer_by_x.items():
        points = sorted(points, key=lambda point: point[1])
        draw_polyline(ax, points)

    for key, points in current_layer_by_y.items():
        points = sorted(points, key=lambda point: point[0])
        draw_polyline(ax, points)

    # Create lines for next layer
    for key, points in next_layer_by_x.items():
        points = sorted(points, key=lambda point: point[1])
        draw_polyline(ax, points)

    for key, points in next_layer_by_y.items():
        points = sorted(points, key=lambda point: point[0])
        draw_polyline(ax, points)

    # Create lines between layers based on y-coordinates
    for key, points in current_layer_by_y.items():
        if key in next_layer_by_y:
            draw_lines_between_points(ax, points, next_layer_by_y[key])

def draw_polyline(ax, points):
    x = [point[0] for point in points]
    y = [point[1] for point in points]
    z = [point[2] for point in points]
    ax.plot(x, y, z, color='r')

def draw_lines_between_points(ax, points1, points2):
    for point1, point2 in zip(points1, points2):
        ax.plot([point1[0], point2[0]], [point1[1], point2[1]], [point1[2], point2[2]], color='b')

def get_max_y_points(layers):
    max_y_points = []
    for layer in layers:
        max_y = max(layer, key=lambda point: point[1])
        max_y_points.append(max_y)
    return max_y_points

def get_min_y_points(layers):
    min_y_points = []
    for layer in layers:
        min_y = min(layer, key=lambda point: point[1])
        min_y_points.append(min_y)
    return min_y_points


def draw_surface(ax, points1, points2):
    # Combine points from both layers
    points = points1 + points2

    # Extract x, y, z coordinates
    x = [point[0] for point in points]
    y = [point[1] for point in points]
    z = [point[2] for point in points]

    # Create a surface plot
    ax.plot_trisurf(x, y, z, color='lightgrey', alpha=0.5)
    
    
def draw_lines_between_max_min(ax, points1, points2, linewidth=5.0, color='gray'):
    for point1, point2 in zip(points1, points2):
        ax.plot([point1[0], point2[0]], 
                [point1[1], point2[1]], 
                [point1[2], point2[2]], 
                linewidth=linewidth, color=color)




#image_pil = Image.fromarray(cv2.cvtColor(image, cv2.COLOR_BGR2RGB) if len(image.shape) == 3 else image)
    #image_tk = ImageTk.PhotoImage(image_pil)

    #window = tk.Toplevel(root)
    #window.title(title)

    #label = tk.Label(window, image=image_tk)
    #label.image = image_tk
    #label.pack()

# Create the main window
root = tk.Tk()
root.title("Image Thresholding with Erosion and Dilation")

btn_open = tk.Button(root, text="Open Image", command=open_image)
btn_open.pack()

btn_process = tk.Button(root, text="Process Images", command=process_images)
btn_process.pack()

root.mainloop()

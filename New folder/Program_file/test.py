import tkinter as tk
from tkinter import filedialog, messagebox
from PIL import Image, ImageTk
import numpy as np
import matplotlib.pyplot as plt
import math

class LineProfileApp:
    def __init__(self, master):
        self.master = master
        self.master.title("Line Profile Tool")

        self.canvas = tk.Canvas(self.master, width=800, height=600)
        self.canvas.pack()

        # Create frames for better layout management
        self.controls_frame = tk.Frame(self.master)
        self.controls_frame.pack(side=tk.TOP, fill=tk.X)

        # Buttons for image and profile operations
        self.upload_button = tk.Button(self.controls_frame, text="Upload Image", command=self.upload_image)
        self.upload_button.pack(side=tk.LEFT, padx=5, pady=5)

        self.calculate_button = tk.Button(self.controls_frame, text="Calculate and Plot", command=self.calculate_and_plot_profile)
        self.calculate_button.pack(side=tk.LEFT, padx=5, pady=5)

        self.distance_button = tk.Button(self.controls_frame, text="Calculate Distance", command=self.calculate_distance)
        self.distance_button.pack(side=tk.LEFT, padx=5, pady=5)

        self.width_button = tk.Button(self.controls_frame, text="Calculate Width at 50%", command=self.calculate_and_display_width)
        self.width_button.pack(side=tk.LEFT, padx=5, pady=5)

        # Sliders for line thickness
        self.line1_thickness_slider = tk.Scale(self.controls_frame, from_=1, to=10, orient=tk.HORIZONTAL, label="Line 1 Thickness")
        self.line1_thickness_slider.pack(side=tk.LEFT, padx=5, pady=5)

        self.line2_thickness_slider = tk.Scale(self.controls_frame, from_=1, to=10, orient=tk.HORIZONTAL, label="Line 2 Thickness")
        self.line2_thickness_slider.pack(side=tk.LEFT, padx=5, pady=5)

        # Entry boxes for range
        tk.Label(self.controls_frame, text="Start").pack(side=tk.LEFT, padx=5, pady=5)
        self.start_entry = tk.Entry(self.controls_frame, width=5)
        self.start_entry.pack(side=tk.LEFT, padx=5, pady=5)

        tk.Label(self.controls_frame, text="End").pack(side=tk.LEFT, padx=5, pady=5)
        self.end_entry = tk.Entry(self.controls_frame, width=5)
        self.end_entry.pack(side=tk.LEFT, padx=5, pady=5)

        self.line1 = None
        self.line2 = None
        self.active_line = None

        self.canvas.bind("<Button-1>", self.on_click)
        self.canvas.bind("<B1-Motion>", self.on_drag)

        self.line1_coords = None
        self.line2_coords = None

    def upload_image(self):
        self.filepath = filedialog.askopenfilename()
        if self.filepath:
            self.image = Image.open(self.filepath)
            self.image = self.image.convert("L")  # Convert to grayscale
            self.photo = ImageTk.PhotoImage(self.image)
            self.canvas.create_image(0, 0, image=self.photo, anchor=tk.NW)
            
            
    # Vẽ, cập nhật và kiểm tra line 1, line 2
    def on_click(self, event):
        if self.line1 is None:
            self.line1_coords = [0, event.y, self.image.width, event.y]
            self.line1 = self.canvas.create_line(*self.line1_coords, fill="red", width=self.line1_thickness_slider.get())
            self.active_line = 'line1'
        elif self.line2 is None:
            self.line2_coords = [0, event.y, self.image.width, event.y]
            self.line2 = self.canvas.create_line(*self.line2_coords, fill="blue", width=self.line2_thickness_slider.get())
            self.active_line = 'line2'
        else:
            self.active_line = None    # Xác định đường thẳng nào đang được chọn 
            if abs(event.y - self.line1_coords[1]) < abs(event.y - self.line2_coords[1]):
                self.active_line = 'line1'
            else:
                self.active_line = 'line2'
                
                
    # Cập nhật tọa độ và độ dày cho 2 đường line
    def on_drag(self, event):
        if self.active_line == 'line1' and self.line1 is not None:
            self.line1_coords = [0, event.y, self.image.width, event.y]
            self.canvas.coords(self.line1, *self.line1_coords)
            self.canvas.itemconfig(self.line1, width=self.line1_thickness_slider.get())
        elif self.active_line == 'line2' and self.line2 is not None:
            self.line2_coords = [0, event.y, self.image.width, event.y]
            self.canvas.coords(self.line2, *self.line2_coords)
            self.canvas.itemconfig(self.line2, width=self.line2_thickness_slider.get())



    def calculate_and_plot_profile(self):
        plt.figure()
        zi1 = zi2 = None
        if self.line1_coords is not None:
            zi1 = self.plot_profile(self.line1_coords, self.line1_thickness_slider.get(), "red")
        if self.line2_coords is not None:
            zi2 = self.plot_profile(self.line2_coords, self.line2_thickness_slider.get(), "blue")
        plt.xlabel("Position along the line")
        plt.ylabel("Gray level")
        plt.title("Line Profile")
        plt.show()
        return zi1, zi2
    
    
    # Tính toán và vẽ biểu đồ 
    def plot_profile(self, coords, thickness, color):
        y0 = coords[1]
        zi = []

        for i in range(-thickness // 2, thickness // 2 + 1):
            zi.append([self.image.getpixel((x, y0 + i)) for x in range(self.image.width)])
        zi = np.mean(zi, axis=0)
        
        plt.plot(zi, color=color)
        return zi

    # Tính toán khoảng cách 2 điểm có mức xám cao nhất
    def calculate_distance(self):
        if self.line1_coords is None or self.line2_coords is None:
            messagebox.showinfo("Error", "Both lines need to be drawn to calculate the distance.")
            return
        
        zi1, zi2 = self.calculate_and_plot_profile()

        max_pos1 = np.argmax(zi1)
        max_pos2 = np.argmax(zi2)
        
        distance = abs(max_pos2 - max_pos1)
        
        messagebox.showinfo("Distance", f"Distance between the highest gray level points: {distance} pixels")



    def calculate_width_at_50_percent(self, zi, start, end):
        max_gray = np.max(zi)
        half_max_gray = max_gray * 0.5
        print(max_gray)
        indices_above_half_max = np.where(zi[start:end] >= half_max_gray)[0] + start
        
        if len(indices_above_half_max) > 0:
            print(indices_above_half_max[-1])
            print(indices_above_half_max[0])
            width = math.ceil(indices_above_half_max[-1] - indices_above_half_max[0])
            return width
        else:
            return 0

    def calculate_and_display_width(self):
        if self.line1_coords is None or self.line2_coords is None:
            messagebox.showinfo("Error", "Both lines need to be drawn to calculate the width.")
            return
        
        try:
            start = int(self.start_entry.get())
            end = int(self.end_entry.get())
        except ValueError:
            messagebox.showinfo("Error", "Please enter valid start and end values.")
            return
        
        zi1, zi2 = self.calculate_and_plot_profile()

        width1 = self.calculate_width_at_50_percent(zi1, start, end)
        width2 = self.calculate_width_at_50_percent(zi2, start, end)
        
        messagebox.showinfo("Width", f"Width at 50% of max gray level for Line 1: {width1} pixels\n"
                                     f"Width at 50% of max gray level for Line 2: {width2} pixels")

if __name__ == "__main__":
    root = tk.Tk()
    app = LineProfileApp(root)
    root.mainloop()

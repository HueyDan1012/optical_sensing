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

        self.controls_frame = tk.Frame(self.master)
        self.controls_frame.pack(side=tk.TOP, fill=tk.X)

        self.upload_button = tk.Button(self.controls_frame, text="Upload Image", command=self.upload_image)
        self.upload_button.pack(side=tk.LEFT, padx=5, pady=5)

        self.calculate_button = tk.Button(self.controls_frame, text="Calculate and Plot", command=self.calculate_and_plot_profile)
        self.calculate_button.pack(side=tk.LEFT, padx=5, pady=5)

        self.line1_thickness_slider = tk.Scale(self.controls_frame, from_=1, to=10, orient=tk.HORIZONTAL, label="Line 1 Thickness")
        self.line1_thickness_slider.pack(side=tk.LEFT, padx=5, pady=5)

        self.line2_thickness_slider = tk.Scale(self.controls_frame, from_=1, to=10, orient=tk.HORIZONTAL, label="Line 2 Thickness")
        self.line2_thickness_slider.pack(side=tk.LEFT, padx=5, pady=5)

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
            self.active_line = None
            if abs(event.y - self.line1_coords[1]) < abs(event.y - self.line2_coords[1]):
                self.active_line = 'line1'
            else:
                self.active_line = 'line2'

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
        
        if zi1 is not None and zi2 is not None:
            max_pos1 = np.argmax(zi1)
            max_pos2 = np.argmax(zi2)
            distance = abs(max_pos2 - max_pos1)

            # Determine the highest peak overall
            if zi1[max_pos1] > zi2[max_pos2]:
                max_pos = max_pos1
                max_zi = zi1
            else:
                max_pos = max_pos2
                max_zi = zi2

            start = max(max_pos - 15, 0)
            end = min(max_pos + 15, len(max_zi))

            width = self.calculate_width_at_50_percent(max_zi, start, end)

            #plt.annotate(f"Distance: {distance} pixels", xy=(0.5, 0.95), xycoords="axes fraction", ha="center")
            #plt.annotate(f"Width at 50%: {width} pixels", xy=(0.5, 0.9), xycoords="axes fraction", ha="center")

            # Gray vertical and horizontal dashed lines
            plt.axvline(x=max_pos1, color='gray', linestyle='--')
            plt.axvline(x=max_pos2, color='gray', linestyle='--')
            plt.hlines(y=(zi1[max_pos1] + zi2[max_pos2]) / 2, xmin=max_pos1, xmax=max_pos2, colors='gray', linestyles='dashed')

            mid_x = (max_pos1 + max_pos2) / 2
            mid_y = (zi1[max_pos1] + zi2[max_pos2]) / 2
            plt.text(mid_x, mid_y, f"{distance} pixels", color='green', ha='center', va='bottom')

            # Plot peaks and coordinates
            plt.scatter([max_pos1, max_pos2], [zi1[max_pos1], zi2[max_pos2]], color=['red', 'blue'])
            plt.text(max_pos1, zi1[max_pos1], f'{max_pos1}', color='red', ha='center', va='bottom')
            plt.text(max_pos2, zi2[max_pos2], f'{max_pos2}', color='blue', ha='center', va='bottom')
            
            # Show width at 50% position
            plt.hlines(y=np.max(max_zi) * 0.5, xmin=start, xmax=end, colors='gray', linestyles='dashed')
            plt.text(end, np.max(max_zi) * 0.5, f'Width: {width} pixels', color='gray', ha='left', va='bottom')

        plt.xlabel("Position along the line")
        plt.ylabel("Gray level")
        plt.title("Line Profile")
        plt.show()
        return zi1, zi2

    def plot_profile(self, coords, thickness, color):
        y0 = coords[1]
        zi = []

        for i in range(-thickness // 2, thickness // 2 + 1):
            zi.append([self.image.getpixel((x, y0 + i)) for x in range(self.image.width)])
        zi = np.mean(zi, axis=0)
        
        plt.plot(zi, color=color)
        return zi

    def calculate_width_at_50_percent(self, zi, start, end):
        max_gray = np.max(zi)
        half_max_gray = max_gray * 0.5
        indices_above_half_max = np.where(zi[start:end] >= half_max_gray)[0] + start
        
        if len(indices_above_half_max) > 0:
            width = math.ceil(indices_above_half_max[-1] - indices_above_half_max[0])
            return width
        else:
            return 0

if __name__ == "__main__":
    root = tk.Tk()
    app = LineProfileApp(root)
    root.mainloop()

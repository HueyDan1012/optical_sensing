import open3d as o3d
import numpy as np

filePath = "test.ply"
read = o3d.io.read_point_cloud(filePath)
o3d.visualization.draw_geometries(read)
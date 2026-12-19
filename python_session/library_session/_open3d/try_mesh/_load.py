from pathlib import Path
import open3d as o3d
import numpy as np

path = Path(__file__).resolve().parent

# Load point cloud
pcd = o3d.io.read_point_cloud(str(path / ".." / "dataset" / "fragment.ply"))

# Inspect point coordinates
points = np.asarray(pcd.points)

print(pcd)
print("Shape:", points.shape)
print("Min:", points.min(axis=0))
print("Max:", points.max(axis=0))

# Visualize the original point cloud
o3d.visualization.draw_geometries([pcd])

# Load point cloud onto the CUDA device
pcd = o3d.t.io.read_point_cloud(str(path / ".." / "dataset" / "fragment.ply")).cuda()

print("Before:", pcd)

# Perform voxel downsampling on the GPU
pcd = pcd.voxel_down_sample(0.01)

print("After:", pcd)

# Transfer to CPU and visualize the processed point cloud
o3d.visualization.draw([pcd.cpu()])
import open3d as o3d

# Load sample point cloud
dataset = o3d.data.PLYPointCloud()
pcd = o3d.t.io.read_point_cloud(dataset.path)

# CUDA computing
pcd = pcd.cuda()
pcd = pcd.voxel_down_sample(0.01)
pcd.estimate_normals()

# Rendering
o3d.visualization.draw([pcd.cpu()])
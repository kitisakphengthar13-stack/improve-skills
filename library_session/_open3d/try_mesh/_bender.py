from pathlib import Path
import open3d as o3d

path = Path(__file__).resolve().parent
dataset = path / ".." / "dataset"

# Load triangle meshes
bunny = o3d.io.read_triangle_mesh(str(dataset / "BunnyMesh.ply"))
knot = o3d.io.read_triangle_mesh(str(dataset / "KnotMesh.ply"))

bunny.compute_vertex_normals()
knot.compute_vertex_normals()

# Load point clouds
eagle = o3d.io.read_point_cloud(str(dataset / "EaglePointCloud.ply"))
fragment = o3d.io.read_point_cloud(str(dataset / "fragment.ply"))

# Define scene geometry
geometry = [
    {"name": "Bunny", "geometry": bunny, "group": "Triangle Meshes", "is_visible": False},
    {"name": "Knot", "geometry": knot, "group": "Triangle Meshes", "is_visible": False},
    {"name": "Eagle", "geometry": eagle, "group": "Point Clouds", "is_visible": False},
    {"name": "Fragment", "geometry": fragment, "group": "Point Clouds", "is_visible": False}
]

# Visualize the scene
o3d.visualization.draw(geometry=geometry)
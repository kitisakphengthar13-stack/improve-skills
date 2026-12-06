import open3d as o3d
import open3d.visualization.gui as gui
import open3d.visualization.rendering as rendering

app = gui.Application.instance
mesh = o3d.geometry.TriangleMesh
ground_plane = rendering.Scene.GroundPlane

app.initialize()

vis = o3d.visualization.O3DVisualizer("test", 1280, 720)
vis.show_axes = True
vis.show_ground = True
vis.ground_plane = ground_plane.XY

sphere = mesh.create_sphere(1.5).compute_vertex_normals()\
         .paint_uniform_color([0.5, 0.5, 0.2])

vis.add_geometry("sphere", sphere)
vis.add_3d_label([0, 0, 0.5], "(0, 0, 0)")

layout = ((-1.5, 0), (0, 1.5), (1.5, 0), (0, -1.5))
offset = tuple(((x + u) / 2, (y + v) / 2) for (x, y),\
         (u, v) in zip(layout, layout[1:] + layout[:1]))

layers = ((layout, 0), (offset, 1.0), (offset, -1.0), (((0, 0),), 1.75), (((0, 0),), -1.75))

for j, (positions, z) in enumerate(layers):
    for i, (x, y) in enumerate(positions):
        cube = mesh.create_box().compute_vertex_normals()\
               .paint_uniform_color([0.2, 0.6, 0.9]).translate([x - 0.5, y - 0.5, z - 0.5])

        vis.add_geometry(f"cube_{j}_{i}", cube)
        vis.add_3d_label([x, y, z + 0.6], f"({x}, {y}, {z})")

vis.reset_camera_to_default()
app.add_window(vis)
app.run()
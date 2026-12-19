import torch

from pytorch3d.utils import ico_sphere
from pytorch3d.ops import sample_points_from_meshes
from pytorch3d.loss import chamfer_distance
from pytorch3d.vis.plotly_vis import plot_scene, AxisArgs

device = torch.device("cuda:0")

# Create source and target meshes
source = ico_sphere(level=3, device=device)
target = source.scale_verts(1.5)

# Optimize vertex offsets
offsets = torch.zeros_like(source.verts_packed(), requires_grad=True)
optimizer = torch.optim.Adam([offsets], lr=0.01)

# Sample target surface
target_points = sample_points_from_meshes(target, 5000)

# Optimize source geometry
for i in range(5_000):
    optimizer.zero_grad()

    mesh = source.offset_verts(offsets)
    points = sample_points_from_meshes(mesh, 5000)

    loss, _ = chamfer_distance(points, target_points)

    loss.backward()
    optimizer.step()

    print(f"Iteration: {i}, Loss: {loss.item():.6f}")

# Visualize results
mesh = source.offset_verts(offsets.detach())

# Measure mean radius
r_source = torch.linalg.vector_norm(source.verts_packed(), dim=1).mean()
r_target = torch.linalg.vector_norm(target.verts_packed(), dim=1).mean()
r_optimized = torch.linalg.vector_norm(mesh.verts_packed(), dim=1).mean()

print(f"Source radius: {r_source.item():.6f}")
print(f"Target radius: {r_target.item():.6f}")
print(f"Optimized radius: {r_optimized.item():.6f}")
print(f"Radius error: {abs(r_optimized - r_target).item():.6f}")

fig = plot_scene({"Source": {"Sphere": source},
                  "Optimized": {"Mesh": mesh},
                  "Target": {"Mesh": target}},
                 ncols=3,
                 axis_args=AxisArgs(showgrid=True, showticklabels=True,
                                    showaxeslabels=True))

fig.show()
import torch
import plotly.graph_objects as go

from pytorch3d.utils import ico_sphere
from pytorch3d.vis.plotly_vis import plot_scene, AxisArgs
from pytorch3d.renderer import (FoVPerspectiveCameras, look_at_view_transform,
                                MeshRenderer, MeshRasterizer, RasterizationSettings,
                                SoftPhongShader, PointLights, TexturesVertex)

device = torch.device("cuda:0")

# Create mesh
mesh = ico_sphere(level=4, device=device)
colors = torch.tensor([0.2, 0.5, 1.0], device=device, dtype=torch.float32)
mesh.textures = TexturesVertex(verts_features=colors.expand_as(mesh.verts_padded())\
                               .contiguous())

# Camera and lighting
R, T = look_at_view_transform(dist=3.0, elev=25, azim=45, device=device)
cameras = FoVPerspectiveCameras(device=device, R=R, T=T)
lights = PointLights(device=device, location=[[2.0, 3.0, 3.0]])

# CUDA renderer
renderer = MeshRenderer(
    rasterizer=MeshRasterizer(cameras=cameras,
                              raster_settings=RasterizationSettings(image_size=512,
                                                                    blur_radius=0.0,
                                                                    faces_per_pixel=1)),
    shader=SoftPhongShader(device=device, cameras=cameras, lights=lights)
)

with torch.no_grad():
    images = renderer(mesh)

# Interactive geometry view
fig = plot_scene({"Scene": {"Sphere": mesh}},
                 viewpoint_cameras=cameras,
                 axis_args=AxisArgs(showgrid=True, showline=True,
                                    showticklabels=True, showaxeslabels=True))
fig.update_layout(scene=dict(aspectmode="data",
                             xaxis_title="X",
                             yaxis_title="Y",
                             zaxis_title="Z"),
                  height=800)
fig.show()

# Rendered image
rgb = (images[0, ..., :3].clamp(0, 1) * 255).to(torch.uint8).cpu().numpy()
fig = go.Figure(go.Image(z=rgb))
fig.update_layout(title="PyTorch3D - CUDA Rendered Image", width=700, height=700)
fig.show()
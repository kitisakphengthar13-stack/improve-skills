import torch
from pytorch3d.renderer.points.pulsar import Renderer

renderer = Renderer(256, 256, 100).cuda()

torch.cuda.synchronize()

print("Pulsar GPU initialization: PASS")
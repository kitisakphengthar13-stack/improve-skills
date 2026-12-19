import open3d as o3d
from pprint import pprint

print("Open3D:", o3d.__version__)
print("Package:", o3d.__file__)

pprint(o3d._build_config)

print("CUDA available:", o3d.core.cuda.is_available())
print("CUDA devices:", o3d.core.cuda.device_count())
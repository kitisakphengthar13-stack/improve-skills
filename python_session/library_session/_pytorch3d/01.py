import torch
from pytorch3d.ops import knn_points, ball_query, sample_farthest_points

for device in ["cpu", "cuda"]:
    print(f"\n--- {device.upper()} ---")

    points = torch.rand(1, 100, 3, device=device)

    result = knn_points(points, points, K=3)
    print("KNN:", result.dists.shape, result.dists.device)

    result = ball_query(points, points, K=3, radius=0.2)
    print("Ball query:", result.dists.shape, result.dists.device)

    sampled, indices = sample_farthest_points(points, K=10)
    print("Farthest points:", sampled.shape, sampled.device)
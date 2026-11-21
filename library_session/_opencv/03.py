import cv2
import numpy as np

# Create a 2x2 image with four BGR colors
image = np.full((2, 2, 3), 0, dtype=np.uint8)
image[0, 0] = (0, 0, 255)    # Red
image[0, 1] = (0, 255, 0)    # Green
image[1, 0] = (255, 0, 0)    # Blue
image[1, 1] = (255, 255, 255)  # White

# Prepare pixel data and perform K-Means clustering
data = image.reshape(-1, 3).astype(np.float32)
criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 0.2)
compactness, labels, centers = cv2.kmeans(data, 4, None, criteria, 10,
                                          cv2.KMEANS_PP_CENTERS)

print("=== Original Image ===")
print(image)

print("\n=== K-Means Input ===")
print(data)

print("\n=== K-Means Output ===")
print("Compactness:", compactness)
print("Labels:", labels)
print("Centers:", centers)

# Restore label positions
labels = labels.reshape(image.shape[:2])

print("\n=== Reshaped Labels ===")
print(labels)

# Extract each cluster using original pixel colors
for i in range(len(centers)):
    result = np.zeros_like(image)
    result[labels == i] = image[labels == i]

    print(f"\n=== Cluster {i} ===")
    print("Mask:")
    print(labels == i)
    print("Extracted image:")
    print(result)
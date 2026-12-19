from pathlib import Path
import cv2
import numpy as np

image_path = Path(__file__).resolve().parent / "images" / "01.jpg"
image = cv2.imread(str(image_path))

# Prepare pixel data for K-Means
data = image.reshape(-1, 3).astype(np.float32)
criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 0.2)
compactness, labels, centers = cv2.kmeans(data, 2, None, criteria, 10, cv2.KMEANS_PP_CENTERS)

print("\n=== Original Image ===")
print("Shape:", image.shape)
print("Dtype:", image.dtype)
print("Pixels:", image[:3, :3])

print("\n=== K-Means Input ===")
print("Shape:", data.shape)
print("Dtype:", data.dtype)
print("Pixels:", data[:10])

print("\n=== K-Means Output ===")
print("Compactness:", compactness)
print("Labels shape:", labels.shape)
print("Labels:", labels[:10])
print("Centers:", centers)

# Restore cluster labels to image dimensions
labels = labels.reshape(image.shape[:2])

print("\n=== Reshaped Labels ===")
print("Shape:", labels.shape)
print("Labels:", labels[:3, :10])

# Extract clusters while preserving original colors and textures
images = [image]

for i in range(len(centers)):
    mask = (labels == i)[..., None]
    result = np.where(mask, image, 0)
    images.append(result)

    print(f"\n=== Cluster {i} ===")
    print("Mask shape:", mask.shape)
    print("Mask:", mask[:3, :10, 0])
    print("Pixel count:", np.count_nonzero(mask))
    print("Texture shape:", result.shape)
    print("Texture pixels:", result[:3, :3])

# Display results
windows = ("Original", "1", "2")

for name, frame in zip(windows, images):
    cv2.namedWindow(name, cv2.WINDOW_NORMAL)
    cv2.imshow(name, frame)

cv2.waitKey(0)
cv2.destroyAllWindows()
from pathlib import Path
import cv2
import numpy as np

image_path = Path(__file__).resolve().parent / "images" / "01.jpg"
image = cv2.imread(str(image_path))

# Segment image into two color clusters
data = image.reshape(-1, 3).astype(np.float32)
criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 0.2)
compactness, labels, centers = cv2.kmeans(data, 2, None, criteria, 10, cv2.KMEANS_PP_CENTERS)

print(compactness)
print(labels)
print(centers)

# Restore the spatial dimensions of cluster labels
labels = labels.reshape(image.shape[:2])

# Extract clusters while preserving original colors and textures
images = [image]
for i in range(len(centers)):
    result = np.zeros_like(image)
    result[labels == i] = image[labels == i]
    images.append(result)

# Display original image and segmented clusters
windows = ("Original", "1", "2")
for name, frame in zip(windows, images):
    cv2.namedWindow(name, cv2.WINDOW_NORMAL)
    cv2.imshow(name, frame)

cv2.waitKey(0)
cv2.destroyAllWindows()
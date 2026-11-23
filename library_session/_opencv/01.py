from pathlib import Path
import cv2
import numpy as np

path = Path(__file__).resolve().parent
image_path = path / "images" / "03.png"
output = path / "output" / image_path.stem
output.mkdir(parents=True, exist_ok=True)

image = cv2.imread(str(image_path))

# Segment image into color clusters
data = image.reshape(-1, 3).astype(np.float32)
criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 0.2)

n_colors = 4
compactness, labels, centers = cv2.kmeans(data, n_colors, None, criteria, 10, cv2.KMEANS_PP_CENTERS)

# Restore the spatial dimensions of cluster labels
labels = labels.reshape(image.shape[:2])

# Extract clusters while preserving original colors and textures
images = [image]
for i in range(n_colors):
    result = np.zeros_like(image)
    result[labels == i] = image[labels == i]
    images.append(result)

    # Save all cluster pixel values without truncation
    content = f"Shape: {result.shape}\nDtype: {result.dtype}\n\n"
    content += np.array2string(result, threshold=np.inf, max_line_width=200)
    (output / f"cluster_{i}.txt").write_text(content, encoding="utf-8")

# Display original image and segmented clusters
windows = ("Original",) + tuple(str(i) for i in range(n_colors))

for name, frame in zip(windows, images):
    cv2.namedWindow(name, cv2.WINDOW_NORMAL)
    cv2.imshow(name, frame)

cv2.waitKey(0)
cv2.destroyAllWindows()
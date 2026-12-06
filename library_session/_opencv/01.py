
from pathlib import Path
import cv2
import numpy as np

path = Path(__file__).resolve().parent
image = cv2.imread(str(path / "images" / "05.JPG"))

# Reduce pixel-level noise before color segmentation
filtered = cv2.GaussianBlur(image, (5, 5), 0)
hsv = cv2.cvtColor(filtered, cv2.COLOR_BGR2HSV)

# HSV ranges measured from 05.JPG
colors = {
    "Dark Green": ((77, 110, 35), (97, 255, 190)),
    "Bright Green": ((55, 135, 70), (79, 255, 255)),
    "Navy": ((97, 90, 0), (128, 255, 140)),
    "Paper": ((8, 0, 100), (47, 105, 255)),
}

kernel = cv2.getStructuringElement(
    cv2.MORPH_ELLIPSE, (9, 9)
)

for name, (lower, upper) in colors.items():

    # Select pixels belonging to the color range
    mask = cv2.inRange(hsv, lower, upper)

    # Fill small gaps and remove isolated noise
    mask = cv2.morphologyEx(
        mask, cv2.MORPH_CLOSE, kernel
    )
    mask = cv2.morphologyEx(
        mask, cv2.MORPH_OPEN, kernel
    )

    # Extract the largest colored shape.
    # Paper is a background region, not a single object.
    if name != "Paper":
        contours, _ = cv2.findContours(
            mask,
            cv2.RETR_EXTERNAL,
            cv2.CHAIN_APPROX_SIMPLE,
        )

        if not contours:
            continue

        largest = max(contours, key=cv2.contourArea)

        mask = np.zeros(image.shape[:2], dtype=np.uint8)
        cv2.drawContours(mask, [largest], -1, 255, -1)

    # Preserve original image colors and textures
    result = cv2.bitwise_and(image, image, mask=mask)

    cv2.namedWindow(name, cv2.WINDOW_NORMAL)
    cv2.imshow(name, result)

cv2.waitKey(0)
cv2.destroyAllWindows()

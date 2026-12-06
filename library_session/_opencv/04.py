import cv2
import numpy as np

img = np.full((1080, 1920, 3), [250, 100, 50], dtype=np.uint8)

gpu_img = cv2.cuda_GpuMat()
gpu_img.upload(img)

for _ in range(100):
    gpu_rgb = cv2.cuda.cvtColor(gpu_img, cv2.COLOR_BGR2RGB)
    gpu_img = cv2.cuda.cvtColor(gpu_rgb, cv2.COLOR_RGB2BGR)

result = gpu_img.download()

cv2.imshow("test", result)
cv2.waitKey(0)
cv2.destroyAllWindows()

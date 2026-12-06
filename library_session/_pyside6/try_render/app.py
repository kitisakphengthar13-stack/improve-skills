import os
import sys

# Force wgpu to use the Vulkan backend
os.environ["WGPU_BACKEND_TYPE"] = "Vulkan"

from PySide6.QtWidgets import (QApplication, QMainWindow, QWidget,
                               QVBoxLayout, QHBoxLayout, QLabel,
                               QPushButton, QFrame)
from vul_render import VulkanWidget
from style import STYLE


class MainWindow(QMainWindow):

    def __init__(self):
        super().__init__()
        self.setWindowTitle("Rubik 3x3")
        self.resize(720, 540)

        self.renderer = VulkanWidget(self)

        # Viewport toolbar
        reset = QPushButton("Reset")
        reset.clicked.connect(self.renderer.reset)

        toolbar = QHBoxLayout()
        toolbar.addWidget(QLabel("Rubik 3x3"))
        toolbar.addStretch()
        toolbar.addWidget(reset)

        # Wrap the renderer to keep the border outside the GPU canvas
        frame = QFrame()
        frame.setObjectName("viewport")

        frame_layout = QVBoxLayout(frame)
        frame_layout.setContentsMargins(1, 1, 1, 1)
        frame_layout.addWidget(self.renderer)

        # Main layout with an expandable viewport
        central = QWidget()
        layout = QVBoxLayout(central)
        layout.addLayout(toolbar)
        layout.addWidget(frame, 1)

        self.setCentralWidget(central)


if __name__ == "__main__":
    app = QApplication(sys.argv)
    app.setStyle("Fusion")
    app.setStyleSheet(STYLE)

    window = MainWindow()
    window.show()

    sys.exit(app.exec())
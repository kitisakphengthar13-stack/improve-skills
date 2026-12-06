import numpy as np
import open3d as o3d

from PySide6.QtCore import (Qt, QPoint, QVariantAnimation,
                            QEasingCurve, QAbstractAnimation)
from PySide6.QtGui import QCursor
from PySide6.QtWidgets import QDialog, QGridLayout, QPushButton


class RubikLogic:

    def __init__(self, widget, cubies):
        self.widget = widget
        self.cubies = cubies
        self.selected = None
        self.normal = None
        self.layer = []
        self.rotation_axis = None

        # Configure smooth 90-degree layer rotation
        self.animation = QVariantAnimation(widget)
        self.animation.setDuration(300)
        self.animation.setStartValue(0.0)
        self.animation.setEndValue(np.pi / 2)
        self.animation.setEasingCurve(QEasingCurve.Type.InOutCubic)
        self.animation.valueChanged.connect(self.animate_layer)

        # Register GPU picking events
        for cubie in self.cubies:
            cubie.add_event_handler(self.select, "click")

        # Remove the native window frame and drop shadow
        self.popup = QDialog(widget, Qt.WindowType.Popup |
                                     Qt.WindowType.FramelessWindowHint |
                                     Qt.WindowType.NoDropShadowWindowHint)

        self.popup.setAttribute(Qt.WidgetAttribute.WA_TranslucentBackground)
        self.popup.setObjectName("arrowPopup")

        layout = QGridLayout(self.popup)
        layout.setContentsMargins(0, 0, 0, 0)
        layout.setSpacing(2)

        arrows = [
            ("↑", 0, 1, (0, 1)),
            ("←", 1, 0, (-1, 0)),
            ("→", 1, 2, (1, 0)),
            ("↓", 2, 1, (0, -1))
        ]

        for text, row, col, direction in arrows:
            button = QPushButton(text)
            button.setObjectName("arrowButton")
            button.setFixedSize(32, 32)
            button.clicked.connect(
                lambda checked=False, d=direction: self.move(d))
            layout.addWidget(button, row, col)

    def select(self, event):
        # Prevent selection while a layer is rotating
        if self.animation.state() == QAbstractAnimation.State.Running:
            return

        if event.button != 1 or "face_index" not in event.pick_info:
            return

        self.selected = event.target
        geometry = self.selected.geometry

        # Calculate the normal of the selected triangle
        index = event.pick_info["face_index"]
        triangle = geometry.indices.data[index]
        a, b, c = geometry.positions.data[triangle]

        normal = np.cross(b - a, c - a)
        normal /= np.linalg.norm(normal)

        # Transform the face normal into world coordinates
        rotation = self.selected.world.matrix[:3, :3]
        self.normal = np.rint(rotation @ normal).astype(int)

        # Center the direction controls around the mouse position
        self.popup.adjustSize()
        offset = QPoint(self.popup.width() // 2,
                        self.popup.height() // 2)

        self.popup.move(QCursor.pos() - offset)
        self.popup.show()

    def project(self, position):
        # Project world coordinates onto the camera's view plane
        point = self.widget.camera.camera_matrix @ np.append(position, 1)
        ndc = point[:2] / point[3]

        width, height = self.widget.get_logical_size()
        return ndc * np.array([width, height]) / 2

    def move(self, direction):
        center = np.asarray(self.selected.local.position)
        point = center + self.normal * 0.515

        # Find the two grid axes parallel to the selected face
        tangents = np.eye(3, dtype=int)[self.normal == 0]

        origin = self.project(point)
        projected = np.array([
            self.project(point + tangent * 0.5) - origin
            for tangent in tangents
        ])

        projected /= np.linalg.norm(projected, axis=1)[:, None]

        # Match horizontal and vertical controls to the projected axes
        direct = abs(projected[0, 0]) + abs(projected[1, 1])
        swapped = abs(projected[1, 0]) + abs(projected[0, 1])

        if swapped > direct:
            tangents = tangents[::-1]
            projected = projected[::-1]

        index = 0 if direction[0] else 1
        sign = np.sign(np.dot(projected[index], direction))
        movement = tangents[index] * int(sign)

        # Derive the rotation axis from the face normal and movement
        axis = np.cross(self.normal, movement)

        self.popup.close()
        self.rotate_layer(center, axis)

    def rotate_layer(self, center, axis):
        layer_axis = np.argmax(np.abs(axis))
        layer_index = round(center[layer_axis])

        self.rotation_axis = np.asarray(axis, dtype=float)

        # Store initial transforms to avoid accumulating rotation errors
        self.layer = [
            (cubie, cubie.local.matrix.copy())
            for cubie in self.cubies
            if round(cubie.local.position[layer_axis]) == layer_index
        ]

        self.animation.start()

    def animate_layer(self, angle):
        # Generate a rotation matrix from the current angle in radians
        rotation = np.eye(4)
        rotation[:3, :3] = o3d.geometry.get_rotation_matrix_from_axis_angle(
            self.rotation_axis * angle)

        for cubie, initial_matrix in self.layer:
            matrix = rotation @ initial_matrix

            # Restore exact grid alignment after the 90-degree rotation
            if angle >= np.pi / 2:
                matrix = np.rint(matrix)

            cubie.local.matrix = matrix

        self.widget.request_draw()
from itertools import product

import numpy as np
import open3d as o3d
import pygfx as gfx

from pygfx.renderers.wgpu import get_shared
from rendercanvas.qt import QRenderWidget
from logic import RubikLogic


def create_rubik():

    # Face colors indexed by axis and direction
    colors = {
        (0,  1): (0.90, 0.08, 0.08),  # +X: Red
        (0, -1): (1.00, 0.40, 0.05),  # -X: Orange
        (1,  1): (1.00, 1.00, 1.00),  # +Y: White
        (1, -1): (1.00, 0.85, 0.00),  # -Y: Yellow
        (2,  1): (0.05, 0.65, 0.15),  # +Z: Green
        (2, -1): (0.05, 0.25, 0.90)   # -Z: Blue
    }

    def box(size, center, color):
        part = o3d.geometry.TriangleMesh.create_box(*size)

        # Align the box center with the target position
        part.translate(np.asarray(center) - np.asarray(size) / 2)
        part.paint_uniform_color(color)
        return part

    cubies = []
    group = gfx.Group()

    # Enable GPU picking for all cubies
    material = gfx.MeshBasicMaterial(
        color_mode="vertex", pick_write=True)

    for cell in product(range(-1, 2), repeat=3):

        # Build each cubie in its own local coordinate system
        mesh = box((1.0, 1.0, 1.0),
                   (0, 0, 0), (0.06, 0.06, 0.06))

        # Attach stickers according to the initial grid position
        for (axis, sign), color in colors.items():
            if cell[axis] == sign:
                size = np.full(3, 0.80)
                size[axis] = 0.03

                center = np.zeros(3)
                center[axis] = sign * 0.515

                mesh += box(size, center, color)

        # Convert Open3D mesh data into Pygfx geometry buffers
        geometry = gfx.Geometry(
            positions=np.asarray(mesh.vertices, dtype=np.float32),
            indices=np.asarray(mesh.triangles, dtype=np.uint32),
            colors=np.asarray(mesh.vertex_colors, dtype=np.float32)
        )

        # Place each cubie independently in the Rubik grid
        cubie = gfx.Mesh(geometry, material)
        cubie.local.position = cell

        cubies.append(cubie)
        group.add(cubie)

    return group, cubies


class VulkanWidget(QRenderWidget):

    def __init__(self, parent=None):
        super().__init__(parent=parent)

        self.renderer = gfx.WgpuRenderer(self)
        print("Backend:", get_shared().adapter.info["backend_type"])

        self.cube, self.cubies = create_rubik()

        # Store the initial position and orientation of each cubie
        self.initial_transforms = [
            cubie.local.matrix.copy() for cubie in self.cubies
        ]

        self.scene = gfx.Scene()
        self.scene.add(gfx.Background.from_color("#ffffff"), self.cube)

        # Frame the complete Rubik group
        self.camera = gfx.PerspectiveCamera(45)
        self.camera.show_object(self.cube, view_dir=(-1, -0.8, -1))

        # Allow unrestricted camera rotation
        self.controller = gfx.TrackballController(
            self.camera, damping=0, register_events=self.renderer)

        # Connect cubie selection and layer rotation
        self.logic = RubikLogic(self, self.cubies)

        self.request_draw(self.draw)

    def reset(self):
        # Stop any active layer rotation
        self.logic.animation.stop()
        self.logic.popup.close()

        # Restore the original position and orientation of every cubie
        for cubie, matrix in zip(self.cubies, self.initial_transforms):
            cubie.local.matrix = matrix.copy()

        # Clear the current selection
        self.logic.selected = None
        self.logic.normal = None
        self.logic.layer.clear()

        # Restore the initial camera view
        self.camera.show_object(self.cube, view_dir=(-1, -0.8, -1))
        self.request_draw()

    def draw(self):
        self.renderer.render(self.scene, self.camera)
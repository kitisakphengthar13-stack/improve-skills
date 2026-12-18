import sys
import math

from PySide6.QtCore import Qt, QSize, QMargins, QPointF
from PySide6.QtGui import (
    QActionGroup,
    QColor,
    QPainter,
    QPen,
    QFont,
    QPalette,
)
from PySide6.QtWidgets import (
    QApplication,
    QMainWindow,
    QWidget,
    QFrame,
    QLabel,
    QTreeWidget,
    QTreeWidgetItem,
    QPlainTextEdit,
    QComboBox,
    QSpinBox,
    QPushButton,
    QDockWidget,
    QGridLayout,
    QVBoxLayout,
    QFormLayout,
    QStyle,
)
from PySide6.QtCharts import (
    QChart,
    QChartView,
    QLineSeries,
    QValueAxis,
)


# Application stylesheet
QSS = """
/* Base appearance */

QMainWindow {
    background-color: #f0f1f4;
}

QWidget {
    color: #292b31;
}

/* Menu */

QMenuBar {
    background-color: #f0f1f4;
    min-height: 34px;
    spacing: 0px;
    padding: 0px 4px;
}

QMenuBar::item {
    background-color: transparent;
    border: 1px solid transparent;
    border-radius: 4px;
    padding: 5px 10px;
    margin: 0px;
}

QMenuBar::item:selected {
    background-color: #e7e0f5;
}

QMenuBar::item:pressed {
    background-color: #dcd2ef;
}

QMenu {
    background-color: #ffffff;
    border: 1px solid #cbd0d8;
    border-radius: 4px;
    padding: 4px;
}

QMenu::item {
    min-height: 24px;
    padding: 4px 28px;
    border-radius: 3px;
}

QMenu::item:selected {
    background-color: #e7e0f5;
}

QMenu::separator {
    height: 1px;
    background-color: #d6d8de;
    margin: 4px 8px;
}

/* Panels */

QFrame#fixedPanel {
    background-color: #ffffff;
    border: none;
    border-right: 1px solid #cbd0d8;
    border-bottom: 1px solid #cbd0d8;
}

QFrame#dockPanel {
    background-color: #ffffff;
    border: 1px solid #cbd0d8;
    border-radius: 6px;
}

QLabel#fixedTitle {
    background-color: #f5f5f7;
    border-bottom: 1px solid #cbd0d8;
    font-weight: 600;
    padding: 0px 10px;
}

QLabel#dockTitle {
    background-color: #ffffff;
    border-bottom: 1px solid #cbd0d8;
    border-top-left-radius: 6px;
    border-top-right-radius: 6px;
    font-weight: 600;
    padding: 0px 10px;
}

/* Dock widgets */

QDockWidget {
    background-color: #ffffff;
    border: 1px solid #cbd0d8;
    border-radius: 6px;
}

QDockWidget::title {
    background-color: #ffffff;
    border-bottom: 1px solid #cbd0d8;
    border-top-left-radius: 6px;
    border-top-right-radius: 6px;
    text-align: left;
    padding: 7px 10px;
}

QDockWidget::close-button,
QDockWidget::float-button {
    background-color: transparent;
    border: 1px solid transparent;
    border-radius: 4px;
    width: 26px;
    height: 26px;
    icon-size: 18px;
    padding: 0px;
}

QDockWidget::close-button:hover {
    background-color: #fce8e8;
    border-color: #e8b8b8;
}

QDockWidget::float-button:hover {
    background-color: #e7e0f5;
    border-color: #d3c5ed;
}

QDockWidget::close-button:pressed {
    background-color: #efcccc;
}

QDockWidget::float-button:pressed {
    background-color: #dcd2ef;
}

QMainWindow::separator {
    background-color: #f0f1f4;
    width: 6px;
    height: 6px;
}

QMainWindow::separator:hover {
    background-color: #b9a5df;
}

/* Tree view */

QTreeWidget {
    background-color: #ffffff;
    border: none;
    outline: none;
    padding: 4px;
}

QTreeWidget::item {
    min-height: 30px;
    padding: 0px 4px;
    border-radius: 3px;
}

QTreeWidget::item:hover {
    background-color: #f3effa;
}

QTreeWidget::item:selected {
    background-color: #e7e0f5;
    color: #292b31;
}

/* Buttons */

QPushButton {
    background-color: #ffffff;
    border: 1px solid #cbd0d8;
    border-radius: 5px;
    padding: 0px 12px;
}

QPushButton:hover {
    background-color: #f3effa;
    border-color: #7653bf;
}

QPushButton:pressed {
    background-color: #e7e0f5;
}

QPushButton#runButton {
    background-color: #7653bf;
    border: 1px solid #7653bf;
    color: #ffffff;
    font-weight: 600;
}

QPushButton#runButton:hover {
    background-color: #6543ac;
}

QPushButton#runButton:pressed {
    background-color: #543694;
}

QPushButton:disabled {
    background-color: #eeeeee;
    border-color: #dddddd;
    color: #999999;
}

/* Output */

QPlainTextEdit {
    background-color: #ffffff;
    border: none;
    font-family: "Consolas";
    padding: 8px;
}

/* Tabs */

QTabBar::tab {
    background-color: #e8e9ed;
    border: 1px solid #cbd0d8;
    min-height: 28px;
    padding: 4px 12px;
}

QTabBar::tab:selected {
    background-color: #ffffff;
    border-bottom: 2px solid #7653bf;
}

QTabBar::tab:hover:!selected {
    background-color: #f3effa;
}

/* Scroll bars */

QScrollBar:vertical {
    background-color: #f5f5f7;
    width: 12px;
    margin: 0px;
}

QScrollBar:horizontal {
    background-color: #f5f5f7;
    height: 12px;
    margin: 0px;
}

QScrollBar::handle:vertical {
    background-color: #c5c7ce;
    min-height: 30px;
    border: 2px solid #f5f5f7;
    border-radius: 6px;
}

QScrollBar::handle:horizontal {
    background-color: #c5c7ce;
    min-width: 30px;
    border: 2px solid #f5f5f7;
    border-radius: 6px;
}

QScrollBar::handle:hover {
    background-color: #a6a8b0;
}

QScrollBar::add-line,
QScrollBar::sub-line {
    width: 0px;
    height: 0px;
}

QScrollBar::add-page,
QScrollBar::sub-page {
    background-color: transparent;
}

/* Status bar */

QStatusBar {
    background-color: #f0f1f4;
    border-top: 1px solid #cbd0d8;
    min-height: 28px;
}

QStatusBar::item {
    border: none;
}

/* Tooltips */

QToolTip {
    background-color: #ffffff;
    color: #292b31;
    border: 1px solid #cbd0d8;
    padding: 5px 8px;
}
"""


class MainWindow(QMainWindow):
    """Manage the workspace, layouts, and application actions."""

    def __init__(self):
        super().__init__()

        self.setWindowTitle("Workspace")
        self.resize(1440, 900)
        self.setMinimumSize(900, 600)

        self.docks = []
        self.mode = None

        self.setDockNestingEnabled(True)

        self.setup_menu()

        self.statusBar().showMessage("Ready")

        self.set_layout("dock")

    def setup_menu(self):
        """Configure menus, actions, and keyboard shortcuts."""

        menu_bar = self.menuBar()

        file_menu = menu_bar.addMenu("File")
        view_menu = menu_bar.addMenu("View")
        tools_menu = menu_bar.addMenu("Tools")

        file_menu.addAction("Exit", self.close)

        self.fixed_action = view_menu.addAction("Fixed Layout")
        self.dock_action = view_menu.addAction("Dock Layout")

        self.fixed_action.setCheckable(True)
        self.dock_action.setCheckable(True)

        # Keep layout selection mutually exclusive.
        group = QActionGroup(self)
        group.setExclusive(True)
        group.addAction(self.fixed_action)
        group.addAction(self.dock_action)

        self.fixed_action.triggered.connect(
            lambda: self.set_layout("fixed")
        )

        self.dock_action.triggered.connect(
            lambda: self.set_layout("dock")
        )

        run_action = tools_menu.addAction("Run", self.run)

        clear_action = tools_menu.addAction(
            "Clear Output",
            self.clear_output,
        )

        run_action.setShortcut("F5")
        clear_action.setShortcut("Ctrl+L")

        self.panels_menu = view_menu.addMenu("Panels")

        # Reuse actions for direct access from the menu bar.
        menu_bar.addAction(run_action)
        menu_bar.addAction(clear_action)
        menu_bar.addAction(self.fixed_action)
        menu_bar.addAction(self.dock_action)

    def create_explorer(self):
        """Create the project tree with standard Qt icons."""

        tree = QTreeWidget()
        tree.setHeaderHidden(True)
        tree.setIconSize(QSize(20, 20))
        tree.setIndentation(20)

        style = self.style()

        folder_icon = style.standardIcon(
            QStyle.StandardPixmap.SP_DirIcon
        )

        file_icon = style.standardIcon(
            QStyle.StandardPixmap.SP_FileIcon
        )

        project = QTreeWidgetItem(tree, ["Project"])
        project.setIcon(0, folder_icon)

        # Static project hierarchy.
        folders = {
            "Input": ["dataset.csv", "config.json"],
            "Source": ["main.py"],
            "Results": ["output.csv"],
        }

        for name, files in folders.items():
            folder = QTreeWidgetItem(project, [name])
            folder.setIcon(0, folder_icon)

            for filename in files:
                item = QTreeWidgetItem(folder, [filename])
                item.setIcon(0, file_icon)

        tree.expandAll()

        return tree

    def create_chart(self):
        """Configure the chart, data series, and axes."""

        self.series = QLineSeries()

        pen = QPen(QColor("#7653bf"))
        pen.setWidthF(2.0)
        self.series.setPen(pen)

        self.chart = QChart()
        self.chart.addSeries(self.series)
        self.chart.legend().hide()

        self.chart.setBackgroundBrush(QColor("#ffffff"))
        self.chart.setBackgroundRoundness(0)
        self.chart.setMargins(QMargins(8, 8, 8, 8))

        self.chart.layout().setContentsMargins(
            0, 0, 0, 0
        )

        self.chart.setTitle("Results")

        title_font = QFont(QApplication.font())
        title_font.setPointSize(12)
        title_font.setWeight(QFont.Weight.DemiBold)

        self.chart.setTitleFont(title_font)
        self.chart.setTitleBrush(QColor("#292b31"))

        # Configure axis ranges and label formats.
        self.axis_x = QValueAxis()
        self.axis_x.setTitleText("Time (s)")
        self.axis_x.setRange(0, 10)
        self.axis_x.setTickCount(6)
        self.axis_x.setLabelFormat("%.1f")

        self.axis_y = QValueAxis()
        self.axis_y.setTitleText("Value")
        self.axis_y.setRange(0, 100)
        self.axis_y.setTickCount(6)
        self.axis_y.setLabelFormat("%.1f")

        # Apply consistent typography to both axes.
        labels_font = QFont(QApplication.font())
        labels_font.setPointSize(10)

        axis_font = QFont(QApplication.font())
        axis_font.setWeight(QFont.Weight.DemiBold)

        for axis in (self.axis_x, self.axis_y):
            axis.setGridLineColor(QColor("#e2e4e8"))
            axis.setLabelsColor(QColor("#50535a"))
            axis.setTitleBrush(QColor("#292b31"))
            axis.setLabelsFont(labels_font)
            axis.setTitleFont(axis_font)

        self.chart.addAxis(
            self.axis_x,
            Qt.AlignmentFlag.AlignBottom,
        )

        self.chart.addAxis(
            self.axis_y,
            Qt.AlignmentFlag.AlignLeft,
        )

        self.series.attachAxis(self.axis_x)
        self.series.attachAxis(self.axis_y)

        # Avoid an additional frame around the chart.
        chart_view = QChartView(self.chart)
        chart_view.setFrameShape(QFrame.Shape.NoFrame)
        chart_view.setContentsMargins(0, 0, 0, 0)

        chart_view.setRenderHint(
            QPainter.RenderHint.Antialiasing
        )

        return chart_view

    def create_properties(self):
        """Create input controls and execution actions."""

        widget = QWidget()
        widget.setAutoFillBackground(True)

        # Set the background without overriding child widget styles.
        palette = widget.palette()
        palette.setColor(
            QPalette.ColorRole.Window,
            QColor("#ffffff"),
        )
        widget.setPalette(palette)

        layout = QVBoxLayout(widget)
        layout.setContentsMargins(12, 12, 12, 12)
        layout.setSpacing(10)

        form = QFormLayout()
        form.setHorizontalSpacing(12)
        form.setVerticalSpacing(10)

        form.setLabelAlignment(
            Qt.AlignmentFlag.AlignLeft
            | Qt.AlignmentFlag.AlignVCenter
        )

        form.setFieldGrowthPolicy(
            QFormLayout.FieldGrowthPolicy.AllNonFixedFieldsGrow
        )

        self.iterations = QSpinBox()
        self.iterations.setRange(10, 100_000)
        self.iterations.setValue(1000)

        self.precision = QComboBox()
        self.precision.addItems(["Float64", "Float32"])

        self.device = QComboBox()
        self.device.addItems(["CPU", "GPU"])

        self.threads = QSpinBox()
        self.threads.setRange(1, 128)
        self.threads.setValue(8)

        # Retain native controls with consistent minimum heights.
        for field in (
            self.iterations,
            self.precision,
            self.device,
            self.threads,
        ):
            field.setMinimumHeight(34)

        form.addRow("Iterations", self.iterations)
        form.addRow("Precision", self.precision)
        form.addRow("Device", self.device)
        form.addRow("Threads", self.threads)

        run_button = QPushButton("Run")
        run_button.setObjectName("runButton")
        run_button.setMinimumHeight(36)
        run_button.clicked.connect(self.run)

        clear_button = QPushButton("Clear Output")
        clear_button.setMinimumHeight(36)
        clear_button.clicked.connect(self.clear_output)

        layout.addLayout(form)
        layout.addSpacing(4)
        layout.addWidget(run_button)
        layout.addWidget(clear_button)
        layout.addStretch()

        return widget

    def create_output(self):
        """Create a read-only output console."""

        self.output = QPlainTextEdit()
        self.output.setReadOnly(True)
        self.output.setFont(QFont("Consolas", 10))

        self.output.setPlainText(
            "[INFO] Ready."
        )

        return self.output

    def create_panel(self, title, content, dock=False):
        """Wrap content in a panel with layout-specific styling."""

        panel = QFrame()

        panel.setObjectName(
            "dockPanel" if dock else "fixedPanel"
        )

        layout = QVBoxLayout(panel)
        layout.setContentsMargins(0, 0, 0, 0)
        layout.setSpacing(0)

        label = QLabel(title)
        label.setFixedHeight(34)

        label.setObjectName(
            "dockTitle" if dock else "fixedTitle"
        )

        layout.addWidget(label)
        layout.addWidget(content, 1)

        return panel

    def set_layout(self, mode):
        """Switch layouts while preserving input values and results."""

        if self.mode == mode:
            return

        # Preserve application state before rebuilding the layout.
        if self.mode is not None:
            settings = (
                self.iterations.value(),
                self.precision.currentText(),
                self.device.currentText(),
                self.threads.value(),
            )

            points = self.series.points()
            output_text = self.output.toPlainText()

        # Remove existing dock actions and widgets.
        self.panels_menu.clear()

        for dock in self.docks:
            self.removeDockWidget(dock)
            dock.hide()
            dock.deleteLater()

        self.docks.clear()

        central = self.takeCentralWidget()

        if central is not None:
            central.hide()
            central.deleteLater()

        # Rebuild workspace components for the selected layout.
        explorer = self.create_explorer()
        chart = self.create_chart()
        properties = self.create_properties()
        output = self.create_output()

        if mode == "fixed":
            # Arrange panels in a fixed grid.
            central = QWidget()
            grid = QGridLayout(central)

            grid.setContentsMargins(0, 0, 0, 0)
            grid.setSpacing(0)

            grid.addWidget(
                self.create_panel("Explorer", explorer),
                0, 0, 2, 1,
            )

            grid.addWidget(
                self.create_panel("Visualization", chart),
                0, 1,
            )

            grid.addWidget(
                self.create_panel("Properties", properties),
                0, 2,
            )

            grid.addWidget(
                self.create_panel("Output", output),
                1, 1, 1, 2,
            )

            # Distribute available space proportionally.
            grid.setColumnStretch(0, 2)
            grid.setColumnStretch(1, 7)
            grid.setColumnStretch(2, 3)

            grid.setRowStretch(0, 4)
            grid.setRowStretch(1, 1)

            self.setCentralWidget(central)
            self.panels_menu.setEnabled(False)

        else:
            # Keep visualization as the central workspace.
            self.setCentralWidget(
                self.create_panel(
                    "Visualization",
                    chart,
                    dock=True,
                )
            )

            # Define the initial docking areas.
            panels = [
                (
                    "Explorer",
                    explorer,
                    Qt.DockWidgetArea.LeftDockWidgetArea,
                ),
                (
                    "Properties",
                    properties,
                    Qt.DockWidgetArea.RightDockWidgetArea,
                ),
                (
                    "Output",
                    output,
                    Qt.DockWidgetArea.BottomDockWidgetArea,
                ),
            ]

            for title, content, area in panels:
                dock = QDockWidget(title, self)
                dock.setObjectName(title)

                dock.setAllowedAreas(
                    Qt.DockWidgetArea.AllDockWidgetAreas
                )

                dock.setFeatures(
                    QDockWidget.DockWidgetFeature.DockWidgetMovable
                    | QDockWidget.DockWidgetFeature.DockWidgetFloatable
                    | QDockWidget.DockWidgetFeature.DockWidgetClosable
                )

                dock.setWidget(content)
                self.addDockWidget(area, dock)

                # Allow closed docks to be reopened from the menu.
                self.panels_menu.addAction(
                    dock.toggleViewAction()
                )

                self.docks.append(dock)

            self.panels_menu.setEnabled(True)

            # Assign bottom corners to adjacent dock areas.
            self.setCorner(
                Qt.Corner.BottomLeftCorner,
                Qt.DockWidgetArea.LeftDockWidgetArea,
            )

            self.setCorner(
                Qt.Corner.BottomRightCorner,
                Qt.DockWidgetArea.BottomDockWidgetArea,
            )

            # Set initial dimensions without locking dock sizes.
            self.resizeDocks(
                [self.docks[0], self.docks[1]],
                [240, 320],
                Qt.Orientation.Horizontal,
            )

            self.resizeDocks(
                [self.docks[2]],
                [200],
                Qt.Orientation.Vertical,
            )

        # Restore input values, chart data, and output history.
        if self.mode is not None:
            self.iterations.setValue(settings[0])
            self.precision.setCurrentText(settings[1])
            self.device.setCurrentText(settings[2])
            self.threads.setValue(settings[3])

            self.series.replace(points)
            self.output.setPlainText(output_text)

        # Synchronize the active layout and menu selection.
        self.mode = mode

        self.fixed_action.setChecked(mode == "fixed")
        self.dock_action.setChecked(mode == "dock")

        self.statusBar().showMessage(
            f"{mode.capitalize()} Layout"
        )

    def run(self):
        """Generate data points and update the visualization."""

        iterations = self.iterations.value()

        points = []

        # Evaluate the function over the time interval [0, 10].
        for i in range(iterations + 1):
            x = i / iterations * 10.0
            y = 15.0 + 7.0 * x + 5.0 * math.sin(x * 2.0)

            points.append(QPointF(x, y))

        # Replace the series in a single batch update.
        self.series.replace(points)

        self.output.appendPlainText(
            f"\n[INFO] Computation completed.\n"
            f"[INFO] Iterations: {iterations}\n"
            f"[INFO] Generated points: {len(points)}"
        )

        self.statusBar().showMessage(
            "Computation completed"
        )

    def clear_output(self):
        """Clear the output console."""

        self.output.clear()


if __name__ == "__main__":
    app = QApplication(sys.argv)

    # Configure application-wide style and typography.
    app.setApplicationName("Workspace")
    app.setStyle("Fusion")
    app.setFont(QFont("Segoe UI", 11))
    app.setStyleSheet(QSS)

    window = MainWindow()
    window.show()

    sys.exit(app.exec())
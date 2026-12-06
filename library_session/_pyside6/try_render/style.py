# Windows 10-inspired light theme with rectangular controls

STYLE = """
/* Global typography and background */
QWidget {
    font-family: "Segoe UI";
    font-size: 13px;
    color: #202020;
    background-color: #ffffff;
    border-radius: 0px;
}

/* Button appearance and interaction states */
QPushButton {
    background-color: #f5f5f5;
    border: 1px solid #adadad;
    padding: 6px 18px;
}

QPushButton:hover {
    background-color: #e5f1fb;
    border-color: #0078d7;
}

QPushButton:pressed {
    background-color: #cce4f7;
    border-color: #005499;
}

QPushButton:disabled {
    background-color: #cccccc;
    color: #838383;
}

/* Input fields */
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
    background-color: #ffffff;
    border: 1px solid #adadad;
    padding: 4px;
}

QLineEdit:focus, QComboBox:focus,
QSpinBox:focus, QDoubleSpinBox:focus {
    border-color: #0078d7;
}

/* Status bar separator */
QStatusBar {
    border-top: 1px solid #d0d0d0;
}

QToolTip {
    background-color: #ffffff;
    color: #202020;
    border: 1px solid #adadad;
    padding: 4px;
}

/* Viewport border */
QFrame#viewport {
    background-color: #ffffff;
    border: 1px solid #adadad;
    border-radius: 0px;
}

/* Transparent popup container */
QDialog#arrowPopup {
    background-color: transparent;
    border: none;
}

/* Rubik direction buttons */
QPushButton#arrowButton {
    font-family: "Segoe UI Symbol";
    font-size: 20px;
    padding: 0px;
    color: #202020;
}
"""
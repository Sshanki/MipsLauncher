// SPDX-License-Identifier: GPL-3.0-only
#include "PugTheme.h"

#include <QObject>

QString PugTheme::id()
{
    switch (m_variant) {
        case Variant::MipsDark:
            return "mips_dark";
        case Variant::MipsLight:
            return "mips_light";
        case Variant::Fawn:
            return "pug_fawn";
        case Variant::Black:
            return "pug_black";
        case Variant::Cream:
            return "pug_cream";
    }
    return "mips_dark";
}

QString PugTheme::name()
{
    switch (m_variant) {
        case Variant::MipsDark:
            return QObject::tr("Mips Dark");
        case Variant::MipsLight:
            return QObject::tr("Mips Light");
        case Variant::Fawn:
            return QObject::tr("Pug: Fawn");
        case Variant::Black:
            return QObject::tr("Pug: Black");
        case Variant::Cream:
            return QObject::tr("Pug: Cream");
    }
    return QObject::tr("Mips");
}

QString PugTheme::tooltip()
{
    switch (m_variant) {
        case Variant::MipsDark:
            return QObject::tr("Flat graphite theme with an apricot accent.");
        case Variant::MipsLight:
            return QObject::tr("Flat light theme with an apricot accent.");
        case Variant::Fawn:
            return QObject::tr("Warm dark theme in the color of a fawn pug.");
        case Variant::Black:
            return QObject::tr("Deep dark theme with a soft apricot accent, like a black pug.");
        case Variant::Cream:
            return QObject::tr("Light creamy theme.");
    }
    return "";
}

QColor PugTheme::fadeColor()
{
    return basePalette().color(QPalette::Window);
}

QPalette PugTheme::basePalette() const
{
    QPalette p;
    QColor window, base, alt, button, text, highlight, highlightedText, link;
    switch (m_variant) {
        case Variant::MipsDark:  // graphite, apricot accent
            window = QColor(40, 42, 46);
            base = QColor(32, 34, 37);
            alt = QColor(37, 39, 42);
            button = QColor(52, 55, 60);
            text = QColor(232, 233, 235);
            highlight = QColor(232, 160, 92);
            highlightedText = QColor(28, 22, 18);
            link = QColor(240, 180, 120);
            break;
        case Variant::MipsLight:  // Adwaita-like light, apricot accent
            window = QColor(246, 245, 244);
            base = QColor(255, 255, 255);
            alt = QColor(250, 249, 248);
            button = QColor(238, 236, 234);
            text = QColor(46, 52, 54);
            highlight = QColor(222, 128, 60);
            highlightedText = QColor(255, 255, 255);
            link = QColor(190, 100, 40);
            break;
        case Variant::Fawn:  // warm brown dark, apricot accent
            window = QColor(58, 46, 38);
            base = QColor(43, 34, 28);
            alt = QColor(50, 40, 33);
            button = QColor(72, 58, 48);
            text = QColor(245, 230, 211);
            highlight = QColor(222, 170, 105);
            highlightedText = QColor(30, 22, 16);
            link = QColor(240, 190, 120);
            break;
        case Variant::Black:  // near-black, soft apricot accent
            window = QColor(30, 28, 28);
            base = QColor(20, 19, 19);
            alt = QColor(26, 24, 24);
            button = QColor(44, 41, 40);
            text = QColor(236, 228, 220);
            highlight = QColor(232, 180, 120);
            highlightedText = QColor(20, 16, 14);
            link = QColor(240, 190, 130);
            break;
        case Variant::Cream:  // light
            window = QColor(246, 236, 218);
            base = QColor(255, 250, 240);
            alt = QColor(250, 241, 224);
            button = QColor(236, 222, 199);
            text = QColor(60, 44, 32);
            highlight = QColor(205, 140, 70);
            highlightedText = QColor(255, 250, 240);
            link = QColor(170, 100, 40);
            break;
    }
    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, base);
    p.setColor(QPalette::AlternateBase, alt);
    p.setColor(QPalette::ToolTipBase, base);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, button);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, QColor(255, 90, 70));
    p.setColor(QPalette::Link, link);
    p.setColor(QPalette::Highlight, highlight);
    p.setColor(QPalette::HighlightedText, highlightedText);
    p.setColor(QPalette::PlaceholderText, isDark() ? text.darker(170) : text.lighter(250));
    return p;
}

QPalette PugTheme::colorScheme()
{
    QPalette p = basePalette();
    return fadeInactive(p, fadeAmount(), p.color(QPalette::Window));
}

namespace {
QString rgba(const QColor& c, int alpha)
{
    return QString("rgba(%1, %2, %3, %4)").arg(c.red()).arg(c.green()).arg(c.blue()).arg(alpha);
}
}  // namespace

QString PugTheme::appStyleSheet()
{
    const QPalette p = basePalette();
    const QColor window = p.color(QPalette::Window);
    const QColor base = p.color(QPalette::Base);
    const QColor button = p.color(QPalette::Button);
    const QColor text = p.color(QPalette::Text);
    const QColor accent = p.color(QPalette::Highlight);
    const QColor onAccent = p.color(QPalette::HighlightedText);

    const bool dark = isDark();
    const QColor border = dark ? window.lighter(135) : window.darker(112);
    const QColor buttonHover = dark ? button.lighter(118) : button.darker(105);
    const QString hover = rgba(text, dark ? 22 : 16);
    const QString pressed = rgba(text, dark ? 34 : 26);
    const QString accentSoft = rgba(accent, dark ? 70 : 55);
    const QColor handle = dark ? window.lighter(175) : window.darker(135);

    QString qss = R"(
QMainWindow, QDialog { background: %window%; }
QToolTip { background: %base%; color: %text%; border: 1px solid %border%; border-radius: 6px; padding: 4px 8px; }

QToolBar { background: %window%; border: none; padding: 4px 6px; spacing: 4px; }
QToolBar::separator { background: %border%; width: 1px; margin: 6px 4px; }
QToolBar QToolButton { background: transparent; border: none; border-radius: 6px; padding: 5px 8px; }
QToolBar QToolButton:hover { background: %hover%; }
QToolBar QToolButton:pressed, QToolBar QToolButton:checked { background: %accentSoft%; }
QToolBar QToolButton::menu-button { border: none; width: 14px; }

QStatusBar { background: %window%; border-top: 1px solid %border%; }
QStatusBar::item { border: none; }
QSplitter::handle { background: %border%; }
QSplitter::handle:horizontal { width: 1px; }
QSplitter::handle:vertical { height: 1px; }

QPushButton { background: %button%; color: %text%; border: 1px solid %border%; border-radius: 6px; padding: 5px 14px; min-height: 18px; }
QPushButton:hover { background: %buttonHover%; }
QPushButton:pressed { background: %pressed%; }
QPushButton:default { background: %accent%; color: %onAccent%; border-color: %accent%; }
QPushButton:default:hover { background: %accentHover%; }
QPushButton:disabled { color: %disabledText%; }
QPushButton:flat { background: transparent; border: none; }
QPushButton::menu-indicator { subcontrol-position: right center; right: 6px; }

QToolButton { border-radius: 6px; }
QToolButton:hover { background: %hover%; }

QLineEdit, QPlainTextEdit, QTextEdit, QTextBrowser, QSpinBox, QDoubleSpinBox, QComboBox {
    background: %base%; color: %text%; border: 1px solid %border%; border-radius: 6px; padding: 4px 6px;
    selection-background-color: %accent%; selection-color: %onAccent%;
}
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border: 1px solid %accent%; }
QComboBox:hover, QLineEdit:hover, QSpinBox:hover { border-color: %borderHover%; }
QComboBox::drop-down { border: none; width: 22px; }
QComboBox QAbstractItemView { background: %base%; border: 1px solid %border%; border-radius: 6px; padding: 4px; outline: none; }
QSpinBox::up-button, QSpinBox::down-button, QDoubleSpinBox::up-button, QDoubleSpinBox::down-button { border: none; width: 16px; }

QMenuBar { background: %window%; }
QMenuBar::item { padding: 4px 10px; border-radius: 5px; background: transparent; }
QMenuBar::item:selected { background: %hover%; }
QMenu { background: %base%; border: 1px solid %border%; border-radius: 8px; padding: 6px; }
QMenu::item { padding: 6px 24px 6px 12px; border-radius: 5px; }
QMenu::item:selected { background: %accent%; color: %onAccent%; }
QMenu::separator { height: 1px; background: %border%; margin: 5px 8px; }
QMenu::icon { padding-left: 6px; }

QListView, QTreeView, QTableView { background: %base%; border: 1px solid %border%; border-radius: 8px; outline: none; }
QListView::item, QTreeView::item { border-radius: 5px; padding: 3px; }
QListView::item:hover, QTreeView::item:hover { background: %hover%; }
QListView::item:selected, QTreeView::item:selected { background: %accent%; color: %onAccent%; }
QHeaderView::section { background: %window%; color: %text%; border: none; border-bottom: 1px solid %border%; padding: 5px 8px; }
QTableView { gridline-color: %border%; }

QTabWidget::pane { border: 1px solid %border%; border-radius: 8px; top: -1px; background: %window%; }
QTabBar::tab { background: transparent; color: %text%; border: none; border-bottom: 2px solid transparent; padding: 6px 14px; margin-right: 2px; }
QTabBar::tab:hover { background: %hover%; border-top-left-radius: 6px; border-top-right-radius: 6px; }
QTabBar::tab:selected { border-bottom: 2px solid %accent%; }

QGroupBox { border: 1px solid %border%; border-radius: 8px; margin-top: 14px; padding: 8px 6px 6px 6px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }

QProgressBar { background: %button%; border: none; border-radius: 5px; text-align: center; min-height: 10px; color: %text%; }
QProgressBar::chunk { background: %accent%; border-radius: 5px; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: %handle%; border-radius: 4px; min-height: 28px; }
QScrollBar::handle:horizontal { background: %handle%; border-radius: 4px; min-width: 28px; }
QScrollBar::handle:hover { background: %accent%; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: none; }

QSlider::groove:horizontal { height: 4px; background: %button%; border-radius: 2px; }
QSlider::sub-page:horizontal { background: %accent%; border-radius: 2px; }
QSlider::handle:horizontal { background: %accent%; width: 14px; height: 14px; margin: -5px 0; border-radius: 7px; }
)";

    const QList<std::pair<QString, QString>> vars{
        { "%window%", window.name() },
        { "%base%", base.name() },
        { "%button%", button.name() },
        { "%buttonHover%", buttonHover.name() },
        { "%text%", text.name() },
        { "%disabledText%", rgba(text, 110) },
        { "%border%", border.name() },
        { "%borderHover%", (dark ? border.lighter(130) : border.darker(120)).name() },
        { "%hover%", hover },
        { "%pressed%", pressed },
        { "%accent%", accent.name() },
        { "%accentHover%", (dark ? accent.lighter(110) : accent.darker(108)).name() },
        { "%accentSoft%", accentSoft },
        { "%onAccent%", onAccent.name() },
        { "%handle%", handle.name() },
    };
    for (const auto& [key, value] : vars) {
        qss.replace(key, value);
    }
    return qss;
}

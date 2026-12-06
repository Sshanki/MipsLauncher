// SPDX-License-Identifier: GPL-3.0-only
#include "PugTheme.h"

#include <QObject>

QString PugTheme::id()
{
    switch (m_variant) {
        case Variant::Fawn:
            return "pug_fawn";
        case Variant::Black:
            return "pug_black";
        case Variant::Cream:
            return "pug_cream";
    }
    return "pug_fawn";
}

QString PugTheme::name()
{
    switch (m_variant) {
        case Variant::Fawn:
            return QObject::tr("Pug: Fawn");
        case Variant::Black:
            return QObject::tr("Pug: Black");
        case Variant::Cream:
            return QObject::tr("Pug: Cream");
    }
    return QObject::tr("Pug");
}

QString PugTheme::tooltip()
{
    switch (m_variant) {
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
    return colorScheme().color(QPalette::Window);
}

QPalette PugTheme::colorScheme()
{
    QPalette p;
    QColor window, base, alt, button, text, highlight, highlightedText, link, tip;
    switch (m_variant) {
        case Variant::Fawn:  // warm brown dark, apricot accent
            window = QColor(58, 46, 38);
            base = QColor(43, 34, 28);
            alt = QColor(50, 40, 33);
            button = QColor(70, 56, 46);
            text = QColor(245, 230, 211);
            highlight = QColor(222, 170, 105);
            highlightedText = QColor(30, 22, 16);
            link = QColor(240, 190, 120);
            tip = QColor(222, 170, 105);
            break;
        case Variant::Black:  // near-black, soft apricot accent
            window = QColor(30, 28, 28);
            base = QColor(20, 19, 19);
            alt = QColor(26, 24, 24);
            button = QColor(42, 39, 38);
            text = QColor(236, 228, 220);
            highlight = QColor(232, 180, 120);
            highlightedText = QColor(20, 16, 14);
            link = QColor(240, 190, 130);
            tip = QColor(232, 180, 120);
            break;
        case Variant::Cream:  // light
            window = QColor(246, 236, 218);
            base = QColor(255, 250, 240);
            alt = QColor(250, 241, 224);
            button = QColor(236, 220, 195);
            text = QColor(60, 44, 32);
            highlight = QColor(205, 140, 70);
            highlightedText = QColor(255, 250, 240);
            link = QColor(170, 100, 40);
            tip = QColor(205, 140, 70);
            break;
    }
    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, base);
    p.setColor(QPalette::AlternateBase, alt);
    p.setColor(QPalette::ToolTipBase, tip);
    p.setColor(QPalette::ToolTipText, highlightedText);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, button);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, QColor(255, 90, 70));
    p.setColor(QPalette::Link, link);
    p.setColor(QPalette::Highlight, highlight);
    p.setColor(QPalette::HighlightedText, highlightedText);
    p.setColor(QPalette::PlaceholderText, text.darker(160));
    return fadeInactive(p, fadeAmount(), window);
}

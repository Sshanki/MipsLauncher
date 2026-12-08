// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Mips Launcher - pug-themed fork of Prism Launcher
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QColor>
#include <QString>
#include "FusionTheme.h"

/// Built-in Mips widget themes: flat, rounded, modern-desktop look (Arc/Adwaita style),
/// in neutral (Mips Dark / Mips Light) and pug-colored (Fawn / Black / Cream) palettes.
class PugTheme : public FusionTheme {
   public:
    enum class Variant { MipsDark, MipsLight, Fawn, Black, Cream };

    explicit PugTheme(Variant variant) : m_variant(variant) {}
    virtual ~PugTheme() {}

    QString id() override;
    QString name() override;
    QString tooltip() override;
    bool hasStyleSheet() override { return true; }
    QString appStyleSheet() override;
    QPalette colorScheme() override;
    double fadeAmount() override { return 0.5; }
    QColor fadeColor() override;

   private:
    bool isDark() const { return m_variant != Variant::MipsLight && m_variant != Variant::Cream; }
    QPalette basePalette() const;

    Variant m_variant;
};

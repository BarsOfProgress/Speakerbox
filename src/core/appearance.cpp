/*
 * Speakerbox Music Player
 * Copyright 2026, Jonas Kvinge <jonas@jkvinge.net>
 *
 * Speakerbox is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Speakerbox is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Speakerbox.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "config.h"

#include <QApplication>
#include <QObject>
#include <QString>
#include <QList>
#include <QMap>
#include <QPalette>
#include <QColor>

#include "settings.h"
#include "appearance.h"
#include "constants/appearancesettings.h"
#include "utilities/colorutils.h"
#include "utilities/styleutils.h"

Appearance::Appearance(QObject *parent) : QObject(parent), system_palette_(QApplication::palette()) {}

namespace {

bool IsTextColorRole(const QPalette::ColorRole color_role) {

  return color_role == QPalette::WindowText || color_role == QPalette::Text || color_role == QPalette::ButtonText || color_role == QPalette::BrightText || color_role == QPalette::PlaceholderText;

}

QPalette::ColorRole BackgroundRoleForTextRole(const QPalette::ColorRole color_role) {

  switch (color_role) {
    case QPalette::Text:
    case QPalette::PlaceholderText:
      return QPalette::Base;
    case QPalette::ButtonText:
      return QPalette::Button;
    default:
      return QPalette::Window;
  }

}

QColor DimmedTextColor(const QColor &text_color, const QColor &background_color) {

  return QColor((text_color.red() + background_color.red()) / 2, (text_color.green() + background_color.green()) / 2, (text_color.blue() + background_color.blue()) / 2);

}

QColor MixColors(const QColor &base, const QColor &color, const float amount) {

  return QColor::fromRgbF(base.redF() + (color.redF() - base.redF()) * amount,
                          base.greenF() + (color.greenF() - base.greenF()) * amount,
                          base.blueF() + (color.blueF() - base.blueF()) * amount);

}

}  // namespace

const QList<Appearance::ColorRole> &Appearance::ColorRoles() {

  static const QList<ColorRole> color_roles = {
    { QPalette::Window, QLatin1String(AppearanceSettings::kColorWindow) },
    { QPalette::WindowText, QLatin1String(AppearanceSettings::kColorWindowText) },
    { QPalette::Base, QLatin1String(AppearanceSettings::kColorBase) },
    { QPalette::AlternateBase, QLatin1String(AppearanceSettings::kColorAlternateBase) },
    { QPalette::Text, QLatin1String(AppearanceSettings::kColorText) },
    { QPalette::Button, QLatin1String(AppearanceSettings::kColorButton) },
    { QPalette::ButtonText, QLatin1String(AppearanceSettings::kColorButtonText) },
    { QPalette::BrightText, QLatin1String(AppearanceSettings::kColorBrightText) },
    { QPalette::PlaceholderText, QLatin1String(AppearanceSettings::kColorPlaceholderText) },
    { QPalette::ToolTipBase, QLatin1String(AppearanceSettings::kColorToolTipBase) },
    { QPalette::ToolTipText, QLatin1String(AppearanceSettings::kColorToolTipText) }
  };

  return color_roles;

}

const QMap<QPalette::ColorRole, QColor> &Appearance::DarkColors() {

  static const QMap<QPalette::ColorRole, QColor> dark_colors = {
    { QPalette::Window, QColor(53, 53, 53) },
    { QPalette::WindowText, QColor(240, 240, 240) },
    { QPalette::Base, QColor(35, 35, 35) },
    { QPalette::AlternateBase, QColor(53, 53, 53) },
    { QPalette::Text, QColor(240, 240, 240) },
    { QPalette::Button, QColor(53, 53, 53) },
    { QPalette::ButtonText, QColor(240, 240, 240) },
    { QPalette::BrightText, QColor(255, 80, 80) },
    { QPalette::PlaceholderText, QColor(140, 140, 140) },
    { QPalette::ToolTipBase, QColor(53, 53, 53) },
    { QPalette::ToolTipText, QColor(240, 240, 240) }
  };

  return dark_colors;

}

const QList<Appearance::Accent> &Appearance::Accents() {

  // Append new colors at the end to keep saved accent indices stable.
  static const QList<Accent> accents = {
    { QT_TR_NOOP("Purple"), QColor(118, 84, 180) },
    { QT_TR_NOOP("Indigo"), QColor(77, 75, 171) },
    { QT_TR_NOOP("Blue"), QColor(42, 97, 178) },
    { QT_TR_NOOP("Sky"), QColor(0, 110, 150) },
    { QT_TR_NOOP("Cyan"), QColor(0, 113, 127) },
    { QT_TR_NOOP("Teal"), QColor(0, 115, 103) },
    { QT_TR_NOOP("Emerald"), QColor(22, 115, 74) },
    { QT_TR_NOOP("Green"), QColor(63, 115, 41) },
    { QT_TR_NOOP("Olive"), QColor(104, 105, 36) },
    { QT_TR_NOOP("Gold"), QColor(135, 95, 13) },
    { QT_TR_NOOP("Orange"), QColor(165, 77, 26) },
    { QT_TR_NOOP("Coral"), QColor(174, 66, 65) },
    { QT_TR_NOOP("Red"), QColor(175, 52, 69) },
    { QT_TR_NOOP("Pink"), QColor(162, 58, 110) },
    { QT_TR_NOOP("Plum"), QColor(131, 70, 133) },
    { QT_TR_NOOP("Lavender"), QColor(180, 154, 239) },
    { QT_TR_NOOP("Periwinkle"), QColor(151, 161, 249) },
    { QT_TR_NOOP("Denim"), QColor(89, 119, 159) },
    { QT_TR_NOOP("Ice blue"), QColor(136, 202, 239) },
    { QT_TR_NOOP("Mint"), QColor(122, 220, 185) },
    { QT_TR_NOOP("Sage"), QColor(152, 179, 137) },
    { QT_TR_NOOP("Lime"), QColor(159, 209, 94) },
    { QT_TR_NOOP("Chartreuse"), QColor(210, 221, 101) },
    { QT_TR_NOOP("Amber"), QColor(237, 174, 52) },
    { QT_TR_NOOP("Peach"), QColor(247, 168, 130) },
    { QT_TR_NOOP("Rose"), QColor(232, 143, 162) },
    { QT_TR_NOOP("Magenta"), QColor(196, 78, 182) },
    { QT_TR_NOOP("Mauve"), QColor(183, 143, 186) },
    { QT_TR_NOOP("Cocoa"), QColor(140, 92, 73) },
    { QT_TR_NOOP("Slate"), QColor(113, 122, 139) },
  };

  return accents;

}

QString Appearance::StyleForTheme(const QString &style, const AppearanceSettings::ThemeMode mode) {
  return mode != AppearanceSettings::ThemeMode::System && !Utilities::StyleHasCustomPaletteColorsSupport(style)
      ? QStringLiteral("Fusion") : style;
}

QPalette Appearance::ThemePalette(QPalette palette, const AppearanceSettings::ThemeMode mode, const int accent_index,
                                 const QMap<QPalette::ColorRole, QColor> &custom_colors) {

  using AppearanceSettings::ThemeMode;
  QMap<QPalette::ColorRole, QColor> colors = custom_colors;
  if (mode == ThemeMode::Light) {
    colors = {
      { QPalette::Window, QColor(242, 242, 244) },
      { QPalette::WindowText, QColor(32, 32, 36) },
      { QPalette::Base, Qt::white },
      { QPalette::AlternateBase, QColor(245, 245, 247) },
      { QPalette::Text, QColor(32, 32, 36) },
      { QPalette::Button, QColor(234, 234, 237) },
      { QPalette::ButtonText, QColor(32, 32, 36) },
      { QPalette::BrightText, QColor(175, 52, 69) },
      { QPalette::PlaceholderText, QColor(100, 100, 108) },
      { QPalette::ToolTipBase, QColor(248, 248, 250) },
      { QPalette::ToolTipText, QColor(32, 32, 36) },
      { QPalette::Mid, QColor(170, 170, 177) },
    };
  }
  else if (mode == ThemeMode::Dark || mode == ThemeMode::Oled) {
    colors = DarkColors();
    colors[QPalette::Mid] = QColor(82, 82, 82);
    if (mode == ThemeMode::Oled) {
      colors[QPalette::Base] = Qt::black;
      colors[QPalette::Window] = QColor(13, 13, 13);
      colors[QPalette::AlternateBase] = QColor(17, 17, 17);
      colors[QPalette::Button] = QColor(25, 25, 25);
      colors[QPalette::ToolTipBase] = QColor(25, 25, 25);
    }
  }

  // Only set the active and inactive color groups here, the disabled color group is handled below so that disabled widgets still look greyed out with a custom color set.
  for (QMap<QPalette::ColorRole, QColor>::const_iterator it = colors.constBegin(); it != colors.constEnd(); ++it) {
    if (it.value().isValid()) {
      palette.setColor(QPalette::Active, it.key(), it.value());
      palette.setColor(QPalette::Inactive, it.key(), it.value());
      if (!IsTextColorRole(it.key())) {
        palette.setColor(QPalette::Disabled, it.key(), it.value());
      }
    }
  }

  // Dim the text roles for the disabled color group by blending them with the corresponding background color.
  for (QMap<QPalette::ColorRole, QColor>::const_iterator it = colors.constBegin(); it != colors.constEnd(); ++it) {
    if (it.value().isValid() && IsTextColorRole(it.key())) {
      const QColor background_color = palette.color(QPalette::Disabled, BackgroundRoleForTextRole(it.key()));
      palette.setColor(QPalette::Disabled, it.key(), DimmedTextColor(it.value(), background_color));
    }
  }

  const QColor accent = Accents().value(accent_index, Accents().first()).color;
  for (const QPalette::ColorGroup group : {QPalette::Active, QPalette::Inactive}) {
    const bool dark = Utilities::IsColorDark(palette.color(group, QPalette::Base));
    const QColor ink = dark ? Qt::white : Qt::black;
    palette.setColor(group, QPalette::Highlight, accent);
    palette.setColor(group, QPalette::HighlightedText, Utilities::ContrastingTextColor(accent));
    palette.setColor(group, QPalette::Link, MixColors(accent, ink, dark ? 0.55F : 0.48F));
    palette.setColor(group, QPalette::LinkVisited, MixColors(accent, ink, dark ? 0.45F : 0.58F));
    palette.setColor(group, QPalette::Button, MixColors(palette.color(group, QPalette::Button), accent, dark ? 0.18F : 0.13F));
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
    palette.setColor(group, QPalette::Accent, accent);
#endif
  }

  return palette;

}


void Appearance::LoadCustomPaletteColors() {

  using namespace AppearanceSettings;
  Settings s;
  s.beginGroup(kSettingsGroup);
  const auto mode = static_cast<ThemeMode>(s.value(kThemeMode).toInt());
  const int accent = s.value(kThemeAccent).toInt();

  QMap<QPalette::ColorRole, QColor> colors;
  if (s.value(kUseCustomColorSet, kDefaultUseCustomColorSet).toBool()) {
    for (const ColorRole &color_role : ColorRoles()) {
      const QColor color = s.value(color_role.settings_key).value<QColor>();
      if (color.isValid()) colors.insert(color_role.role, color);
    }
  }

  QApplication::setPalette(ThemePalette(system_palette_, mode, accent, colors));

}

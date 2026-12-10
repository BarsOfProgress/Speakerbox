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

#include <memory>

#include "gtest_include.h"

#include <QApplication>
#include <QComboBox>
#include <QImage>
#include <QPixmap>
#include <QSet>
#include <QString>
#include <QColor>
#include <QPalette>
#include <QStyle>
#include <QPushButton>
#include <QRadioButton>

#include "includes/shared_ptr.h"
#include "core/settings.h"
#include "core/appearance.h"
#include "core/iconloader.h"
#include "settings/appearancesettingspage.h"
#include "constants/appearancesettings.h"

using namespace Qt::Literals::StringLiterals;
using std::make_shared;

namespace {

class AppearanceSettingsPageTest : public ::testing::Test {
 protected:
  void SetUp() override {
    Settings().remove(QLatin1String(AppearanceSettings::kSettingsGroup));
    // Native styles on Windows and macOS, and Breeze, don't support custom palette colors, then the custom colors are not saved, so the tests use Fusion with its own palette, which doesn't depend on the platform.
    original_style_ = QApplication::style()->name();
    ASSERT_NE(nullptr, QApplication::setStyle(u"Fusion"_s));
    QApplication::setPalette(QApplication::style()->standardPalette());
    appearance_ = make_shared<Appearance>();
    // The page uses the default style for the "default" entry in the style list.
    appearance_->set_default_style(QApplication::style()->objectName());
    system_window_color_ = QApplication::palette().color(QPalette::Window);
    dark_window_color_ = Appearance::DarkColors().value(QPalette::Window);
  }

  void TearDown() override {
    Settings().remove(QLatin1String(AppearanceSettings::kSettingsGroup));
    if (!original_style_.isEmpty()) {
      QApplication::setStyle(original_style_);
    }
    QApplication::setPalette(QPalette());
  }

  // Switches to the custom color set with the dark colors, like clicking the button for dark colors.
  static void SelectDarkColors(AppearanceSettingsPage *page) {
    QPushButton *button_dark_colors = page->findChild<QPushButton*>(u"button_dark_colors"_s);
    ASSERT_NE(nullptr, button_dark_colors);
    Q_EMIT button_dark_colors->pressed();
  }

  static bool UseCustomColorSetChecked(AppearanceSettingsPage *page) {
    QRadioButton *radiobutton_use_custom_color_set = page->findChild<QRadioButton*>(u"use_custom_color_set"_s);
    return radiobutton_use_custom_color_set && radiobutton_use_custom_color_set->isChecked();
  }

  QString original_style_;
  SharedPtr<Appearance> appearance_;
  QColor system_window_color_;
  QColor dark_window_color_;
};

// Cancel without Apply restores the look from when the dialog was opened.
TEST_F(AppearanceSettingsPageTest, CancelRestoresColors) {

  ASSERT_NE(system_window_color_, dark_window_color_);

  AppearanceSettingsPage page(nullptr, appearance_);
  ASSERT_FALSE(UseCustomColorSetChecked(&page));

  SelectDarkColors(&page);
  if (HasFatalFailure()) return;
  ASSERT_EQ(dark_window_color_, QApplication::palette().color(QPalette::Window));

  page.Reject();
  EXPECT_EQ(system_window_color_, QApplication::palette().color(QPalette::Window));

  Settings s;
  s.beginGroup(QLatin1String(AppearanceSettings::kSettingsGroup));
  EXPECT_FALSE(s.value(QLatin1String(AppearanceSettings::kUseCustomColorSet), false).toBool());
  s.endGroup();

}

// Regression test: Cancel after Apply restored the look from when the dialog was opened, while the applied settings were kept, so the look didn't match the settings until the next restart.
TEST_F(AppearanceSettingsPageTest, CancelAfterApplyKeepsAppliedColors) {

  ASSERT_NE(system_window_color_, dark_window_color_);

  AppearanceSettingsPage page(nullptr, appearance_);
  ASSERT_FALSE(UseCustomColorSetChecked(&page));

  SelectDarkColors(&page);
  if (HasFatalFailure()) return;
  page.Apply();

  Settings s;
  s.beginGroup(QLatin1String(AppearanceSettings::kSettingsGroup));
  ASSERT_TRUE(s.value(QLatin1String(AppearanceSettings::kUseCustomColorSet), false).toBool());
  s.endGroup();

  page.Reject();
  EXPECT_EQ(dark_window_color_, QApplication::palette().color(QPalette::Window));

}

TEST_F(AppearanceSettingsPageTest, AllAccentsWorkWithEveryTheme) {

  using AppearanceSettings::ThemeMode;
  AppearanceSettingsPage page(nullptr, appearance_);
  auto *mode = page.findChild<QComboBox*>(u"combobox_theme_mode"_s);
  auto *accent = page.findChild<QComboBox*>(u"combobox_theme_accent"_s);
  ASSERT_NE(nullptr, mode);
  ASSERT_NE(nullptr, accent);
  ASSERT_EQ(30, accent->count());

  for (const auto preset : {ThemeMode::Light, ThemeMode::Dark, ThemeMode::Oled}) {
    const int index = mode->findData(static_cast<int>(preset));
    ASSERT_GE(index, 0);
    mode->setCurrentIndex(index);
    const QColor base = QApplication::palette().color(QPalette::Base);
    if (preset == ThemeMode::Light) EXPECT_EQ(QColor(Qt::white), base);
    else if (preset == ThemeMode::Oled) EXPECT_EQ(QColor(Qt::black), base);
    else EXPECT_EQ(Appearance::DarkColors().value(QPalette::Base), base);

    QSet<QRgb> highlights;
    for (int i = 0; i < accent->count(); ++i) {
      accent->setCurrentIndex(i);
      const QPalette palette = QApplication::palette();
      EXPECT_EQ(base, palette.color(QPalette::Base));
      highlights.insert(palette.color(QPalette::Highlight).rgb());
    }
    EXPECT_EQ(30, highlights.size());
  }

  page.Reject();
  EXPECT_EQ(system_window_color_, QApplication::palette().color(QPalette::Window));

}

TEST_F(AppearanceSettingsPageTest, AppliedThemeSurvivesCancelAndReload) {

  using AppearanceSettings::ThemeMode;
  AppearanceSettingsPage page(nullptr, appearance_);
  auto *mode = page.findChild<QComboBox*>(u"combobox_theme_mode"_s);
  auto *accent = page.findChild<QComboBox*>(u"combobox_theme_accent"_s);
  ASSERT_NE(nullptr, mode);
  ASSERT_NE(nullptr, accent);

  // A preset supersedes existing custom colors until System is selected again.
  SelectDarkColors(&page);
  mode->setCurrentIndex(mode->findData(static_cast<int>(ThemeMode::Light)));
  accent->setCurrentIndex(5);
  page.Apply();
  const QPalette saved = QApplication::palette();
  EXPECT_EQ(QColor(Qt::white), saved.color(QPalette::Base));

  mode->setCurrentIndex(mode->findData(static_cast<int>(ThemeMode::Oled)));
  accent->setCurrentIndex(8);
  page.Reject();
  EXPECT_EQ(saved.color(QPalette::Base), QApplication::palette().color(QPalette::Base));
  EXPECT_EQ(saved.color(QPalette::Highlight), QApplication::palette().color(QPalette::Highlight));

  QApplication::setPalette(QPalette());
  appearance_->LoadCustomPaletteColors();
  EXPECT_EQ(saved.color(QPalette::Base), QApplication::palette().color(QPalette::Base));
  EXPECT_EQ(saved.color(QPalette::Highlight), QApplication::palette().color(QPalette::Highlight));

  AppearanceSettingsPage reopened(nullptr, appearance_);
  mode = reopened.findChild<QComboBox*>(u"combobox_theme_mode"_s);
  accent = reopened.findChild<QComboBox*>(u"combobox_theme_accent"_s);
  ASSERT_NE(nullptr, mode);
  ASSERT_NE(nullptr, accent);
  EXPECT_EQ(5, accent->currentIndex());
  mode->setCurrentIndex(mode->findData(static_cast<int>(ThemeMode::System)));
  EXPECT_EQ(dark_window_color_, QApplication::palette().color(QPalette::Window));

}

TEST_F(AppearanceSettingsPageTest, AccentChangesExistingIconsAndButtons) {

  using AppearanceSettings::ThemeMode;
  AppearanceSettingsPage page(nullptr, appearance_);
  auto *mode = page.findChild<QComboBox*>(u"combobox_theme_mode"_s);
  auto *accent = page.findChild<QComboBox*>(u"combobox_theme_accent"_s);
  ASSERT_NE(nullptr, mode);
  ASSERT_NE(nullptr, accent);
  mode->setCurrentIndex(mode->findData(static_cast<int>(ThemeMode::Dark)));

  const QIcon sidebar_icon = IconLoader::AccentIcon(u":/icons/navigation/files.png"_s);
  const QIcon button_icon = IconLoader::AccentIcon(u":/icons/menu/play.png"_s);
  const QIcon toggle_icon = IconLoader::AccentIcon(u":/icons/menu/shuffle.png"_s, true);
  ASSERT_FALSE(sidebar_icon.isNull());
  ASSERT_FALSE(button_icon.isNull());
  ASSERT_FALSE(toggle_icon.isNull());

  const QSize size(24, 24);
  const QImage initial_sidebar = sidebar_icon.pixmap(size).toImage();
  const QImage initial_button = button_icon.pixmap(size).toImage();
  const QColor initial_button_color = QApplication::palette().color(QPalette::Button);

  accent->setCurrentIndex(19);  // Mint
  EXPECT_NE(initial_sidebar, sidebar_icon.pixmap(size).toImage());
  EXPECT_NE(initial_button, button_icon.pixmap(size).toImage());
  EXPECT_NE(initial_button_color, QApplication::palette().color(QPalette::Button));
  EXPECT_EQ(QColor(Qt::black), QApplication::palette().color(QPalette::HighlightedText));
  EXPECT_EQ(QSize(48, 48), button_icon.pixmap(size, 2).size());
  EXPECT_EQ(2, button_icon.pixmap(size, 2).devicePixelRatio());
  EXPECT_NE(toggle_icon.pixmap(size, QIcon::Normal, QIcon::On).toImage(),
            toggle_icon.pixmap(size, QIcon::Normal, QIcon::Off).toImage());

  accent->setCurrentIndex(0);
  EXPECT_EQ(initial_sidebar, sidebar_icon.pixmap(size).toImage());
  EXPECT_EQ(initial_button, button_icon.pixmap(size).toImage());
  EXPECT_EQ(initial_button_color, QApplication::palette().color(QPalette::Button));
  EXPECT_EQ(QColor(Qt::white), QApplication::palette().color(QPalette::HighlightedText));

}
}  // namespace

/*
 * Speakerbox Music Player
 * Copyright 2013, 2017-2021, Jonas Kvinge <jonas@jkvinge.net>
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

#include <algorithm>
#include <cmath>
#include <utility>

#include <QDir>
#include <QFile>
#include <QList>
#include <QByteArray>
#include <QString>
#include <QIcon>
#include <QIconEngine>
#include <QApplication>
#include <QColor>
#include <QImage>
#include <QPainter>
#include <QPalette>
#include <QPixmapCache>
#include <QImageReader>
#include <QSize>
#include <QSettings>

#include "appearance.h"
#include "logging.h"
#include "standardpaths.h"
#include "settings.h"
#include "iconmapper.h"
#include "iconloader.h"
#include "constants/appearancesettings.h"

using namespace Qt::Literals::StringLiterals;

namespace {

// The same icon instance can be shared by a menu action and a button. Resolve
// its color at paint time so both update when the Appearance preview changes.
class AccentIconEngine : public QIconEngine {
 public:
  AccentIconEngine(const QString &resource, QImage image, const bool dim_when_off)
      : resource_(resource), image_(std::move(image)), dim_when_off_(dim_when_off) {}

  QIconEngine *clone() const override {
    return new AccentIconEngine(resource_, image_, dim_when_off_);
  }

  void paint(QPainter *painter, const QRect &rect, const QIcon::Mode mode, const QIcon::State state) override {
    const qreal scale = painter->device()->devicePixelRatioF();
    const QPixmap pixmap = Render(rect.size() * scale, scale, mode, state);
    const QPointF offset((rect.width() - pixmap.deviceIndependentSize().width()) / 2,
                         (rect.height() - pixmap.deviceIndependentSize().height()) / 2);
    painter->drawPixmap(QPointF(rect.topLeft()) + offset, pixmap);
  }

  QPixmap pixmap(const QSize &size, const QIcon::Mode mode, const QIcon::State state) override {
    return Render(size, 1, mode, state);
  }

  QPixmap scaledPixmap(const QSize &size, const QIcon::Mode mode, const QIcon::State state, const qreal scale) override {
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    return Render(size * scale, scale, mode, state);
#else
    return Render(size, scale, mode, state);
#endif
  }

 private:
  QPixmap Render(const QSize &pixel_size, const qreal scale, const QIcon::Mode mode, const QIcon::State state) const {

    if (pixel_size.isEmpty()) return {};

    const QColor accent = QApplication::palette().color(QPalette::Active, QPalette::Highlight);
    const bool dimmed = mode == QIcon::Disabled || (dim_when_off_ && state == QIcon::Off);
    const QString cache_key = QStringLiteral("accent-icon:%1:%2:%3x%4:%5:%6")
        .arg(resource_, accent.name()).arg(pixel_size.width()).arg(pixel_size.height()).arg(scale).arg(dimmed);
    QPixmap pixmap;
    if (QPixmapCache::find(cache_key, &pixmap)) return pixmap;

    const QColor original = Appearance::Accents().first().color;
    const float hue_shift = accent.hsvHueF() - original.hsvHueF();
    const float saturation_scale = accent.hsvSaturationF() / original.hsvSaturationF();
    QImage image = image_.scaled(pixel_size, Qt::KeepAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < image.height(); ++y) {
      auto *pixels = reinterpret_cast<QRgb*>(image.scanLine(y));
      for (int x = 0; x < image.width(); ++x) {
        const QColor color = QColor::fromRgba(pixels[x]);
        if (color.alpha() == 0) continue;
        const float hue = std::fmod(color.hsvHueF() + hue_shift + 2.0F, 1.0F);
        const float saturation = std::min(1.0F, color.hsvSaturationF() * saturation_scale);
        pixels[x] = QColor::fromHsvF(hue, saturation, color.valueF(), color.alphaF() * (dimmed ? 0.5F : 1.0F)).rgba();
      }
    }

    pixmap = QPixmap::fromImage(std::move(image));
    pixmap.setDevicePixelRatio(scale);
    QPixmapCache::insert(cache_key, pixmap);
    return pixmap;

  }

  const QString resource_;
  const QImage image_;
  const bool dim_when_off_;
};

}  // namespace

QIcon IconLoader::AccentIcon(const QString &resource, const bool dim_when_off) {

  QImage image(resource);
  if (image.isNull()) return {};
  return QIcon(new AccentIconEngine(resource, std::move(image), dim_when_off));

}

bool IconLoader::system_icons_ = false;
bool IconLoader::custom_icons_ = false;
bool IconLoader::svg_supported_ = false;

void IconLoader::Init() {

#if !defined(Q_OS_MACOS) && !defined(Q_OS_WIN32)
  Settings s;
  s.beginGroup(AppearanceSettings::kSettingsGroup);
  system_icons_ = s.value(AppearanceSettings::kSystemThemeIcons, AppearanceSettings::kDefaultSystemIcons).toBool();
  s.endGroup();
#endif

  QDir dir;
  if (dir.exists(StandardPaths::WritableLocation(StandardPaths::StandardLocation::AppLocalDataLocation) + u"/icons"_s)) {
    custom_icons_ = true;
  }

  svg_supported_ = QImageReader::supportedImageFormats().contains("svg");

}

QIcon IconLoader::Load(const QString &name, const bool system_icon, const int fixed_size, const int min_size, const int max_size) {

  QIcon ret;

  if (name.isEmpty()) {
    qLog(Error) << "Icon name is empty!";
    return ret;
  }

  QList<int> sizes;
  if (fixed_size == 0) {
    sizes << 22 << 32 << 48 << 64 << 128;
  }
  else {
    sizes << fixed_size;
  }

  // Custom icons take precedence over system theme icons: a user-provided icon set is an explicit choice and should be honored everywhere, with the system theme only used as a fallback for icons the user did not provide.
  if (custom_icons_) {
    const QString custom_icons_path = StandardPaths::WritableLocation(StandardPaths::StandardLocation::AppLocalDataLocation) + u"/icons"_s;

    // A single scalable SVG in icons/scalable is preferred when SVG is supported, since QIcon can render it at any requested size.
    if (svg_supported_) {
      const QString scalable_svg_filename = custom_icons_path + u"/scalable/"_s + name + u".svg"_s;
      if (QFile::exists(scalable_svg_filename)) {
        ret.addFile(scalable_svg_filename);
        if (!ret.isNull()) return ret;
      }
    }

    const QString custom_icon_path = custom_icons_path + u"/%1x%1/%2.%3"_s;
    for (int s : std::as_const(sizes)) {
      const QString png_filename = custom_icon_path.arg(s).arg(name, u"png"_s);
      if (QFile::exists(png_filename)) {
        ret.addFile(png_filename, QSize(s, s));
        continue;
      }
      if (svg_supported_) {
        const QString svg_filename = custom_icon_path.arg(s).arg(name, u"svg"_s);
        if (QFile::exists(svg_filename)) {
          ret.addFile(svg_filename, QSize(s, s));
        }
      }
    }
    if (!ret.isNull()) return ret;
    qLog(Warning) << "Couldn't load icon" << name << "from custom icons.";
  }

  if (system_icon && system_icons_) {
    IconMapper::IconProperties icon_prop = IconMapper::GetIconProperties(name);
    if (min_size != 0) icon_prop.min_size = min_size;
    if (max_size != 0) icon_prop.max_size = max_size;
    if (icon_prop.allow_system_icon) {
      ret = QIcon::fromTheme(name);
      if (ret.isNull()) {
        const QStringList alt_names = icon_prop.names;
        for (const QString &alt_name : alt_names) {
          ret = QIcon::fromTheme(alt_name);
          if (!ret.isNull()) break;
        }
        if (ret.isNull()) {
          qLog(Warning) << "Couldn't load icon" << name << "from system theme icons.";
        }
      }
      if (!ret.isNull()) {
        if (fixed_size != 0 && !ret.availableSizes().contains(QSize(fixed_size, fixed_size))) {
          qLog(Warning) << "Can't use system icon for" << name << "icon does not have fixed size." << fixed_size;
          ret = QIcon();
        }
        else {
          int size_smallest = 0;
          int size_largest = 0;
          const QList<QSize> available_sizes = ret.availableSizes();
          for (const QSize &s : available_sizes) {
            if (s.width() != s.height()) {
              qLog(Warning) << "Can't use system icon for" << name << "icon is not proportional.";
              ret = QIcon();
            }
            if (size_smallest == 0 || s.width() < size_smallest) size_smallest = s.width();
            if (s.width() > size_largest) size_largest = s.width();
          }
          if (size_smallest != 0 && icon_prop.min_size != 0 && size_smallest < icon_prop.min_size) {
            qLog(Warning) << "Can't use system icon for" << name << "icon too small." << size_smallest;
            ret = QIcon();
          }
          else if (size_largest != 0 && icon_prop.max_size != 0 && size_largest > icon_prop.max_size) {
            qLog(Warning) << "Can't use system icon for" << name << "icon too large." << size_largest;
            ret = QIcon();
          }
        }
      }
    }
    if (!ret.isNull()) return ret;
  }

  const QString path(u":/icons/%1x%2/%3.png"_s);
  for (int s : std::as_const(sizes)) {
    QString filename(path.arg(s).arg(s).arg(name));
    if (QFile::exists(filename)) ret.addFile(filename, QSize(s, s));
  }

  if (ret.isNull() && !system_icons_ && !custom_icons_) {
    qLog(Error) << "Couldn't load icon" << name;
  }

  return ret;

}

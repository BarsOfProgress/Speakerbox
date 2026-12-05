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

#include "gtest_include.h"

#include <QCoreApplication>
#include <QWidget>
#include <QString>
#include <QIcon>
#include <QImage>
#include <QColor>
#include <QPalette>
#include <QMenu>
#include <QContextMenuEvent>
#include <QTest>

#include "widgets/fancytabwidget.h"
#include "widgets/fancytabbar.h"

using namespace Qt::Literals::StringLiterals;

namespace {

// Returns true when the menu of the tab widget is shown after the context menu event at the position, and closes the menu.
bool ContextMenuShown(FancyTabWidget *tabs, const QPoint &pos) {

  QContextMenuEvent e(QContextMenuEvent::Mouse, pos, tabs->mapToGlobal(pos));
  QCoreApplication::sendEvent(tabs, &e);

  QMenu *menu = tabs->findChild<QMenu*>();
  const bool shown = menu && menu->isVisible();
  if (menu) menu->hide();

  return shown;

}

}  // namespace

// Regression test: the area of the tab bar for the context menu was moved by the position of the tab widget in its parent, so the menu was not shown for the tab bar, and shown next to it.
TEST(FancyTabWidgetTest, ContextMenuShownForTabBar) {

  QWidget window;
  window.resize(700, 600);
  FancyTabWidget *tabs = new FancyTabWidget(&window);
  QWidget *view = new QWidget;
  tabs->AddTab(view, u"collection"_s, QIcon(), u"Collection"_s);
  ASSERT_TRUE(tabs->EnableTab(view));
  tabs->SetMode(FancyTabWidget::Mode::LargeSidebar);
  tabs->setGeometry(10, 10, 600, 500);
  window.show();
  ASSERT_TRUE(QTest::qWaitForWindowExposed(&window));

  const QRect tab_bar_geometry = tabs->tabBar()->geometry();
  ASSERT_GT(tab_bar_geometry.width(), 10);
  ASSERT_GT(tab_bar_geometry.height(), 10);

  // On the tab bar.
  EXPECT_TRUE(ContextMenuShown(tabs, tab_bar_geometry.topLeft() + QPoint(5, 5)));
  EXPECT_TRUE(ContextMenuShown(tabs, tab_bar_geometry.bottomRight() - QPoint(5, 5)));
  // Next to the tab bar, on the view.
  EXPECT_FALSE(ContextMenuShown(tabs, QPoint(tab_bar_geometry.right() + 10, tab_bar_geometry.top() + 10)));

}

TEST(FancyTabWidgetTest, SidebarMatchesPaneBackgroundAfterPaletteChange) {

  FancyTabWidget tabs;
  QWidget *view = new QWidget;
  tabs.AddTab(view, u"collection"_s, QIcon(), u"Collection"_s);
  ASSERT_TRUE(tabs.EnableTab(view));
  tabs.SetMode(FancyTabWidget::Mode::LargeSidebar);
  tabs.resize(600, 600);
  tabs.show();
  QCoreApplication::processEvents();

  for (const QColor &color : {QColor(245, 245, 245), QColor(30, 32, 37)}) {
    QPalette palette = tabs.palette();
    palette.setColor(QPalette::Base, color);
    tabs.setPalette(palette);

    const QImage image = tabs.grab().toImage();
    const qreal scale = image.devicePixelRatio();
    const int width = tabs.tabBar()->width();
    ASSERT_GT(width, 10);
    const int row = image.height() - 5;
    EXPECT_EQ(color, image.pixelColor(static_cast<int>(5 * scale), row));
    EXPECT_EQ(color, image.pixelColor(static_cast<int>((width - 5) * scale), row));
  }

}
TEST(FancyTabWidgetTest, RemoveTabRemovesShownTab) {

  FancyTabWidget tabs;
  QWidget *view1 = new QWidget;
  QWidget *view2 = new QWidget;
  tabs.AddTab(view1, u"view1"_s, QIcon(), u"View 1"_s);
  tabs.AddTab(view2, u"view2"_s, QIcon(), u"View 2"_s);
  ASSERT_TRUE(tabs.EnableTab(view1));
  ASSERT_TRUE(tabs.EnableTab(view2));
  ASSERT_EQ(tabs.count(), 2);

  EXPECT_TRUE(tabs.RemoveTab(view1));
  EXPECT_EQ(tabs.count(), 1);
  EXPECT_EQ(tabs.IndexOfTab(view1), -1);
  EXPECT_EQ(tabs.IndexOfTab(view2), 0);

  // The widget is not deleted, it's taken out of the tab widget.
  EXPECT_EQ(view1->parent(), nullptr);
  delete view1;

  // The tab is removed, so it can't be enabled or removed again.
  QWidget *view3 = new QWidget;
  EXPECT_FALSE(tabs.EnableTab(view3));
  EXPECT_FALSE(tabs.RemoveTab(view3));
  delete view3;

}

TEST(FancyTabWidgetTest, RemoveTabRemovesHiddenTab) {

  FancyTabWidget tabs;
  QWidget *view = new QWidget;
  tabs.AddTab(view, u"view"_s, QIcon(), u"View"_s);
  ASSERT_TRUE(tabs.EnableTab(view));
  ASSERT_TRUE(tabs.DisableTab(view));
  ASSERT_EQ(tabs.count(), 0);

  EXPECT_TRUE(tabs.RemoveTab(view));
  EXPECT_EQ(view->parent(), nullptr);
  EXPECT_FALSE(tabs.EnableTab(view));
  EXPECT_EQ(tabs.count(), 0);
  delete view;

}

TEST(FancyTabWidgetTest, AddTabAfterRemoveTabAddsTabAgain) {

  FancyTabWidget tabs;
  QWidget *view = new QWidget;
  tabs.AddTab(view, u"view"_s, QIcon(), u"View"_s);
  ASSERT_TRUE(tabs.EnableTab(view));
  ASSERT_TRUE(tabs.RemoveTab(view));
  delete view;

  // A new view for the same tab, like when a streaming service is enabled again.
  QWidget *new_view = new QWidget;
  tabs.AddTab(new_view, u"view"_s, QIcon(), u"View"_s);
  EXPECT_TRUE(tabs.EnableTab(new_view));
  EXPECT_EQ(tabs.count(), 1);
  EXPECT_EQ(tabs.IndexOfTab(new_view), 0);

}

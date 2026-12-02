#include <gtest/gtest.h>

#include "lib/Epub/Epub/BookPagePosition.h"

// Totals are for the spine items other than the current one.

TEST(BookPagePositionTest, AllCountsKnownIsExact) {
  // Chapters of 10, 20 (current) and 30 pages.
  BookPageTotals others;
  others.knownPages = 40;
  others.knownBytes = 4000;
  others.knownPagesBefore = 10;
  others.othersKnown = true;
  const auto position = estimateBookPage(others, 2000, 4, 20, true);
  EXPECT_EQ(position.page, 10 + 4 + 1);
  EXPECT_EQ(position.total, 60);
  EXPECT_TRUE(position.exact);
}

TEST(BookPagePositionTest, CurrentChapterStillBuildingIsEstimated) {
  BookPageTotals others;
  others.knownPages = 10;
  others.knownBytes = 1000;
  others.knownPagesBefore = 10;
  others.othersKnown = true;
  const auto position = estimateBookPage(others, 1000, 0, 12, false);
  EXPECT_EQ(position.page, 11);
  EXPECT_EQ(position.total, 22);
  EXPECT_FALSE(position.exact);
}

TEST(BookPagePositionTest, UnknownChaptersScaleByHtmlSize) {
  // Current chapter: 10 pages in 1000 bytes. Unknown: 2000 bytes before it, 500 after.
  BookPageTotals others;
  others.unknownBytes = 2500;
  others.unknownBytesBefore = 2000;
  const auto position = estimateBookPage(others, 1000, 2, 10, true);
  EXPECT_EQ(position.page, 20 + 2 + 1);
  EXPECT_EQ(position.total, 20 + 10 + 5);
  EXPECT_FALSE(position.exact);
}

TEST(BookPagePositionTest, TotalNeverBelowPage) {
  // The page index can run past the estimated chapter total while it builds.
  const auto position = estimateBookPage(BookPageTotals{}, 1000, 15, 10, false);
  EXPECT_EQ(position.page, 16);
  EXPECT_EQ(position.total, 16);
}

TEST(BookPagePositionTest, EmptyBookStartsAtPageOne) {
  BookPageTotals others;
  others.othersKnown = true;
  const auto position = estimateBookPage(others, 0, 0, 0, true);
  EXPECT_EQ(position.page, 1);
  EXPECT_EQ(position.total, 1);
}

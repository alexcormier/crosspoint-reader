#pragma once
#include <algorithm>
#include <cstdint>

// A spine item whose page count is not known yet for the current layout.
constexpr uint16_t BOOK_PAGES_UNKNOWN = 0xFFFF;

// Page number within the whole book, as shown in the status bar.
struct BookPagePosition {
  int page = 0;  // 1-based
  int total = 0;
  bool exact = false;  // false while a page count is still estimated
};

// Page counts and HTML sizes of the spine items other than the current one.
struct BookPageTotals {
  uint64_t knownPages = 0;  // items with a count
  uint64_t knownBytes = 0;
  uint64_t unknownBytes = 0;      // items without a count
  uint64_t knownPagesBefore = 0;  // the same, for items before the current one
  uint64_t unknownBytesBefore = 0;
  bool othersKnown = false;  // no other item is missing a count
};

// Locate a page in the whole book. The current spine item has spineBytes of HTML and
// spinePages pages, which may be an estimate while it is still building. Items without
// a count are estimated from their HTML size and the pages per byte of the items with one.
inline BookPagePosition estimateBookPage(const BookPageTotals& others, const uint64_t spineBytes, const int pageInSpine,
                                         const int spinePages, const bool spineExact) {
  const double currentPages = std::max(0, spinePages);
  const double sampleBytes = static_cast<double>(others.knownBytes + spineBytes);
  const double pagesPerByte =
      sampleBytes > 0 ? (static_cast<double>(others.knownPages) + currentPages) / sampleBytes : 0;
  const double pagesBefore =
      static_cast<double>(others.knownPagesBefore) + pagesPerByte * static_cast<double>(others.unknownBytesBefore);
  const double total =
      static_cast<double>(others.knownPages) + currentPages + pagesPerByte * static_cast<double>(others.unknownBytes);

  BookPagePosition position;
  position.page = static_cast<int>(pagesBefore + 0.5) + std::max(0, pageInSpine) + 1;
  position.total = std::max(static_cast<int>(total + 0.5), position.page);
  position.exact = others.othersKnown && spineExact;
  return position;
}

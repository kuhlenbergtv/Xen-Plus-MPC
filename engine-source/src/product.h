#pragma once
// ---------------------------------------------------------------------------
// The ONLY C++ source of the product name, manufacturer, engine name and UID.
// To rename the instrument (for example if Wally prefers a backup name),
// change the strings here, the matching fields in plugin.json, and the
// project / install folder name. Nothing else should hard-code the name.
// ---------------------------------------------------------------------------

namespace product {

inline constexpr const char* kName         = "Pure Zen";
inline constexpr const char* kManufacturer = "AC3 Technologies";
inline constexpr const char* kFullName     = "Pure Zen by AC3 Technologies";
inline constexpr const char* kEngine       = "Fourfold";
inline constexpr const char* kSlug         = "pure-zen";
inline constexpr const char* kFolder       = "AC3 Technologies - VST - Pure Zen";
inline constexpr const char* kUid          = "PuZn";
inline constexpr char        kUid0         = 'P';
inline constexpr char        kUid1         = 'u';
inline constexpr char        kUid2         = 'Z';
inline constexpr char        kUid3         = 'n';
inline constexpr int         kVersion      = 1206;      // 1.2.6
inline constexpr const char* kVersionString = "1.2.6";

} // namespace product

#pragma once
// ---------------------------------------------------------------------------
// The ONLY C++ source of the product name, manufacturer, engine name and UID.
// To rename the instrument (for example if Wally prefers a backup name),
// change the strings here, the matching fields in plugin.json, and the
// project / install folder name. Nothing else should hard-code the name.
// kSlug names the .so files and must stay free of spaces and other punctuation.
// ---------------------------------------------------------------------------

namespace product {

inline constexpr const char* kName         = "Xen Plus";
inline constexpr const char* kManufacturer = "AC3 Technologies";
inline constexpr const char* kFullName     = "Xen Plus by AC3 Technologies";
inline constexpr const char* kEngine       = "Fourfold";
inline constexpr const char* kSlug         = "xen-plus";
inline constexpr const char* kFolder       = "AC3 Technologies - VST - Xen Plus";
inline constexpr const char* kUid          = "PuZn";
inline constexpr char        kUid0         = 'P';
inline constexpr char        kUid1         = 'u';
inline constexpr char        kUid2         = 'Z';
inline constexpr char        kUid3         = 'n';
inline constexpr int         kVersion      = 1212;      // 1.2.12
inline constexpr const char* kVersionString = "1.2.12";

} // namespace product

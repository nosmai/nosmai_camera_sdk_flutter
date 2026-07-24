# Local Filters - Issues & Improvement Suggestions

This document outlines the current issues and suggested improvements for the local filters implementation in the Nosmai Camera SDK Flutter plugin.

---

## Table of Contents

1. [Current Implementation Overview](#current-implementation-overview)
2. [Issues & Suggestions](#issues--suggestions)
3. [Priority Matrix](#priority-matrix)
4. [Proposed API Changes](#proposed-api-changes)

---

## Current Implementation Overview

### Required Folder Structure

Currently, local filters must follow a strict folder structure in `assets/nosmai_filters/`:

```
assets/
└── nosmai_filters/
    └── {filter_name}/
        ├── {filter_name}.nosmai           (Required - actual filter file)
        ├── {filter_name}_manifest.json    (Required - metadata file)
        └── {filter_name}_preview.png      (Optional - preview image)
```

### Discovery Paths

The plugin searches for filters in these locations:
- `flutter_assets/assets/nosmai_filters`
- `Frameworks/App.framework/flutter_assets/assets/nosmai_filters`
- `assets/nosmai_filters`

### Current Flow

1. `getLocalFilters()` is called from Flutter
2. Plugin checks cache (5-minute validity)
3. `discoverNosmaiFiltersInAssets` scans directories
4. For each folder, checks if both `.nosmai` and `_manifest.json` exist
5. Loads metadata from manifest
6. Loads preview image (if available)
7. Returns array of filter dictionaries with Base64 encoded previews

---

## Issues & Suggestions

### 1. Strict Naming Convention

**Issue:**
Filter folder name, `.nosmai` file, manifest, and preview must ALL have exactly matching names. This is confusing and error-prone for users.

```
electric_eyes/
├── electric_eyes.nosmai         ✅ Must match folder name exactly
├── electric_eyes_manifest.json  ✅ Must match folder name exactly
└── electric_eyes_preview.png    ✅ Must match folder name exactly
```

If any file is named differently (e.g., `ElectricEyes.nosmai`), the filter won't be discovered.

**Suggestion:**
- Search for ANY `.nosmai` file within the folder instead of requiring exact name match
- Accept `manifest.json` as an alternative to `{name}_manifest.json`
- Search for common preview image names: `preview.png`, `thumbnail.png`, `icon.png`

**Proposed Structure (More Flexible):**
```
electric_eyes/
├── *.nosmai              (Any .nosmai file in folder)
├── manifest.json         (Simple name)
└── preview.png           (Simple name)
```

---

### 2. Manifest File is Required for Discovery

**Issue:**
The current code requires BOTH `.nosmai` and `_manifest.json` files to exist:

```objc
if ([fileManager fileExistsAtPath:nosmaiFile] && [fileManager fileExistsAtPath:manifestFile]) {
    // Only then filter is discovered
}
```

If manifest is missing, the filter is silently skipped with no warning to the user.

**Suggestion:**
- Make manifest file OPTIONAL
- Auto-generate metadata from folder name if manifest is missing
- Use folder name as display name (convert `electric_eyes` → `Electric Eyes`)

---

### 3. No Error Feedback to User

**Issue:**
When filters fail to load or have incorrect structure, there's no way for users to know what went wrong. Filters simply don't appear in the list.

**Suggestion:**
Add a validation/debug method that returns detailed information:

```dart
/// Returns validation results for local filters
Future<List<FilterValidationResult>> validateLocalFilters();

class FilterValidationResult {
  final String folderName;
  final bool isValid;
  final List<String> errors;
  final List<String> warnings;
}
```

Example output:
```dart
[
  FilterValidationResult(
    folderName: "electric_eyes",
    isValid: false,
    errors: ["Missing manifest file: electric_eyes_manifest.json"],
    warnings: ["Preview image not found, will use default"],
  ),
]
```

---

### 4. Preview Image Loading is Slow

**Issue:**
Preview images are loaded synchronously for ALL filters before returning results. This can:
- Block the UI thread
- Cause delays when many filters exist
- Use excessive memory with large images

**Current Code:**
```objc
UIImage *previewImage = [UIImage imageWithContentsOfFile:previewPath];
NSData *imageData = UIImageJPEGRepresentation(previewImage, 0.7);
NSString *base64String = [imageData base64EncodedStringWithOptions:0];
```

**Suggestion:**
Option A - Lazy Loading:
```dart
// Return filters immediately without previews
List<FilterInfo> filters = await getLocalFilters(loadPreviews: false);

// Load preview on demand
Uint8List? preview = await getFilterPreview(filterId);
```

Option B - Stream-based Loading:
```dart
Stream<FilterLoadEvent> loadLocalFiltersWithProgress() async* {
  yield FilterLoadEvent.started(totalCount: 5);
  yield FilterLoadEvent.filterLoaded(filter: filter1);
  yield FilterLoadEvent.filterLoaded(filter: filter2);
  yield FilterLoadEvent.completed();
}
```

---

### 5. No Way to Add Filters at Runtime

**Issue:**
Currently, only filters bundled in the app's assets can be used. Users cannot:
- Download filters and add them dynamically
- Load filters from Documents directory
- Register filters from custom paths

**Suggestion:**
Add methods to register filters from arbitrary paths:

```dart
/// Register a filter from a custom path
Future<bool> registerLocalFilter({
  required String filterPath,
  String? displayName,
  String? previewImagePath,
});

/// Register multiple filters from a directory
Future<List<FilterInfo>> registerFiltersFromDirectory(String directoryPath);

/// Unregister a previously registered filter
Future<bool> unregisterLocalFilter(String filterId);
```

---

### 6. Hard-coded Asset Path

**Issue:**
The filter asset path `assets/nosmai_filters/` is hard-coded in the plugin. Users cannot customize this location.

**Suggestion:**
Make the path configurable during SDK initialization:

```dart
await NosmaiSDK.initialize(
  licenseKey: 'xxx',
  config: NosmaiConfig(
    localFiltersPath: 'my_custom_filters/',  // Custom path
    // or multiple paths
    localFiltersPaths: [
      'assets/nosmai_filters/',
      'assets/premium_filters/',
    ],
  ),
);
```

---

### 7. No Filter Categories/Grouping

**Issue:**
All filters are returned in a flat list. There's no built-in way to categorize or group filters (e.g., AR Effects, Beauty, Fun, etc.).

**Current Structure:**
```
assets/nosmai_filters/
├── electric_eyes/
├── laser_eyes/
├── smooth_skin/
└── face_slim/
```

**Suggestion:**
Support nested folder structure for categories:

```
assets/nosmai_filters/
├── ar_effects/
│   ├── electric_eyes/
│   └── laser_eyes/
├── beauty/
│   ├── smooth_skin/
│   └── face_slim/
└── fun/
    ├── dog_face/
    └── cat_ears/
```

And return categorized results:
```dart
Map<String, List<FilterInfo>> getCategorizedLocalFilters();
// Returns: { "ar_effects": [...], "beauty": [...], "fun": [...] }
```

---

### 8. Base64 Preview Images - Memory Heavy

**Issue:**
Preview images are converted to Base64 strings and passed to Flutter. This approach:
- Increases memory usage (Base64 is ~33% larger than binary)
- Creates large JSON payloads
- Can cause memory issues with many high-resolution previews

**Current Implementation:**
```objc
NSData *imageData = UIImageJPEGRepresentation(previewImage, 0.7);
NSString *base64String = [imageData base64EncodedStringWithOptions:0];
filterInfo[@"previewImageBase64"] = base64String;
```

**Suggestion:**
Option A - Return file paths instead:
```dart
class FilterInfo {
  final String previewImagePath;  // Local file path
  // Flutter uses Image.file(File(previewImagePath))
}
```

Option B - Use platform channel for image loading:
```dart
// Returns raw bytes, more efficient than Base64
Future<Uint8List?> getFilterPreviewImage(String filterId);
```

Option C - Use texture-based approach:
```dart
// Returns a texture ID that can be used with Texture widget
Future<int?> getFilterPreviewTexture(String filterId);
```

---

### 9. No Progress/Status During Loading

**Issue:**
`getLocalFilters()` returns all filters at once with no progress indication. For apps with many filters, users see no feedback during loading.

**Suggestion:**
Add progress reporting:

```dart
// Option A: Callback-based
await getLocalFilters(
  onProgress: (loaded, total) {
    print('Loading: $loaded / $total');
  },
);

// Option B: Stream-based
Stream<FilterLoadProgress> loadLocalFiltersStream();

class FilterLoadProgress {
  final int loadedCount;
  final int totalCount;
  final FilterInfo? lastLoadedFilter;
  final bool isComplete;
}
```

---

### 10. Cache Invalidation Not User Controllable

**Issue:**
The plugin has a 5-minute cache for local filters. Users cannot:
- Force refresh the filter list
- Clear the cache manually
- Disable caching entirely

**Current Code:**
```objc
NSTimeInterval cacheValidDuration = 5 * 60;  // Hard-coded 5 minutes
```

**Suggestion:**
Add cache control options:

```dart
// Force refresh, ignore cache
List<FilterInfo> filters = await getLocalFilters(forceRefresh: true);

// Clear filter cache manually
await clearLocalFiltersCache();

// Configure cache duration
NosmaiSDK.configure(
  filterCacheDuration: Duration(minutes: 10),
  // or disable: filterCacheDuration: Duration.zero,
);
```

---

## Priority Matrix

| Priority | Issue | User Impact | Implementation Effort |
|----------|-------|-------------|----------------------|
| 🔴 **High** | Manifest required for discovery | Users confused why filters don't appear | Low |
| 🔴 **High** | No error feedback | Very hard to debug issues | Medium |
| 🔴 **High** | Strict naming convention | User friction, common mistakes | Low |
| 🟡 **Medium** | Base64 memory usage | Performance issues with many filters | Medium |
| 🟡 **Medium** | No runtime filter registration | Limits dynamic use cases | Medium |
| 🟡 **Medium** | Cache not controllable | Can't refresh after adding filters | Low |
| 🟢 **Low** | Hard-coded asset path | Minor flexibility issue | Low |
| 🟢 **Low** | No categories | Nice to have for organization | Medium |
| 🟢 **Low** | No progress indication | UX improvement | Medium |
| 🟢 **Low** | Slow preview loading | Performance optimization | High |

---

## Proposed API Changes

### New Methods to Add

```dart
abstract class NosmaiFlutterPlatform {
  // Existing
  Future<List<dynamic>> getLocalFilters();

  // New - Validation
  Future<List<FilterValidationResult>> validateLocalFilters();

  // New - Cache Control
  Future<List<dynamic>> getLocalFilters({bool forceRefresh = false});
  Future<void> clearLocalFiltersCache();

  // New - Runtime Registration
  Future<bool> registerLocalFilter(String filterPath, {String? displayName});
  Future<bool> unregisterLocalFilter(String filterId);
  Future<List<FilterInfo>> registerFiltersFromDirectory(String path);

  // New - Categorized Filters
  Future<Map<String, List<dynamic>>> getCategorizedLocalFilters();

  // New - Efficient Preview Loading
  Future<String?> getFilterPreviewPath(String filterId);
  Future<Uint8List?> getFilterPreviewBytes(String filterId);

  // New - Progress Reporting
  Stream<FilterLoadProgress> loadLocalFiltersStream();
}
```

### Configuration Options

```dart
class NosmaiConfig {
  /// Custom paths to search for local filters
  final List<String>? localFiltersPaths;

  /// Cache duration for local filters (null = default 5 min, zero = disabled)
  final Duration? filterCacheDuration;

  /// Whether to load preview images with filter list
  final bool loadPreviewsWithFilters;

  /// Whether manifest file is required for filter discovery
  final bool requireManifestFile;
}
```

---

## Summary

The current local filters implementation works but has several areas for improvement:

1. **Discoverability**: Make it easier for filters to be found (flexible naming, optional manifest)
2. **Debugging**: Add validation tools so users can diagnose issues
3. **Performance**: Optimize preview image loading and memory usage
4. **Flexibility**: Allow runtime registration and custom paths
5. **User Experience**: Add progress reporting and cache control

Implementing the **High Priority** items first would significantly improve the developer experience with minimal effort.

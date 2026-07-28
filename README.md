![Nosmai Camera SDK Banner](banner.jpg)

# Nosmai Camera SDK Flutter Plugin

A Flutter plugin for integrating the Nosmai SDK with real-time camera preview,
beauty effects, AR effects, LUT filters, recording, and local/cloud filter
discovery.

## Features

- Real-time camera preview on Android and iOS
- Beauty controls such as smoothing, whitening, face shape, lipstick, blush, and eye makeup
- `.nosmai` AR effects and regular filter/LUT effects
- Local production filter listing with manifest metadata
- Development-only loose `.nosmai` filter discovery
- Cloud filter listing, pagination, download, and removal
- Front/back camera switching, photo capture, video recording, and gallery save

## Platform Support

| Platform | Status |
|----------|--------|
| iOS      | Supported, iOS 15.0+ |
| Android  | Supported, API 21+ |

## Installation

```yaml
dependencies:
  nosmai_camera_sdk: ^3.0.6
```

## Setup

### iOS

Update `ios/Podfile`:

```ruby
platform :ios, '15.0'

target 'Runner' do
  use_frameworks! :linkage => :static
  use_modular_headers!

  flutter_install_all_ios_pods(File.dirname(File.realpath(__FILE__)))
end
```

Add permissions to `ios/Runner/Info.plist`:

```xml
<key>NSCameraUsageDescription</key>
<string>This app uses the camera to apply real-time filters.</string>
<key>NSMicrophoneUsageDescription</key>
<string>This app uses the microphone for video recording.</string>
<key>NSPhotoLibraryUsageDescription</key>
<string>This app saves photos and videos to your gallery.</string>
<key>NSPhotoLibraryAddUsageDescription</key>
<string>This app saves photos and videos to your gallery.</string>
```

### Android

The Android SDK AAR is bundled with the plugin. Consuming apps do not need to
copy or declare the AAR separately. The current native SDK supports ARM64
Android devices (`arm64-v8a`).

Add permissions to `android/app/src/main/AndroidManifest.xml`:

```xml
<uses-permission android:name="android.permission.CAMERA"/>
<uses-permission android:name="android.permission.RECORD_AUDIO"/>
<uses-permission android:name="android.permission.INTERNET"/>
<uses-permission android:name="android.permission.READ_EXTERNAL_STORAGE"/>
```

## Basic Usage

```dart
import 'package:nosmai_camera_sdk/nosmai_camera_sdk.dart';

Future<void> main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await NosmaiFlutter.initialize('YOUR_LICENSE_KEY');
  runApp(const MyApp());
}
```

```dart
class CameraScreen extends StatelessWidget {
  const CameraScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return const Scaffold(
      body: NosmaiCameraPreview(),
    );
  }
}
```

## Applying Filters

Use `applyEffect` for every external `.nosmai` package. The package manifest
routes `filter`, `effect`, `beauty_effect`, and `background` to the correct
native render slot.

```dart
final nosmai = NosmaiFlutter.instance;
await nosmai.applyEffect(filter.path);
```

`applyFilter` remains available only as a legacy compatibility alias.

Clear specific layers when needed:

```dart
await nosmai.clearFilter();    // regular filter only
await nosmai.clearAREffect();  // AR effect only
await nosmai.clearAll();       // AR, filter, beauty, and background
```

## Local Filters

Production local filters should use the manifest-based folder structure:

```text
assets/nosmai_filters/
  glam_lips/
    glam_lips_manifest.json
    glam_lips_preview.png
    glam_lips.nosmai
```

Declare each filter folder in `pubspec.yaml`:

```yaml
flutter:
  assets:
    - assets/nosmai_filters/glam_lips/
    - assets/nosmai_filters/soft_blush/
```

Load production filters:

```dart
final filters = await nosmai.getLocalFilters();
final grouped = await nosmai.getAllLocalFilters();
final effects = await nosmai.getLocalEffects();
final backgrounds = await nosmai.getLocalBackgrounds();
final beauty = await nosmai.getLocalBeautyEffects();
```

## Debug Filters

`getDebugFilters` is intentionally kept for development/testing. Use it when
you want to bundle loose `.nosmai` files directly, usually under
`assets/filters/`, without creating manifest and preview files.

```yaml
flutter:
  assets:
    - assets/filters/
```

```dart
final allDebugFilters = await nosmai.getDebugFilters();

final debugEffects = await nosmai.getDebugFilters(
  type: NosmaiLocalFilterType.effect,
);
```

For production apps, prefer the manifest-based local filter methods above.

## Cloud Filters

```dart
final allFilters = await nosmai.getCloudFilters();

final page = await nosmai.getCloudFilters(
  filterType: NosmaiCloudFilterType.effects,
  version: NosmaiCloudFilterVersion.v2,
  page: 1,
  limit: 20,
);

final beautyEffects = await nosmai.getCloudFilters(
  filterType: NosmaiCloudFilterType.beautyEffect,
);

final pagination = nosmai.lastPaginationInfo;
```

`version` is optional. Cloud filter version 2 is used by default, so existing
`getCloudFilters()` calls remain unchanged.

Download and apply a cloud filter:

```dart
final result = await nosmai.downloadCloudFilter(filter.id);
final path = result['path'] as String?;
if (path != null) {
  await nosmai.applyEffect(path);
}
```

## Camera Controls

```dart
await nosmai.switchCamera();

final photo = await nosmai.capturePhoto();
if (photo.success) {
  await nosmai.saveImageToGallery(photo.imageData!);
}

await nosmai.startRecording();
final recording = await nosmai.stopRecording();
if (recording.success && recording.videoPath != null) {
  await nosmai.saveVideoToGallery(recording.videoPath!);
}
```

## Lifecycle

Use `pauseCamera`/`resumeCamera` for short tab changes where you want fast
return to the camera. Use `cleanup` when leaving the camera flow and releasing
native camera/GL resources.

```dart
await nosmai.pauseCamera();
await nosmai.resumeCamera();
await nosmai.cleanup();
```

## Support

- Plugin issues: [GitHub Issues](https://github.com/nosmai/nosmai_camera_sdk_flutter/issues)
- SDK documentation: [https://docs-sdk.nosmai.com](https://docs-sdk.nosmai.com/)
- License registration: [https://effects.nosmai.com/](https://effects.nosmai.com/)

## License

MIT License. Nosmai SDK usage requires separate licensing.

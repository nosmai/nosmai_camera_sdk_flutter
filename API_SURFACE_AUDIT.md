# Nosmai Flutter Plugin — API Surface Audit

Generated from source, 2026-07-29, camsdk_v2 `v2-dev`.

## Counts

| Layer | Count |
|---|---|
| Dart public API (`NosmaiFlutter`) | 104 |
| Dart → native calls | 105 |
| iOS handlers | 104 |
| Android handlers | 110 |
| Union of all method names | 113 |

---

# 1. Cross-layer matrix

| Method | Dart | iOS | Android |
|---|:--:|:--:|:--:|
| `adjustHSB` | ✅ | ✅ | ✅ |
| `applyBlusher` | ✅ | ✅ | ✅ |
| `applyBrightnessFilter` | ✅ | ✅ | ✅ |
| `applyContrastFilter` | ✅ | ✅ | ✅ |
| `applyEffect` | ✅ | ✅ | ✅ |
| `applyEyeEnlargement` | — | — | ✅ |
| `applyEyebrow` | ✅ | ✅ | ✅ |
| `applyEyelash` | ✅ | ✅ | ✅ |
| `applyEyeshadow` | ✅ | ✅ | ✅ |
| `applyFaceSlimming` | — | — | ✅ |
| `applyFilter` | ✅ | ✅ | ✅ |
| `applyGrayscaleFilter` | ✅ | ✅ | ✅ |
| `applyHue` | ✅ | ✅ | ✅ |
| `applyLipstick` | ✅ | ✅ | ✅ |
| `applyMakeupBlendLevel` | ✅ | — | ✅ |
| `applyNoseSize` | — | — | ✅ |
| `applyRGBFilter` | ✅ | ✅ | ✅ |
| `applySharpening` | ✅ | ✅ | ✅ |
| `applySkinSmoothing` | ✅ | ✅ | ✅ |
| `applySkinWhitening` | ✅ | ✅ | ✅ |
| `applyTeethWhitening` | ✅ | ✅ | ✅ |
| `applyWhiteBalance` | ✅ | ✅ | ✅ |
| `capturePhoto` | ✅ | ✅ | ✅ |
| `cleanup` | ✅ | ✅ | ✅ |
| `clearAREffect` | ✅ | ✅ | ✅ |
| `clearAll` | ✅ | ✅ | ✅ |
| `clearBackgroundSegmentation` | ✅ | ✅ | ✅ |
| `clearFilter` | ✅ | ✅ | ✅ |
| `clearFilterCache` | ✅ | ✅ | ✅ |
| `clearLocalFiltersCache` | ✅ | ✅ | ✅ |
| `clearRenderSurface` | ✅ | — | ✅ |
| `configureCamera` | ✅ | ✅ | ✅ |
| `createTexture` | ✅ | — | — |
| `detachCameraView` | ✅ | ✅ | ✅ |
| `dispose` | — | — | ✅ |
| `downloadCloudFilter` | ✅ | ✅ | ✅ |
| `getActiveEffectInfo` | ✅ | ✅ | ✅ |
| `getActiveEffects` | ✅ | ✅ | ✅ |
| `getActiveFilterInfo` | ✅ | ✅ | ✅ |
| `getAllLocalFilters` | ✅ | ✅ | ✅ |
| `getCloudFilters` | ✅ | ✅ | ✅ |
| `getCurrentPipelineState` | — | ✅ | ✅ |
| `getCurrentRecordingDuration` | ✅ | ✅ | ✅ |
| `getDebugFilters` | ✅ | ✅ | ✅ |
| `getEffectParameterValue` | ✅ | ✅ | ✅ |
| `getEffectParameters` | ✅ | ✅ | ✅ |
| `getFilters` | — | — | ✅ |
| `getFlashMode` | ✅ | ✅ | ✅ |
| `getLipstickColors` | ✅ | ✅ | ✅ |
| `getLocalBackgrounds` | ✅ | ✅ | ✅ |
| `getLocalBeautyEffects` | ✅ | ✅ | ✅ |
| `getLocalEffects` | ✅ | ✅ | ✅ |
| `getLocalFilters` | ✅ | ✅ | ✅ |
| `getPlatformVersion` | ✅ | ✅ | ✅ |
| `getTorchMode` | ✅ | ✅ | ✅ |
| `hasBlusher` | ✅ | ✅ | ✅ |
| `hasEyebrow` | ✅ | ✅ | ✅ |
| `hasEyelash` | ✅ | ✅ | ✅ |
| `hasEyeshadow` | ✅ | ✅ | ✅ |
| `hasFlash` | ✅ | ✅ | ✅ |
| `hasLipstick` | ✅ | ✅ | ✅ |
| `hasTorch` | ✅ | ✅ | ✅ |
| `initWithLicense` | ✅ | ✅ | ✅ |
| `isAdvancedFiltersEnabled` | ✅ | ✅ | ✅ |
| `isBeautyEffectEnabled` | ✅ | ✅ | ✅ |
| `isCloudFilterEnabled` | ✅ | ✅ | ✅ |
| `isRecording` | ✅ | ✅ | ✅ |
| `pauseCamera` | ✅ | ✅ | ✅ |
| `reinitializePreview` | ✅ | ✅ | ✅ |
| `removeAllBeautyEffects` | ✅ | ✅ | ✅ |
| `removeAllFilters` | ✅ | ✅ | ✅ |
| `removeAllMakeup` | ✅ | ✅ | ✅ |
| `removeAllMorphing` | ✅ | ✅ | ✅ |
| `removeBlusher` | ✅ | ✅ | ✅ |
| `removeBuiltInFilterByName` | ✅ | ✅ | ✅ |
| `removeBuiltInFilters` | ✅ | ✅ | ✅ |
| `removeCloudFilter` | ✅ | ✅ | ✅ |
| `removeEffect` | ✅ | ✅ | ✅ |
| `removeEyeColoring` | ✅ | ✅ | ✅ |
| `removeEyebrow` | ✅ | ✅ | ✅ |
| `removeEyelash` | ✅ | ✅ | ✅ |
| `removeEyeshadow` | ✅ | ✅ | ✅ |
| `removeLipstick` | ✅ | ✅ | ✅ |
| `resetHSBFilter` | ✅ | ✅ | ✅ |
| `resumeCamera` | ✅ | ✅ | ✅ |
| `saveImageToGallery` | ✅ | ✅ | ✅ |
| `saveVideoToGallery` | ✅ | ✅ | ✅ |
| `setBackgroundSegmentation` | ✅ | ✅ | ✅ |
| `setBlusherIntensity` | ✅ | ✅ | ✅ |
| `setEffectParameter` | ✅ | ✅ | ✅ |
| `setEffectParameterString` | ✅ | ✅ | ✅ |
| `setEyeColor` | ✅ | ✅ | ✅ |
| `setEyeColorIntensity` | ✅ | ✅ | ✅ |
| `setEyeSizeLevel` | ✅ | ✅ | ✅ |
| `setEyebrowIntensity` | ✅ | ✅ | ✅ |
| `setEyelashIntensity` | ✅ | ✅ | ✅ |
| `setEyeshadowIntensity` | ✅ | ✅ | ✅ |
| `setFaceSlimLevel` | ✅ | ✅ | ✅ |
| `setFlashMode` | ✅ | ✅ | ✅ |
| `setLipstickIntensity` | ✅ | ✅ | ✅ |
| `setNoseSlimLevel` | ✅ | ✅ | ✅ |
| `setPreviewView` | ✅ | ✅ | ✅ |
| `setRenderSurface` | ✅ | — | ✅ |
| `setReshape` | ✅ | ✅ | ✅ |
| `setTorchMode` | ✅ | ✅ | ✅ |
| `startLiveFrameStream` | — | ✅ | — |
| `startProcessing` | ✅ | ✅ | ✅ |
| `startRecording` | ✅ | ✅ | ✅ |
| `stopLiveFrameStream` | — | ✅ | — |
| `stopProcessing` | ✅ | ✅ | ✅ |
| `stopRecording` | ✅ | ✅ | ✅ |
| `switchCamera` | ✅ | ✅ | ✅ |
| `validateLocalFilters` | ✅ | ✅ | ✅ |

---

# 2. iOS

104 handlers in `ios/Classes/NosmaiFlutterPlugin.m`.

`NosmaiCore.shared` is the ObjC facade; `.effects` / `.camera` are its sub-objects. `NosmaiSDK.sharedInstance` is the lower-level singleton. Runtime-resolved entries use `NSSelectorFromString` + `objc_msgSend` so the plugin still compiles against an older vendored framework.

| Channel method | Native API used |
|---|---|
| `adjustHSB` | `NosmaiCore.effects.adjustHSBWithHue` |
| `applyBlusher` | `NosmaiSDK.applyBlusherWithStyle`<br>`NosmaiSDK.setBlusherIntensity` |
| `applyBrightnessFilter` | `NosmaiCore.effects.applyBrightnessFilter` |
| `applyContrastFilter` | `NosmaiCore.effects.applyContrastFilter` |
| `applyEffect` | `NosmaiCore.effects.applyEffect` |
| `applyEyebrow` | `NosmaiSDK.applyEyebrowWithStyle`<br>`NosmaiSDK.setEyebrowIntensity` |
| `applyEyelash` | `NosmaiSDK.applyEyelashWithStyle`<br>`NosmaiSDK.setEyelashIntensity` |
| `applyEyeshadow` | `NosmaiSDK.applyEyeshadowWithStyle`<br>`NosmaiSDK.setEyeshadowIntensity` |
| `applyFilter` | `NosmaiCore.effects.applyEffect` |
| `applyGrayscaleFilter` | `NosmaiCore.effects.applyGrayscaleFilter` |
| `applyHue` | `NosmaiCore.effects.applyHue` |
| `applyLipstick` | `NosmaiSDK.applyLipstickWithStyle`<br>`NosmaiSDK.setLipstickIntensity` |
| `applyRGBFilter` | `NosmaiCore.effects.applyRGBFilterWithRed` |
| `applySharpening` | `NosmaiCore.effects.applySharpening` |
| `applySkinSmoothing` | `NosmaiCore.effects.applySkinSmoothing` |
| `applySkinWhitening` | `NosmaiCore.effects.applySkinWhitening` |
| `applyTeethWhitening` | `NosmaiCore.effects.applyTeethWhitening` |
| `applyWhiteBalance` | `NosmaiCore.effects.applyWhiteBalanceWithTemperature` |
| `capturePhoto` | `NosmaiCore.capturePhoto` |
| `cleanup` | `NosmaiCore.cleanup` |
| `clearAREffect` | `NosmaiCore.effects.clearAREffect` |
| `clearAll` | `NosmaiCore.effects.clearAll` |
| `clearBackgroundSegmentation` | `NosmaiCore.effects.clearBackgroundSegmentation` |
| `clearFilter` | `NosmaiCore.effects.clearFilter` |
| `clearFilterCache` | _—_ |
| `clearLocalFiltersCache` | _—_ |
| `configureCamera` | `NosmaiCore.camera.updateConfiguration`<br>`NosmaiCore.camera.setDelegate` |
| `detachCameraView` | `NosmaiSDK.setPreviewView` |
| `downloadCloudFilter` | `NosmaiSDK.isCloudFilterDownloaded`<br>`NosmaiSDK.getCloudFilterLocalPath`<br>`NosmaiSDK.downloadCloudFilter` |
| `getActiveEffectInfo` | `NosmaiCore.effects.currentPipelineState` |
| `getActiveEffects` | _—_ |
| `getActiveFilterInfo` | `NosmaiCore.effects.currentPipelineState` |
| `getAllLocalFilters` | _—_ |
| `getCloudFilters` | `NosmaiSDK.respondsToSelector`<br>`NosmaiSDK.getCloudFiltersWithOptions`<br>`NosmaiSDK.getCloudFilters` |
| `getCurrentPipelineState` | `NosmaiCore.effects.currentPipelineState` |
| `getCurrentRecordingDuration` | `NosmaiCore.currentRecordingDuration` |
| `getDebugFilters` | _—_ |
| `getEffectParameterValue` | `NosmaiSDK.getEffectParameterValue` |
| `getEffectParameters` | `NosmaiSDK.getEffectParameters` |
| `getFlashMode` | `NosmaiCore.camera.hasFlash` |
| `getLipstickColors` | _—_ |
| `getLocalBackgrounds` | _—_ |
| `getLocalBeautyEffects` | _—_ |
| `getLocalEffects` | _—_ |
| `getLocalFilters` | _—_ |
| `getPlatformVersion` | _—_ |
| `getTorchMode` | `NosmaiCore.camera.hasTorch` |
| `hasBlusher` | _—_ |
| `hasEyebrow` | _—_ |
| `hasEyelash` | _—_ |
| `hasEyeshadow` | _—_ |
| `hasFlash` | `NosmaiCore.camera.hasFlash` |
| `hasLipstick` | _—_ |
| `hasTorch` | `NosmaiCore.camera.hasTorch` |
| `initWithLicense` | `NosmaiCore.initializeWithAPIKey`<br>`NosmaiCore.camera.setDelegate`<br>`NosmaiCore.effects.setDelegate` |
| `isAdvancedFiltersEnabled` | `NosmaiCore.effects.isAdvancedFiltersEnabled` |
| `isBeautyEffectEnabled` | `NosmaiCore.effects.isBeautyEffectEnabled` |
| `isCloudFilterEnabled` | `NosmaiCore.effects.isCloudFilterEnabled` |
| `isRecording` | _—_ |
| `pauseCamera` | `NosmaiCore.camera.stopCapture` |
| `reinitializePreview` | _—_ |
| `removeAllBeautyEffects` | `NosmaiSDK.removeAllBeautyEffects` |
| `removeAllFilters` | `NosmaiCore.effects.removeAllEffects` |
| `removeAllMakeup` | `NosmaiSDK.removeAllMakeup` |
| `removeAllMorphing` | `NosmaiSDK.removeAllMorphing` |
| `removeBlusher` | `NosmaiSDK.removeBlusher` |
| `removeBuiltInFilterByName` | `NosmaiCore.effects.removeBuiltInFilterByName` |
| `removeBuiltInFilters` | `NosmaiCore.effects.removeBuiltInFilters` |
| `removeCloudFilter` | `NosmaiCore.effects.removeCloudFilter` |
| `removeEffect` | `NosmaiSDK.removeEffectInfo` |
| `removeEyeColoring` | `NosmaiSDK.removeEyeColoring` |
| `removeEyebrow` | `NosmaiSDK.removeEyebrow` |
| `removeEyelash` | `NosmaiSDK.removeEyelash` |
| `removeEyeshadow` | `NosmaiSDK.removeEyeshadow` |
| `removeLipstick` | `NosmaiSDK.removeLipstick` |
| `resetHSBFilter` | `NosmaiCore.effects.resetHSBFilter` |
| `resumeCamera` | `NosmaiCore.camera.startCapture` |
| `saveImageToGallery` | _—_ |
| `saveVideoToGallery` | _—_ |
| `setBackgroundSegmentation` | `NosmaiCore.effects.setBackgroundSegmentation` |
| `setBlusherIntensity` | `NosmaiSDK.setBlusherIntensity` |
| `setEffectParameter` | `NosmaiSDK.setEffectParameter` |
| `setEffectParameterString` | `NosmaiSDK.setEffectParameter` |
| `setEyeColor` | `NosmaiSDK.setEyeColorR`<br>`NosmaiSDK.setEyeColorIntensity` |
| `setEyeColorIntensity` | `NosmaiSDK.setEyeColorIntensity` |
| `setEyeSizeLevel` | `NosmaiSDK.setEyeSizeLevel` |
| `setEyebrowIntensity` | `NosmaiSDK.setEyebrowIntensity` |
| `setEyelashIntensity` | `NosmaiSDK.setEyelashIntensity` |
| `setEyeshadowIntensity` | `NosmaiSDK.setEyeshadowIntensity` |
| `setFaceSlimLevel` | `NosmaiSDK.setFaceSlimLevel` |
| `setFlashMode` | `NosmaiCore.camera.setFlashMode` |
| `setLipstickIntensity` | `NosmaiSDK.setLipstickIntensity` |
| `setNoseSlimLevel` | `NosmaiSDK.setNoseSlimLevel` |
| `setPreviewView` | _—_ |
| `setReshape` | `NosmaiSDK.setReshapeType:value: (runtime-resolved)` |
| `setTorchMode` | `NosmaiCore.camera.setTorchMode` |
| `startLiveFrameStream` | _—_ |
| `startProcessing` | `NosmaiCore.camera.startCapture`<br>`NosmaiSDK.startProcessing` |
| `startRecording` | `NosmaiCore.startRecordingWithCompletion` |
| `stopLiveFrameStream` | _—_ |
| `stopProcessing` | `NosmaiSDK.stopProcessing`<br>`NosmaiCore.camera.stopCapture` |
| `stopRecording` | `NosmaiCore.stopRecordingWithCompletion`<br>`NosmaiCore.currentRecordingDuration` |
| `switchCamera` | `NosmaiCore.camera.switchCamera` |
| `validateLocalFilters` | _—_ |

---

# 3. Android

110 handlers in `android/.../NosmaiFlutterPlugin.kt`.

`NosmaiSDK` / `NosmaiBeauty` / `NosmaiEffects` / `NosmaiFilterEngine` are the Java API classes in the AAR; `Nosmai` is the internal JNI bridge.

| Channel method | Native API used |
|---|---|
| `adjustHSB` | `NosmaiBeauty.applyHue` |
| `applyBlusher` | `NosmaiBeauty.BLUSHER_NATURAL`<br>`NosmaiBeauty.applyBlusherStyle`<br>`NosmaiBeauty.setMakeupIntensity` |
| `applyBrightnessFilter` | `NosmaiBeauty.applyBrightness` |
| `applyContrastFilter` | `NosmaiBeauty.applyContrast` |
| `applyEffect` | `NosmaiSDK.applyEffect` |
| `applyEyeEnlargement` | `NosmaiBeauty.applyEyeEnlargement` |
| `applyEyebrow` | `NosmaiBeauty.applyEyebrowStyle`<br>`NosmaiBeauty.setMakeupIntensity`<br>`NosmaiBeauty.MAKEUP_EYEBROW` |
| `applyEyelash` | `NosmaiBeauty.applyEyelashStyle`<br>`NosmaiBeauty.setMakeupIntensity`<br>`NosmaiBeauty.MAKEUP_EYELASH` |
| `applyEyeshadow` | `NosmaiBeauty.EYESHADOW_NATURAL`<br>`NosmaiBeauty.applyEyeshadowStyle`<br>`NosmaiBeauty.setMakeupIntensity` |
| `applyFaceSlimming` | `NosmaiBeauty.applyFaceSlimming` |
| `applyFilter` | `NosmaiSDK.applyEffect` |
| `applyGrayscaleFilter` | `NosmaiBeauty.setGrayscaleEnabled` |
| `applyHue` | `NosmaiBeauty.applyHue` |
| `applyLipstick` | `NosmaiBeauty.LIPSTICK_MATTE`<br>`NosmaiBeauty.applyLipstickStyle`<br>`NosmaiBeauty.setMakeupIntensity` |
| `applyMakeupBlendLevel` | `NosmaiBeauty.setMakeupIntensity`<br>`NosmaiBeauty.MAKEUP_LIPSTICK`<br>`NosmaiBeauty.MAKEUP_BLUSHER` |
| `applyNoseSize` | `NosmaiBeauty.applyNoseSize` |
| `applyRGBFilter` | `NosmaiBeauty.applyRGB` |
| `applySharpening` | `NosmaiBeauty.applySharpen` |
| `applySkinSmoothing` | `NosmaiBeauty.applySkinSmoothing` |
| `applySkinWhitening` | `NosmaiBeauty.applySkinWhitening` |
| `applyTeethWhitening` | `NosmaiBeauty.applyTeethWhitening` |
| `applyWhiteBalance` | `NosmaiBeauty.applyWhiteBalance` |
| `capturePhoto` | _—_ |
| `cleanup` | `NosmaiSDK.stopProcessing`<br>`NosmaiEffects.removeEffect`<br>`NosmaiBeauty.removeAllBeautyFilters` |
| `clearAREffect` | `NosmaiSDK.clearAREffect` |
| `clearAll` | `NosmaiSDK.clearAllEffects` |
| `clearBackgroundSegmentation` | `NosmaiEffects.clearBackgroundSegmentation` |
| `clearFilter` | `NosmaiSDK.clearFilter` |
| `clearFilterCache` | _—_ |
| `clearLocalFiltersCache` | _—_ |
| `clearRenderSurface` | `NosmaiSDK.clearRenderSurface` |
| `configureCamera` | `NosmaiSDK.setCameraFacing`<br>`NosmaiSDK.setMirrorX` |
| `detachCameraView` | _—_ |
| `dispose` | `NosmaiSDK.stopProcessing`<br>`NosmaiSDK.stopRecording`<br>`NosmaiSDK.RecordingCallback` |
| `downloadCloudFilter` | _—_ |
| `getActiveEffectInfo` | `NosmaiEffects.getActiveEffectInfo` |
| `getActiveEffects` | `NosmaiEffects.getCurrentPipelineState` |
| `getActiveFilterInfo` | `NosmaiEffects.getActiveFilterInfo` |
| `getAllLocalFilters` | _—_ |
| `getCloudFilters` | _—_ |
| `getCurrentPipelineState` | `NosmaiEffects.getCurrentPipelineState` |
| `getCurrentRecordingDuration` | _—_ |
| `getDebugFilters` | `NosmaiEffects.getDebugFilters`<br>`NosmaiEffects.DebugFiltersCallback` |
| `getEffectParameterValue` | `NosmaiEffects.getEffectParameterValue` |
| `getEffectParameters` | `NosmaiEffects.getEffectParameters` |
| `getFilters` | _—_ |
| `getFlashMode` | _—_ |
| `getLipstickColors` | _—_ |
| `getLocalBackgrounds` | _—_ |
| `getLocalBeautyEffects` | _—_ |
| `getLocalEffects` | _—_ |
| `getLocalFilters` | _—_ |
| `getPlatformVersion` | _—_ |
| `getTorchMode` | _—_ |
| `hasBlusher` | `NosmaiBeauty.isMakeupActive` |
| `hasEyebrow` | `NosmaiBeauty.isMakeupActive` |
| `hasEyelash` | `NosmaiBeauty.isMakeupActive` |
| `hasEyeshadow` | `NosmaiBeauty.isMakeupActive` |
| `hasFlash` | _—_ |
| `hasLipstick` | `NosmaiBeauty.isMakeupActive` |
| `hasTorch` | _—_ |
| `initWithLicense` | _—_ |
| `isAdvancedFiltersEnabled` | _—_ |
| `isBeautyEffectEnabled` | `Nosmai.isBeautyEnabled` |
| `isCloudFilterEnabled` | _—_ |
| `isRecording` | _—_ |
| `pauseCamera` | _—_ |
| `reinitializePreview` | `NosmaiSDK.startProcessing`<br>`NosmaiSDK.setCameraFacing`<br>`NosmaiSDK.setMirrorX` |
| `removeAllBeautyEffects` | `NosmaiBeauty.clearAllBeautyFilters` |
| `removeAllFilters` | `NosmaiSDK.clearAllEffects` |
| `removeAllMakeup` | `NosmaiBeauty.removeMakeup`<br>`NosmaiBeauty.MAKEUP_ALL` |
| `removeAllMorphing` | `NosmaiBeauty.clearReshapes` |
| `removeBlusher` | `NosmaiBeauty.removeMakeup` |
| `removeBuiltInFilterByName` | `NosmaiBeauty.removeMakeup`<br>`NosmaiBeauty.MAKEUP_LIPSTICK`<br>`NosmaiBeauty.MAKEUP_EYESHADOW` |
| `removeBuiltInFilters` | `NosmaiBeauty.clearAllBeautyFilters` |
| `removeCloudFilter` | _—_ |
| `removeEffect` | `NosmaiEffects.removeEffect` |
| `removeEyeColoring` | `Nosmai.enableEyeColoringFilter` |
| `removeEyebrow` | `NosmaiBeauty.removeMakeup` |
| `removeEyelash` | `NosmaiBeauty.removeMakeup` |
| `removeEyeshadow` | `NosmaiBeauty.removeMakeup` |
| `removeLipstick` | `NosmaiBeauty.removeMakeup` |
| `resetHSBFilter` | `NosmaiBeauty.applyHue` |
| `resumeCamera` | _—_ |
| `saveImageToGallery` | _—_ |
| `saveVideoToGallery` | _—_ |
| `setBackgroundSegmentation` | `NosmaiEffects.setBackgroundSegmentation` |
| `setBlusherIntensity` | `NosmaiBeauty.setMakeupIntensity` |
| `setEffectParameter` | `NosmaiEffects.setEffectParameter` |
| `setEffectParameterString` | `NosmaiEffects.setEffectParameter` |
| `setEyeColor` | `Nosmai.enableEyeColoringFilter`<br>`Nosmai.setEyeColor`<br>`Nosmai.setEyeColorIntensity` |
| `setEyeColorIntensity` | `Nosmai.setEyeColorIntensity` |
| `setEyeSizeLevel` | `NosmaiBeauty.applyMorphEyeSize` |
| `setEyebrowIntensity` | `NosmaiBeauty.setMakeupIntensity` |
| `setEyelashIntensity` | `NosmaiBeauty.setMakeupIntensity` |
| `setEyeshadowIntensity` | `NosmaiBeauty.setMakeupIntensity` |
| `setFaceSlimLevel` | `NosmaiBeauty.applyMorphFaceSlim` |
| `setFlashMode` | _—_ |
| `setLipstickIntensity` | `NosmaiBeauty.setMakeupIntensity` |
| `setNoseSlimLevel` | `NosmaiBeauty.applyMorphNoseSlim` |
| `setPreviewView` | _—_ |
| `setRenderSurface` | `NosmaiSDK.setRenderSurface`<br>`NosmaiSDK.setMirrorX`<br>`NosmaiSDK.startProcessing` |
| `setReshape` | `NosmaiBeauty.setReshape` |
| `setTorchMode` | _—_ |
| `startProcessing` | `NosmaiSDK.startProcessing`<br>`NosmaiSDK.setCameraFacing`<br>`NosmaiSDK.setMirrorX` |
| `startRecording` | `NosmaiSDK.startRecording`<br>`NosmaiSDK.RecordingCallback` |
| `stopProcessing` | `NosmaiSDK.stopProcessing` |
| `stopRecording` | `NosmaiSDK.stopRecording`<br>`NosmaiSDK.RecordingCallback` |
| `switchCamera` | `NosmaiSDK.setCameraFacing`<br>`NosmaiSDK.startProcessing` |
| `validateLocalFilters` | _—_ |

---

# 4. Dart public API

104 public methods on `NosmaiFlutter` (`lib/src/core/nosmai_api.dart`).

| # | Method | Reaches native |
|---:|---|:--:|
| 1 | `adjustHSB` | ✅ |
| 2 | `applyBlusher` | ✅ |
| 3 | `applyBrightnessFilter` | ✅ |
| 4 | `applyContrastFilter` | ✅ |
| 5 | `applyEffect` | ✅ |
| 6 | `applyEyebrow` | ✅ |
| 7 | `applyEyelash` | ✅ |
| 8 | `applyEyeshadow` | ✅ |
| 9 | `applyFilter` | ✅ |
| 10 | `applyGrayscaleFilter` | ✅ |
| 11 | `applyHue` | ✅ |
| 12 | `applyLipstick` | ✅ |
| 13 | `applyMakeupBlendLevel` | ✅ |
| 14 | `applyRGBFilter` | ✅ |
| 15 | `applySharpening` | ✅ |
| 16 | `applySkinSmoothing` | ✅ |
| 17 | `applySkinWhitening` | ✅ |
| 18 | `applyTeethWhitening` | ✅ |
| 19 | `applyWhiteBalance` | ✅ |
| 20 | `capturePhoto` | ✅ |
| 21 | `cleanup` | ✅ |
| 22 | `clearAREffect` | ✅ |
| 23 | `clearAll` | ✅ |
| 24 | `clearBackgroundSegmentation` | ✅ |
| 25 | `clearCache` | — |
| 26 | `clearFilter` | ✅ |
| 27 | `clearLocalFiltersCache` | ✅ |
| 28 | `configureCamera` | ✅ |
| 29 | `detachCameraView` | ✅ |
| 30 | `dispatchNativeActiveEffects` | — |
| 31 | `dispatchNativeDownloadProgress` | — |
| 32 | `dispatchNativeError` | — |
| 33 | `dispatchNativeLicenseStatus` | — |
| 34 | `dispatchNativeRecordingProgress` | — |
| 35 | `dispose` | — |
| 36 | `downloadCloudFilter` | ✅ |
| 37 | `getActiveBeautyEffectInfo` | — |
| 38 | `getActiveEffectInfo` | ✅ |
| 39 | `getActiveEffects` | ✅ |
| 40 | `getActiveFilterInfo` | ✅ |
| 41 | `getAllLocalFilters` | ✅ |
| 42 | `getCloudFilters` | ✅ |
| 43 | `getDebugFilters` | ✅ |
| 44 | `getEffectParameterValue` | ✅ |
| 45 | `getEffectParameters` | ✅ |
| 46 | `getFlashMode` | ✅ |
| 47 | `getLipstickColors` | ✅ |
| 48 | `getLocalBackgrounds` | ✅ |
| 49 | `getLocalBeautyEffects` | ✅ |
| 50 | `getLocalEffects` | ✅ |
| 51 | `getLocalFilters` | ✅ |
| 52 | `getTorchMode` | ✅ |
| 53 | `hasBlusher` | ✅ |
| 54 | `hasEyebrow` | ✅ |
| 55 | `hasEyelash` | ✅ |
| 56 | `hasEyeshadow` | ✅ |
| 57 | `hasFlash` | ✅ |
| 58 | `hasLipstick` | ✅ |
| 59 | `hasTorch` | ✅ |
| 60 | `initialize` | — |
| 61 | `isAdvancedFiltersEnabled` | ✅ |
| 62 | `isBeautyFilterEnabled` | — |
| 63 | `isCloudFilterEnabled` | ✅ |
| 64 | `pauseCamera` | ✅ |
| 65 | `reinitializePreview` | ✅ |
| 66 | `removeAllBeautyEffects` | ✅ |
| 67 | `removeAllFilters` | ✅ |
| 68 | `removeAllMakeup` | ✅ |
| 69 | `removeAllMorphing` | ✅ |
| 70 | `removeBlusher` | ✅ |
| 71 | `removeBuiltInFilters` | ✅ |
| 72 | `removeCloudFilter` | ✅ |
| 73 | `removeEffect` | ✅ |
| 74 | `removeEyeColoring` | ✅ |
| 75 | `removeEyebrow` | ✅ |
| 76 | `removeEyelash` | ✅ |
| 77 | `removeEyeshadow` | ✅ |
| 78 | `removeLipstick` | ✅ |
| 79 | `resetHSBFilter` | ✅ |
| 80 | `resumeCamera` | ✅ |
| 81 | `saveImageToGallery` | ✅ |
| 82 | `saveVideoToGallery` | ✅ |
| 83 | `setBackgroundSegmentation` | ✅ |
| 84 | `setBlusherIntensity` | ✅ |
| 85 | `setEffectParameter` | ✅ |
| 86 | `setEffectParameterString` | ✅ |
| 87 | `setEyeColor` | ✅ |
| 88 | `setEyeColorIntensity` | ✅ |
| 89 | `setEyeSizeLevel` | ✅ |
| 90 | `setEyebrowIntensity` | ✅ |
| 91 | `setEyelashIntensity` | ✅ |
| 92 | `setEyeshadowIntensity` | ✅ |
| 93 | `setFaceSlimLevel` | ✅ |
| 94 | `setFlashMode` | ✅ |
| 95 | `setLipstickIntensity` | ✅ |
| 96 | `setNoseSlimLevel` | ✅ |
| 97 | `setReshape` | ✅ |
| 98 | `setTorchMode` | ✅ |
| 99 | `startProcessing` | ✅ |
| 100 | `startRecording` | ✅ |
| 101 | `stopProcessing` | ✅ |
| 102 | `stopRecording` | ✅ |
| 103 | `switchCamera` | ✅ |
| 104 | `validateLocalFilters` | ✅ |

---

# 5. Gaps


## Dart calls with NO iOS handler (4)

Raise `MissingPluginException` on iOS.

- `applyMakeupBlendLevel`
- `clearRenderSurface`
- `createTexture`
- `setRenderSurface`

## Dart calls with NO Android handler (1)

Raise `MissingPluginException` on Android.

- `createTexture`

## iOS handlers Dart never calls (3)

- `getCurrentPipelineState`
- `startLiveFrameStream`
- `stopLiveFrameStream`

## Android handlers Dart never calls (6)

- `applyEyeEnlargement`
- `applyFaceSlimming`
- `applyNoseSize`
- `dispose`
- `getCurrentPipelineState`
- `getFilters`

## In Android, not in iOS (8)

- `applyEyeEnlargement`
- `applyFaceSlimming`
- `applyMakeupBlendLevel`
- `applyNoseSize`
- `clearRenderSurface`
- `dispose`
- `getFilters`
- `setRenderSurface`

## In iOS, not in Android (2)

- `startLiveFrameStream`
- `stopLiveFrameStream`

## Public API with no channel call (10)

Dart-only, or inbound-from-native (`dispatchNative*`).

- `clearCache`
- `dispatchNativeActiveEffects`
- `dispatchNativeDownloadProgress`
- `dispatchNativeError`
- `dispatchNativeLicenseStatus`
- `dispatchNativeRecordingProgress`
- `dispose`
- `getActiveBeautyEffectInfo`
- `initialize`
- `isBeautyFilterEnabled`

---

# 6. Method / caveats

- Dart calls extracted by regex; nested generics (`invokeMethod<Map<dynamic, dynamic>>`) broke earlier patterns and made ~18 live methods look dead. Final pattern allows nesting, spot-checked against `capturePhoto` and `getLocalFilters`.
- Android handler list is bounded to the `when (call.method)` block by brace depth; an unbounded grep also matched helper `when`-branches (`blur`, `color`, `on`, `off`, …) that are not channel names.
- Native-API column resolved for 80/102 iOS and 78/110 Android handlers. Blank means the handler is pure plumbing (cache, state, argument validation) or calls through a helper this extraction did not follow — not that it does nothing.
- `dispose` (Android) may be a lifecycle hook rather than a channel method.
- `startLiveFrameStream` / `stopLiveFrameStream` (iOS) are called by the Agora bridge via `objc_msgSend` reflection, NOT the method channel — absent from the Dart list by design, not dead.

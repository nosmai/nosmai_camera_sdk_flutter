/*
 * NosmaiSDK.h
 * Nosmai SDK - Simple and Powerful iOS Filter Framework
 *
 * Created by Nosmai SDK Team
 * Copyright © 2024 Nosmai. All rights reserved.
 */

#ifndef NOSMAI_SDK_H
#define NOSMAI_SDK_H

#import <AVFoundation/AVFoundation.h>
#import <Foundation/Foundation.h>

#if TARGET_OS_IPHONE
#import <UIKit/UIKit.h>
#else
#import <AppKit/AppKit.h>
#define UIView NSView
#endif
#import "NosmaiTypes.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, NosmaiPipelineMode) {
  NosmaiPipelineModeIdle = 0,
  NosmaiPipelineModeEffectsFilters,
  NosmaiPipelineModeFiltersBackground,
  NosmaiPipelineModeBeautyFilters,
};

/**
 * What is currently driving the background, so a host app can render the right
 * UI (e.g. show a background toggle only when the user controls it).
 *   None    – no background active
 *   Manual  – user set it (blur/image/color/video/segmentation API)
 *   Filter  – a regular filter that requires segmentation
 *   Package – a type:"background" .nosmai package
 *   Effect  – an AR effect that brings its own background
 * If several coexist, the highest-priority one wins: Effect > Package > Manual > Filter.
 */
typedef NS_ENUM(NSUInteger, NosmaiBackgroundSource) {
  NosmaiBackgroundSourceNone = 0,
  NosmaiBackgroundSourceManual,
  NosmaiBackgroundSourceFilter,
  NosmaiBackgroundSourcePackage,
  NosmaiBackgroundSourceEffect,
};

@interface NosmaiBeautyEffectConfig : NSObject <NSCopying>
@property(nonatomic) float faceMorphing;
@property(nonatomic) float eyeSize;
@property(nonatomic) float jaw;
@property(nonatomic) float chin;
@property(nonatomic) float nose;
@property(nonatomic) float lips;
@property(nonatomic) float slimming;
@property(nonatomic) float lipstickIntensity;
@property(nonatomic, strong, nullable) UIColor* lipstickColor;
@property(nonatomic) float eyeColorIntensity;
@property(nonatomic, strong, nullable) UIColor* eyeColor;
@end

typedef NS_ENUM(NSInteger, NosmaiBackgroundSegmentationMode) {
  NosmaiBackgroundSegmentationModeBlur = 0,
  NosmaiBackgroundSegmentationModeColor,
  NosmaiBackgroundSegmentationModeImage,
  NosmaiBackgroundSegmentationModeVideo,  // Video loop as background
};

@interface NosmaiBackgroundSegmentationConfig : NSObject <NSCopying>
@property(nonatomic) NosmaiBackgroundSegmentationMode mode;
@property(nonatomic) float blurStrength;
@property(nonatomic, strong, nullable) UIColor* replacementColor;
@property(nonatomic, strong, nullable) UIImage* replacementImage;
@property(nonatomic, strong, nullable) NSURL* replacementVideoURL;  // Video file URL for video background mode
@end

@interface NosmaiPipelineState : NSObject
@property(nonatomic, readonly) NosmaiPipelineMode mode;
@property(nonatomic, copy, readonly, nullable) NSString* activeFilterPath;
@property(nonatomic, copy, readonly, nullable) NSString* activeEffectPath;
/// Manifest type of the active AR-slot package: "effect" or
/// "beauty_effect". Nil when the AR slot is empty.
@property(nonatomic, copy, readonly, nullable) NSString* activeEffectType;
@property(nonatomic, strong, readonly, nullable)
    NosmaiBeautyEffectConfig* activeBeautyConfig;
@property(nonatomic, strong, readonly, nullable)
    NosmaiBackgroundSegmentationConfig* activeBackgroundConfig;
/// YES if a background is currently active from ANY source (manual, filter,
/// type:background package, or an AR effect). Authoritative — unlike
/// activeBackgroundConfig, which is set only by the manual segmentation API.
@property(nonatomic, readonly) BOOL backgroundActive;
/// What is driving the background (see NosmaiBackgroundSource).
@property(nonatomic, readonly) NosmaiBackgroundSource backgroundSource;
/// Path of the active type:"background" package, or nil if none.
@property(nonatomic, copy, readonly, nullable) NSString* activeBackgroundPackagePath;

/// JSON-safe snapshot for cross-platform bridges (Flutter MethodChannel /
/// React-Native EventEmitter). Contains only strings, numbers, bools and
/// NSNull — every enum is included both as its raw integer and a stable string
/// name (e.g. "mode"/"modeName", "backgroundSource"/"backgroundSourceName").
- (NSDictionary<NSString*, id>*)dictionaryRepresentation;
@end

/// The kind of a local filter — decides how it renders / which slot it occupies.
typedef NS_ENUM(NSInteger, NosmaiFilterType) {
  NosmaiFilterTypeUnknown = 0,
  NosmaiFilterTypeFilter,
  NosmaiFilterTypeEffect,
  NosmaiFilterTypeBeautyEffect,
  NosmaiFilterTypeBackground,
};

/// Mesh-warp reshape types. These ids are the CROSS-PLATFORM CONTRACT — they are
/// byte-for-byte the same values as Android's `NosmaiFilterEngine.RESHAPE_*` /
/// `jni_filter_engine.cc:1032-1043`. Never renumber: the Flutter/RN bridges send
/// the raw integer through to whichever platform is running.
typedef NS_ENUM(NSInteger, NosmaiReshapeType) {
  NosmaiReshapeTypeLip = 0,
  NosmaiReshapeTypeFaceSlim = 1,
  NosmaiReshapeTypeEye = 2,
  NosmaiReshapeTypeNose = 3,
  NosmaiReshapeTypeChin = 4,
  NosmaiReshapeTypeBrow = 5,
  NosmaiReshapeTypeBrowThickness = 6,
  NosmaiReshapeTypeJaw = 7,
  NosmaiReshapeTypeMouthWidth = 8,
  NosmaiReshapeTypeForehead = 9,
};

/// Typed, read-only description of one local filter (mirrors Android
/// NosmaiFilterInfo). Get it from -getFilters and pass -path to
/// applyEffect:completion:. -dictionaryRepresentation preserves the raw map
/// (lossless) for Flutter/RN bridge boundaries.
@interface NosmaiFilterInfo : NSObject
@property(nonatomic, copy, readonly, nullable) NSString* name;
@property(nonatomic, copy, readonly, nullable) NSString* displayName;
/// The .nosmai path — pass this to applyEffect:completion:.
@property(nonatomic, copy, readonly, nullable) NSString* path;
@property(nonatomic, readonly) NosmaiFilterType type;
/// Raw manifest type key: "filter" / "effect" / "beauty_effect" / "background".
@property(nonatomic, copy, readonly, nullable) NSString* typeKey;
@property(nonatomic, copy, readonly, nullable) NSString* previewPath;
@property(nonatomic, readonly) BOOL hasPreview;
/// Named filterDescription because "description" belongs to NSObject.
@property(nonatomic, copy, readonly, nullable) NSString* filterDescription;

/// Wrap a raw filter-item dictionary (as produced by -getAllFilters). Null-safe.
+ (instancetype)filterInfoWithDictionary:(nullable NSDictionary*)dictionary;

/// The original dictionary — every key preserved. Use at a Flutter/RN bridge.
- (NSDictionary<NSString*, id>*)dictionaryRepresentation;
@end

@interface NosmaiCloudFilterRequestOptions : NSObject <NSCopying>
@property(nonatomic, assign) NSInteger page;
@property(nonatomic, assign) NSInteger limit;
@property(nonatomic, assign) NosmaiCloudFilterVersion version;
/// Optional cloud category: effects, filter, bg, beauty_effect. Nil fetches all.
@property(nonatomic, copy, nullable) NSString* filterType;
@property(nonatomic, assign) BOOL fetchAllPages;
@property(nonatomic, assign) BOOL cleanupRemovedFilters;
+ (instancetype)defaultOptions;
@end

@interface NosmaiCloudFilterPaginationInfo : NSObject <NSCopying>
@property(nonatomic, readonly) NSInteger currentPage;
@property(nonatomic, readonly) NSInteger totalPages;
@property(nonatomic, readonly) NSInteger totalFilters;
@property(nonatomic, readonly) NSInteger limit;
@property(nonatomic, readonly) BOOL hasNextPage;
@property(nonatomic, readonly) BOOL hasPreviousPage;
- (instancetype)initWithCurrentPage:(NSInteger)currentPage
                         totalPages:(NSInteger)totalPages
                       totalFilters:(NSInteger)totalFilters
                              limit:(NSInteger)limit
                        hasNextPage:(BOOL)hasNextPage
                    hasPreviousPage:(BOOL)hasPreviousPage
    NS_DESIGNATED_INITIALIZER;
- (instancetype)init;
@end

/**
 * NosmaiSDK - Simple interface for applying filters to camera preview
 *
 * This SDK provides an easy-to-use interface for applying real-time filters
 * to camera input. Initialize with a license key and start applying filters
 * with just a few lines of code.
 *
 * Face detection is handled automatically when needed - no manual setup
 * required.
 */
@interface NosmaiSDK : NSObject

#pragma mark - Delegate

/**
 * Set delegate for SDK events (optional)
 */
@property(nonatomic, weak, nullable) id<NosmaiDelegate> delegate;

#pragma mark - Initialization

/**
 * Initialize the SDK with a license key
 *
 * @param licenseKey Your Nosmai license key
 * @return An initialized SDK instance, or nil if license validation fails
 */
+ (nullable instancetype)initWithLicense:(NSString*)licenseKey;

/**
 * Get the shared SDK instance (must be initialized with license first)
 */
+ (nullable instancetype)sharedInstance;

/**
 * Get the current SDK version
 *
 * @return SDK version string (e.g., "2.0.0")
 */
+ (NSString*)version;

#pragma mark - Camera Setup

/**
 * Configure camera input (required before starting)
 *
 * @param position Front or back camera
 * @param sessionPreset AVFoundation session preset (e.g.,
 * AVCaptureSessionPresetHigh)
 */
- (void)configureCameraWithPosition:(NosmaiCameraPosition)position
                      sessionPreset:(nullable NSString*)sessionPreset;

/**
 * Set the preview view where camera output will be displayed
 *
 * @param view The UIView to use for preview, or nil to detach preview
 */
- (void)setPreviewView:(nullable UIView*)view;

#pragma mark - Processing Control

/**
 * Start processing video input
 */
- (void)startProcessing;

/**
 * Stop processing video input
 */
- (void)stopProcessing;

#pragma mark - External Frame Processing

/**
 * Initialize SDK for offscreen processing without preview view
 *
 * @param width The width of frames that will be processed
 * @param height The height of frames that will be processed
 * @return YES if initialization was successful, NO otherwise
 */
- (BOOL)initializeOffscreenWithWidth:(NSInteger)width height:(NSInteger)height;

/**
 * Set the processing mode for the SDK
 *
 * @param mode The processing mode to use
 */
- (void)setProcessingMode:(NosmaiProcessingMode)mode;

/**
 * Get the current processing mode
 *
 * @return The current processing mode
 */
- (NosmaiProcessingMode)getProcessingMode;

/**
 * Process an external CVPixelBuffer frame
 *
 * @param pixelBuffer The pixel buffer to process
 * @param mirror Whether to mirror the frame horizontally
 * @return YES if processing was successful, NO otherwise
 */
- (BOOL)processFrame:(CVPixelBufferRef)pixelBuffer mirror:(BOOL)mirror;

/**
 * Process an external CMSampleBuffer frame
 *
 * @param sampleBuffer The sample buffer to process
 * @param mirror Whether to mirror the frame horizontally
 * @return YES if processing was successful, NO otherwise
 */
- (BOOL)processSampleBuffer:(CMSampleBufferRef)sampleBuffer mirror:(BOOL)mirror;

/**
 * Process an external frame asynchronously with completion callback
 *
 * @param pixelBuffer The pixel buffer to process
 * @param mirror Whether to mirror the frame horizontally
 * @param completion Callback when processing is complete
 */
- (void)processFrameAsync:(CVPixelBufferRef)pixelBuffer
                   mirror:(BOOL)mirror
               completion:(void (^)(BOOL success, NSError* error))completion;

/**
 * Check if external processing is available
 *
 * @return YES if external processing is available, NO otherwise
 */
- (BOOL)isExternalProcessingAvailable;

/**
 * Get processing performance metrics
 *
 * @return Dictionary with metrics like FPS, processing time, frames processed
 */
- (NSDictionary*)getProcessingMetrics;

#pragma mark - Video Recording Support

/**
 * Set callback for receiving video frames during recording
 * @param callback Block that receives RGBA frame data
 */
- (void)setRecordingCallback:(void (^)(const uint8_t* data,
                                       int width,
                                       int height,
                                       double timestamp))callback;

/**
 * Enable or disable frame capture for recording
 * @param enabled YES to start capturing frames, NO to stop
 */
- (void)setRecordingEnabled:(BOOL)enabled;

/**
 * @brief Enables or disables the output of processed CVPixelBuffers for live
 * streaming or real-time processing.
 *
 * @discussion This enables the internal recording sink to generate pixel
 * buffers for every processed frame without actually writing them to a file.
 * Use setCVPixelBufferCallback to receive these frames. This is separate from
 * file-based recording.
 *
 * @param enabled YES to start generating live frames, NO to stop.
 */
- (void)setLiveFrameOutputEnabled:(BOOL)enabled;

#if TARGET_OS_IPHONE
#pragma mark - Background Segmentation

- (void)setBackgroundBlurEnabled:(BOOL)enabled;
- (BOOL)isBackgroundBlurEnabled;
- (void)setBackgroundBlurStrength:(float)strength;
- (void)setBackgroundImage:(UIImage*)image;
- (void)setBackgroundColor:(UIColor*)color;
- (void)clearBackgroundImage;

// Video Background - Simple API
- (void)setBackgroundVideo:(NSURL*)videoURL;
- (void)clearBackgroundVideo;
#endif

#pragma mark - Filter Application

/**
 * Apply a Nosmai effect from .nosmai file
 * Face detection is automatically enabled if the filter requires it
 *
 * @param effectPath Path to the .nosmai effect file
 * @param completion Completion callback with success status and error
 */
- (void)applyEffect:(NSString*)effectPath
         completion:(nullable void (^)(BOOL success,
                                       NSError* _Nullable error))completion;

/**
 * Deprecated compatibility wrapper for applying a Nosmai package.
 *
 * The operation uses the canonical asynchronous, type-aware apply pipeline.
 * YES means the SDK accepted a valid file path and queued the request; it does
 * not represent the final render result. Use applyEffect:completion: for the
 * final success or error.
 *
 * @param effectPath Path to the .nosmai package
 * @return YES if queued, NO if the SDK or path is invalid
 */
- (BOOL)applyEffectSync:(NSString*)effectPath
    DEPRECATED_MSG_ATTRIBUTE("Use applyEffect:completion:; this compatibility "
                             "wrapper queues the asynchronous apply pipeline.");

/**
 * Apply a filter from its typed NosmaiFilterInfo — same as
 * applyEffect:info.path completion:. Symmetric with -removeEffectInfo:.
 */
- (void)applyEffectInfo:(NosmaiFilterInfo*)filter
             completion:(nullable void (^)(BOOL success,
                                           NSError* _Nullable error))completion;

#pragma mark - Cloud Filters

/**
 * Get list of available cloud filters
 * Returns array of filter dictionaries with id, name, isFree, isDownloaded
 *
 * @return NSArray of filter info, nil if cloud filters not enabled
 */
- (nullable NSArray<NSDictionary*>*)getCloudFilters;

/**
 * Get cloud filters with pagination/filterType options.
 *
 * @param options Request options (page, limit, filterType). Pass nil for
 * defaults.
 * @return Dictionary with keys: "filters" (NSArray) and "pagination"
 * (NosmaiCloudFilterPaginationInfo).
 */
- (nullable NSDictionary<NSString*, id>*)getCloudFiltersWithOptions:
    (nullable NosmaiCloudFilterRequestOptions*)options;

/**
 * Latest pagination info returned by cloud filter API.
 */
- (NosmaiCloudFilterPaginationInfo*)getCloudFilterPaginationInfo;

/**
 * Download a cloud filter
 *
 * @param filterId The filter ID to download
 * @param progressBlock Optional progress callback (0.0 to 1.0)
 * @param completion Completion callback with success status and local path
 */
- (void)downloadCloudFilter:(NSString*)filterId
                   progress:(nullable void (^)(float progress))progressBlock
                 completion:(void (^)(BOOL success,
                                      NSString* _Nullable localPath,
                                      NSError* _Nullable error))completion;

/**
 * Check if a cloud filter is downloaded
 *
 * @param filterId The filter ID to check
 * @return YES if downloaded, NO otherwise
 */
- (BOOL)isCloudFilterDownloaded:(NSString*)filterId;

/**
 * Get local path for a downloaded cloud filter
 *
 * @param filterId The filter ID
 * @return Local file path if downloaded, nil otherwise
 */
- (nullable NSString*)getCloudFilterLocalPath:(NSString*)filterId;

/**
 * Remove all applied filters
 */
- (void)removeAllFilters;

- (void)setFilter:(NSString*)filterPath
       completion:(nullable void (^)(BOOL success,
                                     NSError* _Nullable error))completion;

/**
 * Clear only the active color-filter package slot.
 * A coexisting AR effect or authored background package remains active.
 */
- (void)clearFilter;

- (void)setAREffect:(NSString*)effectPath
         completion:(nullable void (^)(BOOL success,
                                       NSError* _Nullable error))completion;
- (void)clearAREffect;

- (void)setBeautyEffect:(NosmaiBeautyEffectConfig*)config;
- (void)clearBeautyEffects;

- (void)setBackgroundSegmentation:(NosmaiBackgroundSegmentationConfig*)config;
- (void)clearBackgroundSegmentation;

/**
 * Remove a package by its typed NosmaiFilterInfo. Color filters, AR/beauty
 * effects, and authored background packages are removed from their independent
 * semantic slots. This does not treat a background package as a manual
 * background configuration. Symmetric with -applyEffectInfo:completion:.
 */
- (void)removeEffectInfo:(NosmaiFilterInfo*)filter;

- (NosmaiPipelineState*)currentPipelineState;

/**
 * The active color-filter slot as a typed NosmaiFilterInfo (resolved from the
 * local catalog), or nil if none.
 */
- (nullable NosmaiFilterInfo*)activeFilterInfo;

/**
 * The active AR slot (effect/beauty) as a typed NosmaiFilterInfo, or nil.
 * Both slots can be active together (coexistence).
 */
- (nullable NosmaiFilterInfo*)activeEffectInfo;

/**
 * Checks if the current license allows for built-in beauty effects.
 * This includes skin smoothing, face reshape, makeup, and other beauty filters.
 * @return YES if beauty effects are enabled, NO otherwise.
 */
- (BOOL)isBeautyEffectEnabled;

/**
 * Checks if the current license allows for using cloud filters.
 * Use this to control UI elements related to cloud filter functionality.
 * @return YES if cloud filters are enabled, NO otherwise.
 */
- (BOOL)isCloudFilterEnabled;

/**
 * Checks if the current license allows for advanced filters.
 * This is required for background segmentation functionality.
 * @return YES if advanced filters are enabled, NO otherwise.
 */
- (BOOL)isAdvancedFiltersEnabled;

#pragma mark - Built-in Filter Control (Internal)

- (void)applyRGBFilterWithRed:(float)redAdjustment
                        green:(float)greenAdjustment
                         blue:(float)blueAdjustment;

- (void)applyBrightnessFilter:(float)brightness;

- (void)applyContrastFilter:(float)contrast;

- (void)applyFaceSlimming:(float)level;

- (void)applyEyeEnlargement:(float)level;

- (void)applyMorphFaceSlim:(float)level;
- (void)applyMorphEyeSize:(float)level;
- (void)applyMorphNoseSlim:(float)level;
- (void)applyMorphEyebrowPosition:(float)level;  // -1.0 (lower) to +1.0 (raise)
- (void)applyMorphChinSize:(float)level;
- (void)applyMorphLipSize:(float)level;
- (void)applyMorphJawline:(float)level;

#pragma mark - Mesh-Warp Reshape (Android parity)

/**
 * Sets one mesh-warp reshape parameter. This is the SAME engine Android drives
 * (FaceMeshWarpFilter) with the SAME type ids, so a Flutter/RN bridge can send
 * one integer + one float to either platform.
 *
 * @param type One of NosmaiReshapeType (0-9). Unknown ids are ignored.
 * @param value SIGNED strength. 0 = neutral; negative is the opposite
 *        direction (e.g. brow < 0 lowers, jaw < 0 widens). Do NOT clamp callers
 *        to [0,1] — the filter clamps internally so the mesh cannot tear.
 *
 * The filter is created lazily on the first non-zero value and torn down again
 * once every reshape is back to ~0, so a user who never touches reshape pays
 * nothing.
 */
- (void)setReshapeType:(NosmaiReshapeType)type value:(float)value;

/// Current value of one reshape parameter (0 if the filter is not active).
- (float)reshapeValueForType:(NosmaiReshapeType)type;

/// YES if any reshape is non-zero (i.e. the warp filter is spliced in).
- (BOOL)hasActiveReshape;

/// Force-removes the mesh-warp filter and zeroes every reshape. Mirrors
/// Android's nativeClearReshapes — clearAllEffects must call this or an orphaned
/// warp filter stays in the render graph.
- (void)clearReshapes;

- (void)applyNoseSize:(float)level;

- (void)applySkinSmoothing:(float)level;
- (void)applySkinWhitening:(float)level;
- (void)applySharpening:(float)level;
- (void)applyEyeColorIntensity:(float)level;
- (void)setEyeColorWithRed:(float)red green:(float)green blue:(float)blue;
- (void)applyMakeupBlendLevel:(NSString*)filterName level:(float)level;
- (void)applyTeethWhitening:(float)intensity;

- (void)applyGrayscaleFilter;
- (void)applyHue:(float)hueAngle;
- (void)resetHSBFilter;
- (void)adjustHSBWithHue:(float)hue
              saturation:(float)saturation
              brightness:(float)brightness;

- (void)applyWhiteBalanceWithTemperature:(float)temperature tint:(float)tint;

- (void)removeAllBuiltInFilters;

- (void)removeBuiltInFilterByName:(NSString*)filterName;

/**
 * Checks if the built-in filter chain has any active filters.
 * @return YES if any built-in filter is active, NO otherwise.
 */
- (BOOL)hasActiveBuiltInFilters;

#pragma mark - Effect Parameter Control

/**
 * Get all available parameters for the currently loaded effect
 *
 * @return NSArray of NSDictionary objects containing parameter metadata
 *         Each dictionary contains: name, type, defaultValue, passId
 *         Returns nil if no effect is active
 */
- (nullable NSArray<NSDictionary*>*)getEffectParameters;

/**
 * Set a parameter value for the currently loaded effect
 *
 * @param parameterName The name of the parameter to set
 * @param value The float value to set
 * @return YES if successful, NO if parameter not found or effect not active
 */
- (BOOL)setEffectParameter:(NSString*)parameterName value:(float)value;

/**
 * Sets a STRING parameter value for the currently loaded effect.
 * This will not affect older filters.
 */
- (BOOL)setEffectParameter:(NSString*)parameterName
               stringValue:(NSString*)value;

/**
 * Get the current value of a parameter in the current effect
 *
 * @param parameterName The name of the parameter to query
 * @return The current parameter value, or 0.0 if not found
 */
- (float)getEffectParameterValue:(NSString*)parameterName;

#pragma mark - Local Filter Discovery

/**
 * Get ALL local filters organized by type — the single grouped accessor.
 * Scans complete three-file entries in the "nosmai_filters" directory:
 * <name>.nosmai, <name>_manifest.json, and <name>_preview.png. Discovery reads
 * only external metadata and never decrypts a .nosmai package.
 * Keys: filter / effect / beauty_effect / background.
 *
 * @return A dictionary with filterType as keys and arrays of filters as values.
 */
- (NSDictionary<NSString*, NSArray<NSDictionary*>*>*)getAllFilters;

/**
 * All local filters as typed NosmaiFilterInfo objects (recommended). No magic
 * string keys — each item exposes name/type/path/preview via typed getters.
 * The dictionary getAllFilters/getLocal* methods stay for Flutter/RN bridges;
 * each NosmaiFilterInfo can reproduce its map via -dictionaryRepresentation.
 * @return NSArray of NosmaiFilterInfo (all local filters, every type).
 */
- (NSArray<NosmaiFilterInfo*>*)getFilters;

/**
 * Local filters of a single NosmaiFilterType only, as typed NosmaiFilterInfo.
 * @return NSArray of NosmaiFilterInfo whose .type matches.
 */
- (NSArray<NosmaiFilterInfo*>*)getFiltersOfType:(NosmaiFilterType)type;

/**
 * Development-only asynchronous discovery of every bundled .nosmai package.
 * Packages without external manifest/preview companions are still returned.
 * Missing metadata may require package decryption, so completion is always
 * delivered asynchronously on the main queue.
 */
- (void)getDebugFiltersWithCompletion:
    (void (^)(NSArray<NosmaiFilterInfo*>* filters,
              NSError* _Nullable error))completion;

/**
 * Development-only discovery filtered to one NosmaiFilterType.
 */
- (void)getDebugFiltersOfType:(NosmaiFilterType)type
                   completion:
                       (void (^)(NSArray<NosmaiFilterInfo*>* filters,
                                 NSError* _Nullable error))completion;

/**
 * Get local filters of type "filter" only.
 * @return NSArray of filter dictionaries with filterType "filter"
 */
- (NSArray<NSDictionary*>*)getLocalFilters;

/**
 * Get local filters of type "effect" only.
 * @return NSArray of filter dictionaries with filterType "effect"
 */
- (NSArray<NSDictionary*>*)getLocalEffects;

/**
 * Get local filters of type "background" only.
 * @return NSArray of filter dictionaries with filterType "background"
 */
- (NSArray<NSDictionary*>*)getLocalBackgrounds;

/**
 * Get local filters of type "beautyEffect" only.
 * @return NSArray of filter dictionaries with filterType "beautyEffect"
 */
- (NSArray<NSDictionary*>*)getLocalBeautyEffects;

/**
 * Fetch cloud filters asynchronously
 * This method triggers a background network request to get available cloud
 * filters Once complete, it calls the delegate method nosmaiDidUpdateFilters:
 * with the merged and organized list of all filters
 */
- (void)fetchCloudFilters;

/**
 * Load preview image for a specific filter
 *
 * Generates or loads a cached preview image that demonstrates the filter's
 * effect. Useful for displaying filter thumbnails in UI before applying.
 *
 * @param filterPath Path to the .nosmai filter file
 * @return Preview image showing filter effect, nil if loading fails
 */
- (UIImage*)loadPreviewImageForFilter:(NSString*)filterPath;

#pragma mark - Camera Control

/**
 * Switch between front and back camera
 *
 * @return YES if successful, NO otherwise
 */
- (BOOL)switchCamera;

/**
 * Set corner radius for rounded preview
 *
 * Apply GPU-accelerated rounded corners to the camera preview.
 * This uses fragment shader for smooth, anti-aliased edges.
 *
 * @param radius Corner radius in pixels
 */
- (void)setPreviewCornerRadius:(CGFloat)radius;

/**
 * Set callback for receiving raw CVPixelBuffer frames
 *
 * Provides access to processed video frames as CVPixelBufferRef objects.
 * Useful for custom processing, analysis, or external rendering.
 * Called on background thread - dispatch to main queue if needed for UI
 * updates.
 *
 * @param callback Block that receives pixel buffer and timestamp
 *                 - pixelBuffer: Processed video frame with applied effects
 *                 - timestamp: Frame timestamp in seconds
 */
- (void)setCVPixelBufferCallback:
    (nullable void (^)(CVPixelBufferRef pixelBuffer, double timestamp))callback;

#pragma mark - Cleanup

/**
 * Release all resources (call when done using SDK)
 */
- (void)cleanup;

#pragma mark - Developer Testing

/**
 * Enable a developer-only full-face texture overlay for alignment testing.
 *
 * @param enabled YES to enable the overlay, NO to disable it.
 * @param texturePath Absolute path to the PNG texture to wrap on the face.
 *        Pass nil to keep the previously loaded texture.
 * @param alpha Opacity multiplier for the texture in range [0, 1].
 */
- (void)setDevelopBeautyFaceMaskEnabled:(BOOL)enabled
                            texturePath:(nullable NSString*)texturePath
                                  alpha:(CGFloat)alpha;

#pragma mark - Memory Management

/**
 * Force comprehensive memory cleanup
 * This method aggressively clears all caches and releases unused resources
 * Call this when experiencing memory pressure or after heavy filter usage
 */
- (void)forceMemoryCleanup;

/**
 * Clear all filter-related caches
 * This includes preview images, decrypted data, and filter chain caches
 */
- (void)clearFiltersCache;

/**
 * Force filter chain rebuild
 * This ensures filters are properly applied and visible
 */
- (void)forceFilterChainRebuild;

/**
 * Get current cache size in bytes
 * @return Total size of cached decrypted filter data
 */
- (size_t)getCacheSize;

/**
 * Get number of cached filters
 * @return Number of filters currently cached in memory
 */
- (size_t)getCacheCount;

/**
 * Set maximum cache size (default: 50MB)
 * When cache exceeds this size, automatic cleanup will remove oldest entries
 * @param maxSizeBytes Maximum cache size in bytes
 */
- (void)setMaxCacheSize:(size_t)maxSizeBytes;

/**
 * Enable/disable automatic cache cleanup (default: enabled)
 * @param enabled Whether to automatically cleanup cache when limit is reached
 */
- (void)enableAutomaticCacheCleanup:(BOOL)enabled;

/**
 * Force cache cleanup using LRU strategy
 * Removes least recently used filter cache entries until under size limit
 */
- (void)forceCacheCleanup;

/**
 * Clear cache entry for specific filter
 * @param filterName Name of the filter to remove from cache
 * @return YES if entry was found and removed
 */
- (BOOL)clearCacheEntryForFilter:(NSString*)filterName;

#pragma mark - Filter Information Utilities

// Deprecated - Use getLocalFilters instead
// /**
//  * Get filter information from .nosmai file
//  * Extracts filter metadata from manifest including type, name, displayName,
//  and
//  * preview
//  * @param filePath Path to .nosmai filter file
//  * @return Dictionary containing filter info: type, name, displayName,
//  preview
//  * (nil if file invalid)
//  */
// - (nullable NSDictionary*)getFilterInfoFromPath:(NSString*)filePath;

@end

NS_ASSUME_NONNULL_END

#endif /* NOSMAI_SDK_H */

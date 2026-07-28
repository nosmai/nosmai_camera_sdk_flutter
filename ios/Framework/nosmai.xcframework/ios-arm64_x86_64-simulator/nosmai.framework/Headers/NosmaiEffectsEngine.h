/*
 * NosmaiEffectsEngine.h
 * Nosmai SDK Effects Management Interface
 *
 * Created by Nosmai SDK Team
 * Copyright © 2024 Nosmai. All rights reserved.
 */

#ifndef NOSMAI_EFFECTS_ENGINE_H
#define NOSMAI_EFFECTS_ENGINE_H

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "NosmaiTypes.h"
#import "NosmaiSDK.h"  // For NosmaiPipelineState, Background/Beauty configs

@class NosmaiCloudFilterRequestOptions;
@class NosmaiCloudFilterPaginationInfo;

// Forward declare beauty enums from NosmaiSDKBeauty.h
typedef NS_ENUM(NSInteger, NosmaiLipstickStyle);
typedef NS_ENUM(NSInteger, NosmaiEyeshadowStyle);
typedef NS_ENUM(NSInteger, NosmaiBlusherStyle);
typedef NS_ENUM(NSInteger, NosmaiEyelashStyle);
typedef NS_ENUM(NSInteger, NosmaiEyebrowStyle);

@class NosmaiMakeupColor;

NS_ASSUME_NONNULL_BEGIN

/**
 * NosmaiEffectsEngine - Professional Effects and Filters Management
 *
 * This class provides a clean interface for applying and managing various
 * visual effects, filters, and enhancements.
 */
@interface NosmaiEffectsEngine : NSObject

#pragma mark - Properties

/**
 * Effects delegate for state changes and events
 */
@property(nonatomic, weak, nullable) id<NosmaiEffectsDelegate> delegate;

/**
 * Currently loaded Nosmai filter path
 */
@property(nonatomic, readonly, nullable) NSString* activeNosmaiFilterPath;

/**
 * Indicates if any effects are currently active
 */
@property(nonatomic, readonly) BOOL hasActiveEffects;

/**
 * Checks if the current SDK license permits the use of beauty features.
 * Use this to enable or disable UI elements related to beauty effects.
 *
 * @return YES if beauty features are licensed and available, NO otherwise.
 */
- (BOOL)isBeautyEffectEnabled;

/**
 * Checks if the current SDK license permits fetching and using cloud filters.
 *
 * @return YES if cloud filters are licensed and available, NO otherwise.
 */
- (BOOL)isCloudFilterEnabled;

/**
 * Checks if the current SDK license permits advanced filters.
 * This is required for background segmentation functionality.
 *
 * @return YES if advanced filters are licensed and available, NO otherwise.
 */
- (BOOL)isAdvancedFiltersEnabled;

#pragma mark - Initialization

/**
 * Initialize effects engine with internal SDK instance
 *
 * @param internalSDK The internal NosmaiSDK instance
 * @return Initialized effects engine instance
 */
- (instancetype)initWithInternalSDK:(NosmaiSDK*)internalSDK
    NS_DESIGNATED_INITIALIZER;

/**
 * Unavailable. Use initWithInternalSDK: instead.
 */
- (instancetype)init NS_UNAVAILABLE;

#pragma mark - Effect Loading

/**
 * Apply a Nosmai AR effect from .nosmai file
 * This will clear any active beauty effects and background segmentation (unless the effect allows it)
 *
 * @param effectPath Path to .nosmai AR effect file
 * @param completion Completion handler with success status and error
 */
- (void)applyEffect:(NSString*)effectPath
         completion:(nullable NosmaiEffectLoadCompletion)completion;

/**
 * Apply a regular filter (.nosmai file)
 * Regular filters do NOT clear AR effects or beauty effects
 *
 * @param filterPath Path to .nosmai filter file
 * @param completion Completion handler with success status and error
 */
- (void)applyFilter:(NSString*)filterPath
         completion:(nullable NosmaiEffectLoadCompletion)completion;

/**
 * Clear the currently active AR effect
 * This does NOT affect regular filters, beauty effects, or background segmentation
 */
- (void)clearAREffect;

/**
 * Clear the currently active regular filter
 * This does NOT affect AR effects, beauty effects, or background segmentation
 */
- (void)clearFilter;

/**
 * DEPRECATED: Use clearFilter instead
 * Unload current Nosmai filter
 */
- (void)unloadNosmaiFilter DEPRECATED_MSG_ATTRIBUTE("Use clearFilter instead");

/**
 * Get available parameters for current effect
 *
 * @return Array of parameter dictionaries, nil if no effect active
 */
- (nullable NSArray<NSDictionary*>*)getEffectParameters;

/**
 * Set effect parameter
 *
 * @param parameterName Parameter name
 * @param value Parameter value
 * @return YES if successful
 */
- (BOOL)setEffectParameter:(NSString*)parameterName value:(float)value;

/**
 * Get effect parameter value
 *
 * @param parameterName Parameter name
 * @return Current value, or 0 if not found
 */
- (float)getEffectParameterValue:(NSString*)parameterName;

#pragma mark - Cloud Filters

/**
 * Get available cloud filters
 *
 * @param completion Completion handler with filters array and error
 */
- (void)getCloudFilters:(void (^)(NSArray<NSDictionary*>* _Nullable filters,
                                  NSError* _Nullable error))completion;

/**
 * Get cloud filters with pagination/filter options.
 */
- (void)getCloudFiltersWithOptions:(nullable NosmaiCloudFilterRequestOptions*)options
                        completion:(void (^)(NSArray<NSDictionary*>* _Nullable filters,
                                             NosmaiCloudFilterPaginationInfo* _Nullable pagination,
                                             NSError* _Nullable error))completion;

/**
 * Download cloud filter
 *
 * @param filterId Filter identifier
 * @param progress Progress callback (0.0 to 1.0)
 * @param completion Download completion handler
 */
- (void)downloadCloudFilter:(NSString*)filterId
                   progress:(nullable NosmaiDownloadProgress)progress
                 completion:(NosmaiDownloadCompletion)completion;

/**
 * Apply downloaded cloud filter
 *
 * @param filterId Filter identifier
 * @param completion Completion handler for the final asynchronous apply result
 */
- (void)applyCloudFilter:(NSString*)filterId
              completion:(nullable NosmaiEffectLoadCompletion)completion;

/**
 * Queue a downloaded cloud filter for application.
 *
 * This source-compatible convenience uses the same asynchronous, type-aware
 * pipeline as applyEffect:completion:. A YES result means that a valid
 * downloaded path was resolved and the apply was queued; it does not represent
 * the final render result. Prefer applyCloudFilter:completion: when the result
 * is required.
 *
 * @param filterId Filter identifier
 * @return YES if the apply was queued, NO if no downloaded package was found
 */
- (BOOL)applyCloudFilter:(NSString*)filterId;

/**
 * Check if cloud filter is downloaded
 *
 * @param filterId Filter identifier
 * @return YES if downloaded
 */
- (BOOL)isCloudFilterDownloaded:(NSString*)filterId;

/**
 * Get local path for downloaded cloud filter
 *
 * @param filterId Filter identifier
 * @return Local file path, nil if not downloaded
 */
- (nullable NSString*)getCloudFilterLocalPath:(NSString*)filterId;

/**
 * Remove downloaded cloud filter
 *
 * @param filterId Filter identifier
 * @return YES if successful
 */
- (BOOL)removeCloudFilter:(NSString*)filterId;

#pragma mark - Built-in Filters

/**
 * Applies a real-time RGB color adjustment.
 * This filter can be layered on top of other built-in filters.
 *
 * @param redAdjustment Value for red channel (1.0 is no change).
 * @param greenAdjustment Value for green channel (1.0 is no change).
 * @param blueAdjustment Value for blue channel (1.0 is no change).
 */
- (void)applyRGBFilterWithRed:(float)redAdjustment
                        green:(float)greenAdjustment
                         blue:(float)blueAdjustment;

/**
 * Adjusts the brightness of the image.
 *
 * @param brightness The brightness adjustment. -1.0 to 1.0, with 0.0 being no
 * change.
 */
- (void)applyBrightnessFilter:(float)brightness;

/**
 * Adjusts the contrast of the image.
 * This can be layered with other built-in filters.
 *
 * @param contrast The contrast level. Ranges from 0.0 to 4.0, with 1.0 being
 * normal.
 */
- (void)applyContrastFilter:(float)contrast;

/**
 * Adjusts the slimming effect on the face.
 * Requires face detection to be active.
 *
 * @param level The intensity of the face slimming effect. Ranges from 0.0 (no
 * effect) to 1.0 (max effect).
 */
- (void)applyFaceSlimming:(float)level;

/**
 * Adjusts the enlargement effect on the eyes.
 * Requires face detection to be active.
 *
 * @param level The intensity of the eye enlargement effect. Ranges from 0.0 (no
 * effect) to 1.0 (max effect).
 */
- (void)applyEyeEnlargement:(float)level;

- (void)applyMorphFaceSlim:(float)level;
- (void)applyMorphEyeSize:(float)level;
- (void)applyMorphNoseSlim:(float)level;
- (void)applyMorphChinSize:(float)level;
- (void)applyMorphLipSize:(float)level;
- (void)applyMorphJawline:(float)level;

/**
 * Unified mesh-warp reshape — the SAME engine and the SAME 0-9 type ids Android
 * drives (see NosmaiReshapeType in NosmaiSDK.h). Prefer this over the narrow
 * applyMorph*: calls above, which only cover a subset.
 *
 * @param type One of NosmaiReshapeType. Unknown ids are ignored.
 * @param value SIGNED strength; 0 = neutral. Negative is the opposite direction
 *        (brow lower, jaw wider, mouth narrower). DO NOT clamp to [0,1].
 */
- (void)setReshapeType:(NosmaiReshapeType)type value:(float)value;

/// Current value of one reshape parameter (0 if reshape is inactive).
- (float)reshapeValueForType:(NosmaiReshapeType)type;

/// YES if any reshape is non-zero.
- (BOOL)hasActiveReshape;

/// Zero every reshape and remove the warp filter from the render chain.
- (void)clearReshapes;

/**
 * Adjusts the nose size.
 * Requires face detection to be active.
 *
 * @param level The nose size adjustment. Ranges from 0.0 to 100.0, with 50.0
 * being normal size.
 */
- (void)applyNoseSize:(float)level;

/**
 * Adjusts the skin smoothing (blur) level.
 *
 * @param level The intensity of the skin smoothing. Ranges from 0.0 (no effect)
 * to 1.0 (max effect).
 */
- (void)applySkinSmoothing:(float)level;

/**
 * Adjusts the skin whitening level.
 *
 * @param level The intensity of the skin whitening. Ranges from 0.0 (no effect)
 * to 1.0 (max effect).
 */
- (void)applySkinWhitening:(float)level;

/**
 * Adjusts the sharpening level of the image.
 *
 * @param level The intensity of the sharpening. Ranges from 0.0 (no effect)
 * to 1.0 (max effect).
 */
- (void)applySharpening:(float)level;

/** Applies or removes the eye coloring effect. Intensity range [0,1]. */
- (void)applyEyeColorIntensity:(float)level;

/** Sets the target eye color (RGB 0-1) for the eye coloring effect. */
- (void)setEyeColorWithRed:(float)red green:(float)green blue:(float)blue;

/**
 * Adjusts the blend level for makeup filters like lipstick or blusher.
 *
 * @param filterName The name of the makeup filter (e.g., "LipstickFilter",
 * "BlusherFilter").
 * @param level The blend intensity. Ranges from 0.0 (transparent) to 1.0
 * (opaque).
 */
- (void)applyMakeupBlendLevel:(NSString*)filterName level:(float)level;

/**
 * Applies teeth whitening effect using MediaPipe inner lip landmarks.
 *
 * @param intensity The whitening intensity. Ranges from 0.0 (no effect) to 1.0
 * (full whitening). Recommended: 0.5 - 0.7 for natural look.
 */
- (void)applyTeethWhitening:(float)intensity;

/**
 * Applies a grayscale (black and white) effect.
 */
- (void)applyGrayscaleFilter;

/**
 * Rotates the hue of the image.
 *
 * @param hueAngle The angle of hue rotation in degrees, from 0 to 360.
 */
- (void)applyHue:(float)hueAngle;

/**
 * Adjusts the color temperature and tint of the image.
 *
 * @param temperature The color temperature. 4000 is cool, 6500 is normal.
 * @param tint The tint adjustment.
 */
- (void)applyWhiteBalanceWithTemperature:(float)temperature tint:(float)tint;

/**
 * Resets the HSB filter to its default state.
 */
- (void)resetHSBFilter;

/**
 * Adjusts the hue, saturation, and brightness using a single powerful filter.
 * Note: These adjustments are additive. Use resetHSBFilter to start fresh.
 *
 * @param hue The hue rotation in degrees [-360, 360].
 * @param saturation The saturation level [0.0, 2.0]. 1.0 is normal.
 * @param brightness The brightness level [0.0, 2.0]. 1.0 is normal.
 */
- (void)adjustHSBWithHue:(float)hue
              saturation:(float)saturation
              brightness:(float)brightness;

- (void)removeBuiltInFilters;

/**
 * Removes a single built-in filter from the active chain by its class name.
 *
 * @param filterName The class name of the filter to remove (e.g., "RGBFilter",
 * "ToonFilter").
 */
- (void)removeBuiltInFilterByName:(NSString*)filterName;

#pragma mark - Effect Management

/**
 * Get list of all active effects
 *
 * @return Dictionary with effect types and their values
 */
- (NSDictionary<NSString*, id>*)getActiveEffects;

/**
 * Save current effect configuration
 *
 * @return Configuration dictionary that can be restored later
 */
- (NSDictionary<NSString*, id>*)saveEffectConfiguration;

/**
 * Restore effect configuration
 *
 * @param configuration Previously saved configuration
 * @param completion Completion handler
 */
- (void)restoreEffectConfiguration:(NSDictionary<NSString*, id>*)configuration
                        completion:(nullable void (^)(BOOL success,
                                                      NSError* _Nullable error))
                                       completion;

#pragma mark - State Tracking

/**
 * Get current pipeline state with all active filters/effects/beauty/background
 *
 * @return NosmaiPipelineState object with current state snapshot
 */
- (NosmaiPipelineState*)currentPipelineState;

/**
 * Current AR effect path (nil if none)
 */
@property(nonatomic, readonly, nullable) NSString* activeAREffectPath;

/**
 * Current regular filter path (nil if none)
 */
@property(nonatomic, readonly, nullable) NSString* activeFilterPath;

/**
 * Check if background segmentation is active
 */
@property(nonatomic, readonly) BOOL isBackgroundSegmentationActive;

/**
 * Check if any beauty effects are active (makeup, morphing, or eye color)
 */
@property(nonatomic, readonly) BOOL hasAnyBeautyEffect;

/**
 * Check if any makeup is currently applied
 */
@property(nonatomic, readonly) BOOL hasAnyMakeup;

#pragma mark - Background Segmentation

/**
 * Apply background segmentation effect
 *
 * @param config Background configuration (mode, blur, color, image, video)
 */
- (void)setBackgroundSegmentation:(NosmaiBackgroundSegmentationConfig*)config;

#pragma mark - NEW Beauty API - Makeup

// Lipstick
- (void)applyLipstickWithStyle:(NosmaiLipstickStyle)style colorIndex:(NSInteger)colorIndex;
- (void)setLipstickIntensity:(float)intensity;
- (void)removeLipstick;
@property (nonatomic, readonly) BOOL hasLipstick;
@property (nonatomic, readonly, nullable) NSArray<NosmaiMakeupColor *> *lipstickColors;

// Eyeshadow
- (void)applyEyeshadowWithStyle:(NosmaiEyeshadowStyle)style colorIndex:(NSInteger)colorIndex;
- (void)setEyeshadowIntensity:(float)intensity;
- (void)removeEyeshadow;
@property (nonatomic, readonly) BOOL hasEyeshadow;
@property (nonatomic, readonly, nullable) NSArray<NosmaiMakeupColor *> *eyeshadowColors;

// Blusher
- (void)applyBlusherWithStyle:(NosmaiBlusherStyle)style colorIndex:(NSInteger)colorIndex;
- (void)setBlusherIntensity:(float)intensity;
- (void)removeBlusher;
@property (nonatomic, readonly) BOOL hasBlusher;
@property (nonatomic, readonly, nullable) NSArray<NosmaiMakeupColor *> *blusherColors;

// Eyelash
- (void)applyEyelashWithStyle:(NosmaiEyelashStyle)style;
- (void)setEyelashIntensity:(float)intensity;
- (void)removeEyelash;
@property (nonatomic, readonly) BOOL hasEyelash;

// Eyebrow
- (void)applyEyebrowWithStyle:(NosmaiEyebrowStyle)style colorIndex:(NSInteger)colorIndex;
- (void)setEyebrowIntensity:(float)intensity;
- (void)removeEyebrow;
@property (nonatomic, readonly) BOOL hasEyebrow;
@property (nonatomic, readonly, nullable) NSArray<NosmaiMakeupColor *> *eyebrowColors;

// Makeup utility
- (void)removeAllMakeup;
@property (nonatomic, readonly) NSInteger activeMakeupCount;

#pragma mark - NEW Beauty API - Face Morphing

- (void)setFaceSlimLevel:(float)level;
- (void)setEyeSizeLevel:(float)level;
- (void)setNoseSlimLevel:(float)level;
- (void)setEyebrowPositionLevel:(float)level;
- (void)setChinSizeLevel:(float)level;
- (void)setLipSizeLevel:(float)level;
- (void)setJawlineLevel:(float)level;
- (void)removeAllMorphing;
@property (nonatomic, readonly) BOOL hasAnyMorphing;

#pragma mark - NEW Beauty API - Eye Coloring

- (void)setEyeColorR:(float)r g:(float)g b:(float)b;
- (void)setEyeColorIntensity:(float)intensity;
- (void)removeEyeColoring;
@property (nonatomic, readonly) BOOL hasEyeColoring;

#pragma mark - Comprehensive Clearing Methods

/**
 * Clear EVERYTHING - all filters, AR effects, beauty effects, and background segmentation
 * This is the nuclear option that resets the entire pipeline to default state
 *
 * Use this when you want to completely reset the visual pipeline
 */
- (void)clearAll;

/**
 * Clear all beauty-related effects only
 * - Removes all makeup (lipstick, eyeshadow, blusher, eyelash, eyebrow)
 * - Resets all face morphing (face slim, eye size, nose, chin, jaw, lips)
 * - Removes eye coloring
 *
 * This does NOT affect AR effects, regular filters, or background segmentation
 */
- (void)removeAllBeautyEffects;

/**
 * Clear background segmentation only
 * This disables background blur/replacement and stops the segmentation pipeline
 *
 * This does NOT affect AR effects, regular filters, or beauty effects
 */
- (void)clearBackgroundSegmentation;

/**
 * Clear all AR effects and regular filters
 * This does NOT clear beauty effects or background segmentation
 */
- (void)removeAllEffects;

#pragma mark - Utility

/**
 * Reset all effects to default values
 * This resets parameters but does not remove effects
 */
- (void)resetToDefaults;

/**
 * Enable or disable all effects temporarily
 * This is a temporary toggle - effects remain loaded but are bypassed
 *
 * @param enabled YES to enable effects, NO to bypass them
 */
- (void)setEffectsEnabled:(BOOL)enabled;

/**
 * Check if effects are currently enabled
 *
 * @return YES if effects are enabled and being applied
 */
- (BOOL)areEffectsEnabled;

@end

NS_ASSUME_NONNULL_END

#endif /* NOSMAI_EFFECTS_ENGINE_H */

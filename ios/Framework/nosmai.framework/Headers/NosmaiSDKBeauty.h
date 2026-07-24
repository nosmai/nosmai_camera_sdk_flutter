/*
 * NosmaiSDKBeauty.h
 * NOSMAI SDK - Beauty & Makeup Module
 *
 * Created by NOSMAI, LLC on 2025/1/16.
 * https://nosmai.com
 * Copyright © 2025 NOSMAI. All rights reserved.
 *
 * Easy-to-use makeup API for applying lipstick, eyeshadow,
 * blusher, eyelash, and eyebrow effects.
 */

#import "NosmaiSDK.h"

NS_ASSUME_NONNULL_BEGIN

#pragma mark - Makeup Style Enums

/// Lipstick texture styles
typedef NS_ENUM(NSInteger, NosmaiLipstickStyle) {
    NosmaiLipstickStyleClassic = 0,  ///< Classic finish lipstick
    NosmaiLipstickStyleMatte,        ///< Matte finish lipstick
    NosmaiLipstickStyleNatural       ///< Natural/subtle lipstick
};

/// Eyeshadow texture styles
typedef NS_ENUM(NSInteger, NosmaiEyeshadowStyle) {
    NosmaiEyeshadowStyleSmokey = 0,  ///< Smokey eye effect
    NosmaiEyeshadowStyleShimmer,     ///< Shimmery/sparkly effect
    NosmaiEyeshadowStyleNatural      ///< Natural/subtle effect
};

/// Blusher texture styles
typedef NS_ENUM(NSInteger, NosmaiBlusherStyle) {
    NosmaiBlusherStyleRound = 0,     ///< Round cheek blush (Orange)
    NosmaiBlusherStyleContour,       ///< Contoured cheek blush (Red)
    NosmaiBlusherStyleNatural        ///< Natural soft blush (Pink)
};

/// Eyelash texture styles
typedef NS_ENUM(NSInteger, NosmaiEyelashStyle) {
    NosmaiEyelashStyleNatural = 0,   ///< Natural looking lashes
    NosmaiEyelashStyleDramatic,      ///< Bold/dramatic lashes
    NosmaiEyelashStyleWispy          ///< Wispy/feathery lashes
};

/// Eyebrow texture styles
typedef NS_ENUM(NSInteger, NosmaiEyebrowStyle) {
    NosmaiEyebrowStyleNatural = 0,   ///< Natural brow shape
    NosmaiEyebrowStyleBold,          ///< Bold/thick brow shape
    NosmaiEyebrowStyleArched         ///< Arched brow shape
};

#pragma mark - Makeup Color

/// Represents a makeup color with RGBA values
@interface NosmaiMakeupColor : NSObject

@property (nonatomic, readonly) NSString *name;  ///< Color name (e.g., "Red", "Pink")
@property (nonatomic, readonly) float r;         ///< Red component (0.0 - 1.0)
@property (nonatomic, readonly) float g;         ///< Green component (0.0 - 1.0)
@property (nonatomic, readonly) float b;         ///< Blue component (0.0 - 1.0)
@property (nonatomic, readonly) float a;         ///< Alpha component (0.0 - 1.0)

/// Get UIColor representation
@property (nonatomic, readonly) UIColor *uiColor;

@end

#pragma mark - NosmaiSDK Beauty Category

@interface NosmaiSDK (Beauty)

// =============================================================================
// MARK: - Lipstick
// =============================================================================

/// Apply lipstick with predefined style and color
/// @param style Lipstick texture style (Matte, Glossy, Natural)
/// @param colorIndex Index from available lipstick colors (use lipstickColors to get list)
- (void)applyLipstickWithStyle:(NosmaiLipstickStyle)style
                    colorIndex:(NSInteger)colorIndex;

/// Apply lipstick with custom RGB color
/// @param style Lipstick texture style
/// @param r Red component (0.0 - 1.0)
/// @param g Green component (0.0 - 1.0)
/// @param b Blue component (0.0 - 1.0)
- (void)applyLipstickWithStyle:(NosmaiLipstickStyle)style
                             r:(float)r g:(float)g b:(float)b;

/// Adjust lipstick intensity/opacity
/// @param intensity Value from 0.0 (invisible) to 1.0 (full)
- (void)setLipstickIntensity:(float)intensity;

/// Remove lipstick effect
- (void)removeLipstick;

/// Check if lipstick is currently applied
@property (nonatomic, readonly) BOOL hasLipstick;

/// Get available lipstick colors
@property (nonatomic, readonly) NSArray<NosmaiMakeupColor *> *lipstickColors;

// =============================================================================
// MARK: - Eyeshadow
// =============================================================================

/// Apply eyeshadow with predefined style and color
- (void)applyEyeshadowWithStyle:(NosmaiEyeshadowStyle)style
                     colorIndex:(NSInteger)colorIndex;

/// Apply eyeshadow with custom RGB color
- (void)applyEyeshadowWithStyle:(NosmaiEyeshadowStyle)style
                              r:(float)r g:(float)g b:(float)b;

/// Adjust eyeshadow intensity
- (void)setEyeshadowIntensity:(float)intensity;

/// Remove eyeshadow effect
- (void)removeEyeshadow;

/// Check if eyeshadow is currently applied
@property (nonatomic, readonly) BOOL hasEyeshadow;

/// Get available eyeshadow colors
@property (nonatomic, readonly) NSArray<NosmaiMakeupColor *> *eyeshadowColors;

// =============================================================================
// MARK: - Blusher
// =============================================================================

/// Apply blusher with predefined style and color
- (void)applyBlusherWithStyle:(NosmaiBlusherStyle)style
                   colorIndex:(NSInteger)colorIndex;

/// Apply blusher with custom RGB color
- (void)applyBlusherWithStyle:(NosmaiBlusherStyle)style
                            r:(float)r g:(float)g b:(float)b;

/// Adjust blusher intensity
- (void)setBlusherIntensity:(float)intensity;

/// Remove blusher effect
- (void)removeBlusher;

/// Check if blusher is currently applied
@property (nonatomic, readonly) BOOL hasBlusher;

/// Get available blusher colors
@property (nonatomic, readonly) NSArray<NosmaiMakeupColor *> *blusherColors;

// =============================================================================
// MARK: - Eyelash
// =============================================================================

/// Apply eyelash effect
/// @param style Eyelash style (Natural or Dramatic)
- (void)applyEyelashWithStyle:(NosmaiEyelashStyle)style;

/// Adjust eyelash intensity
- (void)setEyelashIntensity:(float)intensity;

/// Remove eyelash effect
- (void)removeEyelash;

/// Check if eyelash is currently applied
@property (nonatomic, readonly) BOOL hasEyelash;

// =============================================================================
// MARK: - Eyebrow
// =============================================================================

/// Apply eyebrow with predefined style and color
- (void)applyEyebrowWithStyle:(NosmaiEyebrowStyle)style
                   colorIndex:(NSInteger)colorIndex;

/// Apply eyebrow with custom RGB color
- (void)applyEyebrowWithStyle:(NosmaiEyebrowStyle)style
                            r:(float)r g:(float)g b:(float)b;

/// Adjust eyebrow intensity
- (void)setEyebrowIntensity:(float)intensity;

/// Remove eyebrow effect
- (void)removeEyebrow;

/// Check if eyebrow is currently applied
@property (nonatomic, readonly) BOOL hasEyebrow;

/// Get available eyebrow colors
@property (nonatomic, readonly) NSArray<NosmaiMakeupColor *> *eyebrowColors;

// =============================================================================
// MARK: - Face Morphing
// =============================================================================

/// Adjust face slimming effect
/// @param level Slimming intensity from 0.0 (none) to 1.0 (maximum)
- (void)setFaceSlimLevel:(float)level;

/// Adjust eye size
/// @param level Eye enlargement from 0.0 (normal) to 1.0 (maximum)
- (void)setEyeSizeLevel:(float)level;

/// Adjust nose slimming
/// @param level Nose slimming from 0.0 (none) to 1.0 (maximum)
- (void)setNoseSlimLevel:(float)level;

/// Adjust eyebrow position
/// @param level Position adjustment from -1.0 (down) to 1.0 (up)
- (void)setEyebrowPositionLevel:(float)level;

/// Adjust chin size
/// @param level Chin adjustment from -1.0 (smaller) to 1.0 (larger)
- (void)setChinSizeLevel:(float)level;

/// Adjust lip size
/// @param level Lip enlargement from 0.0 (normal) to 1.0 (maximum)
- (void)setLipSizeLevel:(float)level;

/// Adjust jawline definition
/// @param level Jawline sharpness from 0.0 (none) to 1.0 (maximum)
- (void)setJawlineLevel:(float)level;

/// Remove all face morphing effects
- (void)removeAllMorphing;

/// Check if any face morphing is active
@property (nonatomic, readonly) BOOL hasAnyMorphing;

// =============================================================================
// MARK: - Eye Coloring
// =============================================================================

/// Set eye color with RGB values
/// @param r Red component (0.0 - 1.0)
/// @param g Green component (0.0 - 1.0)
/// @param b Blue component (0.0 - 1.0)
- (void)setEyeColorR:(float)r g:(float)g b:(float)b;

/// Set eye color intensity
/// @param intensity Color intensity from 0.0 (none) to 1.0 (full)
- (void)setEyeColorIntensity:(float)intensity;

/// Remove eye coloring effect
- (void)removeEyeColoring;

/// Check if eye coloring is active
@property (nonatomic, readonly) BOOL hasEyeColoring;

// =============================================================================
// MARK: - Utility
// =============================================================================

/// Remove all makeup effects at once
- (void)removeAllMakeup;

/// Remove all beauty effects (makeup + morphing + eye color)
- (void)removeAllBeautyEffects;

/// Check if any makeup is currently applied
@property (nonatomic, readonly) BOOL hasAnyMakeup;

/// Check if any beauty effect is active (makeup, morphing, or eye color)
@property (nonatomic, readonly) BOOL hasAnyBeautyEffect;

/// Get count of active makeup layers
@property (nonatomic, readonly) NSInteger activeMakeupCount;

@end

NS_ASSUME_NONNULL_END

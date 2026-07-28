#import <Flutter/Flutter.h>
#import <AVFoundation/AVFoundation.h>

@interface NosmaiFlutterPlugin : NSObject<FlutterPlugin>

// ✅ NEW: External CVPixelBuffer processing with manual flip control
// This method provides explicit control over horizontal flipping for correct mirror behavior
//
// @param pixelBuffer The CVPixelBuffer to process (modified in-place)
// @param shouldFlip YES to flip horizontally BEFORE Nosmai processing (for front camera un-mirroring)
//                   NO to keep original orientation (for back camera)
//
// Processing flow:
// 1. If shouldFlip=YES: Manually flip buffer horizontally (GPU-accelerated)
// 2. Process through Nosmai SDK with filters (always with mirror:NO)
// 3. Copy result back to original buffer
//
// Result:
// - Front camera (shouldFlip=YES): Remote users see correct orientation, local preview mirrored by Agora
// - Back camera (shouldFlip=NO): Everyone sees correct orientation
+ (BOOL)processExternalPixelBuffer:(CVPixelBufferRef)pixelBuffer shouldFlip:(BOOL)shouldFlip;

// Backward compatible method (redirects to shouldFlip version)
+ (BOOL)processExternalPixelBuffer:(CVPixelBufferRef)pixelBuffer mirror:(BOOL)mirror;

// Reset external frame mode - call this when Agora bridge disposes
// This resets the SDK from offscreen mode back to normal camera mode
+ (void)resetExternalFrameMode;

#pragma mark - Live stream frame output (Nosmai-owns-camera push model)

// Arms the SDK's live-frame output so every FILTERED frame produced by the
// normal camera pipeline is handed to `callback`. This is the iOS counterpart of
// Android's NosmaiSDK.setFrameCallback and is what the Agora bridge consumes.
//
// WHY this exists instead of the older +processExternalPixelBuffer: pull model:
// that model required NosmaiProcessingModeOffscreen, which tears down the
// AVCaptureSession (preview and streaming became mutually exclusive), and it
// blocked the caller's capture thread on a semaphore for up to 50ms per frame.
// This push model leaves the SDK in its normal live camera mode, so preview
// keeps rendering while frames are also delivered for streaming.
//
// The callback fires on an SDK background thread. The CVPixelBufferRef is only
// guaranteed valid for the duration of the callback — retain it if you need it
// longer.
+ (void)setLiveStreamFrameCallback:
    (nullable void (^)(CVPixelBufferRef pixelBuffer, double timestamp))callback;

// Disarms live-frame output. Safe to call when not armed.
+ (void)clearLiveStreamFrameCallback;

@end

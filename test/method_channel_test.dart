import 'package:flutter/services.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:nosmai_camera_sdk/src/platform/method_channel.dart';
import 'package:nosmai_camera_sdk/src/types/enums.dart';

void main() {
  TestWidgetsFlutterBinding.ensureInitialized();

  const channel = MethodChannel('nosmai_camera_sdk');
  final messenger =
      TestDefaultBinaryMessengerBinding.instance.defaultBinaryMessenger;
  late MethodChannelNosmaiFlutter platform;

  setUp(() {
    platform = MethodChannelNosmaiFlutter();
  });

  tearDown(() {
    messenger.setMockMethodCallHandler(channel, null);
  });

  test('initialization propagates a native platform error', () async {
    messenger.setMockMethodCallHandler(channel, (call) async {
      throw PlatformException(code: 'INVALID_LICENSE');
    });

    await expectLater(
      platform.initWithLicense('invalid'),
      throwsA(
        isA<PlatformException>()
            .having((error) => error.code, 'code', 'INVALID_LICENSE'),
      ),
    );
  });

  test('cloud filters propagate network errors', () async {
    messenger.setMockMethodCallHandler(channel, (call) async {
      throw PlatformException(code: 'NETWORK_UNAVAILABLE');
    });

    await expectLater(
      platform.getCloudFiltersWithOptions(
        filterType: NosmaiCloudFilterType.effects,
        page: 1,
        limit: 20,
        fetchAllPages: false,
      ),
      throwsA(
        isA<PlatformException>()
            .having((error) => error.code, 'code', 'NETWORK_UNAVAILABLE'),
      ),
    );
  });

  test('applyEffect propagates native apply failures', () async {
    messenger.setMockMethodCallHandler(channel, (call) async {
      throw PlatformException(code: 'EFFECT_LOAD_ERROR');
    });

    await expectLater(
      platform.applyEffect('/tmp/filter.nosmai'),
      throwsA(
        isA<PlatformException>()
            .having((error) => error.code, 'code', 'EFFECT_LOAD_ERROR'),
      ),
    );
  });
}

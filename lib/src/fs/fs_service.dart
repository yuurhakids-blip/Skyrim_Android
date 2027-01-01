// Filesystem & launcher bridge service via MethodChannel "skyrim/launcher".
// Extends the reference LauncherFlutterActivity Java with all needed ops.
import 'dart:io';
import 'dart:typed_data';
import 'package:flutter/services.dart';
import 'package:permission_handler/permission_handler.dart';

class FsService {
  static const MethodChannel _channel = MethodChannel('skyrim/launcher');

  // Ground truth for storage access. F79b: use permission_handler (same
  // dialog the user suggested) as the source of truth instead of probeStorage
  // — on MIUI/Android 13, listFiles() can succeed even when permission hasn't
  // been granted, which made probeStorage() report false "access OK" and
  // suppressed the dialog. permission_handler maps to the real permission
  // state (READ_EXTERNAL_STORAGE = LEGACY_STORAGE view for targetSdk 29).
  static Future<bool> hasFileAccess() async {
    final status = await Permission.storage.status;
    return status.isGranted;
  }

  // Ground-truth storage probe: the host actually tries to list the primary
  // external storage root. Kept as a secondary check; not used as ground
  // truth anymore because it can report false positives.
  static Future<bool> probeStorage() async {
    try {
      return await _channel.invokeMethod<bool>('probeStorage') ?? false;
    } on PlatformException catch (_) {
      return false;
    }
  }

  // Request file access. Shows the classic READ/WRITE_EXTERNAL_STORAGE
  // runtime dialog (legacy-storage model, targetSdk 29 — matches reference
  // 0.60.4) via permission_handler, then re-checks status.
  static Future<bool> requestFileAccess() async {
    final status = await Permission.storage.request();
    return status.isGranted;
  }

  // F81: write a log line to <game>/port/log.txt (same file native C++ LOG
  // writes to). Tag/categorise the line so it can be filtered in log.txt.
  static Future<void> log(String tag, String message) async {
    try {
      await _channel.invokeMethod<void>('log', {'tag': tag, 'message': message});
    } on PlatformException catch (_) {}
  }

  // Launch SkyrimActivity with game folder and extras
  static Future<void> launchGame({
    required String path,
    required Map<String, Object> extras,
  }) async {
    try {
      final args = <String, Object>{'path': path, ...extras};
      await _channel.invokeMethod<void>('launchGame', args);
    } on PlatformException catch (_) {}
  }

  // List directories at path (non-recursive)
  static Future<List<String>> listDir(String path) async {
    try {
      final result = await _channel.invokeMethod<List<dynamic>>('listDir', {'path': path});
      return result?.cast<String>() ?? <String>[];
    } on PlatformException catch (_) {
      // Fallback to local Dart IO (works if permission granted)
      try {
        final dir = Directory(path);
        if (!await dir.exists()) return <String>[];
        return dir.listSync()
            .whereType<Directory>()
            .map((d) => d.path.split('/').last)
            .where((n) => !n.startsWith('.'))
            .toList()
          ..sort((a, b) => a.toLowerCase().compareTo(b.toLowerCase()));
      } catch (_) {
        return <String>[];
      }
    }
  }

  // Check if path exists and is directory
  static Future<bool> isDirectory(String path) async {
    try {
      final result = await _channel.invokeMethod<bool>('isDirectory', {'path': path});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        return await Directory(path).exists();
      } catch (_) {
        return false;
      }
    }
  }

  // Check if file exists
  static Future<bool> fileExists(String path) async {
    try {
      final result = await _channel.invokeMethod<bool>('fileExists', {'path': path});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        return await File(path).exists();
      } catch (_) {
        return false;
      }
    }
  }

  // Read file as string
  static Future<String?> readFile(String path) async {
    try {
      final result = await _channel.invokeMethod<String>('readFile', {'path': path});
      return result;
    } on PlatformException catch (_) {
      try {
        return await File(path).readAsString();
      } catch (_) {
        return null;
      }
    }
  }

  // Read file as bytes
  static Future<Uint8List?> readFileBytes(String path) async {
    try {
      final result = await _channel.invokeMethod<Uint8List>('readFileBytes', {'path': path});
      return result;
    } on PlatformException catch (_) {
      try {
        return await File(path).readAsBytes();
      } catch (_) {
        return null;
      }
    }
  }

  // Write string to file
  static Future<bool> writeFile(String path, String content) async {
    try {
      final result = await _channel.invokeMethod<bool>('writeFile', {'path': path, 'content': content});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        await File(path).writeAsString(content);
        return true;
      } catch (_) {
        return false;
      }
    }
  }

  // Write bytes to file
  static Future<bool> writeFileBytes(String path, Uint8List bytes) async {
    try {
      final result = await _channel.invokeMethod<bool>('writeFileBytes', {
        'path': path,
        'bytes': bytes,
      });
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        await File(path).writeAsBytes(bytes);
        return true;
      } catch (_) {
        return false;
      }
    }
  }

  // Delete file or directory
  static Future<bool> delete(String path, {bool recursive = false}) async {
    try {
      final result = await _channel.invokeMethod<bool>('delete', {'path': path, 'recursive': recursive});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        final entity = FileSystemEntity.typeSync(path);
        if (entity == FileSystemEntityType.notFound) return true;
        if (entity == FileSystemEntityType.directory) {
          await Directory(path).delete(recursive: recursive);
        } else {
          await File(path).delete();
        }
        return true;
      } catch (_) {
        return false;
      }
    }
  }

  // Create directory (with parents)
  static Future<bool> mkdir(String path, {bool recursive = true}) async {
    try {
      final result = await _channel.invokeMethod<bool>('mkdir', {'path': path, 'recursive': recursive});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        await Directory(path).create(recursive: recursive);
        return true;
      } catch (_) {
        return false;
      }
    }
  }

  // Stat file/directory (size, mtime, isDir)
  static Future<Map<String, Object>?> stat(String path) async {
    try {
      final result = await _channel.invokeMethod<Map<dynamic, dynamic>>('stat', {'path': path});
      return result?.cast<String, Object>();
    } on PlatformException catch (_) {
      try {
        final dir = Directory(path);
        if (await dir.exists()) {
          final st = await dir.stat();
          return {
            'size': st.size,
            'mtime': st.modified.millisecondsSinceEpoch,
            'isDir': true,
          };
        }
        final f = File(path);
        if (!await f.exists()) return null;
        final st = await f.stat();
        return {
          'size': st.size,
          'mtime': st.modified.millisecondsSinceEpoch,
          'isDir': false,
        };
      } catch (_) {
        return null;
      }
    }
  }

  // Set file modification time (for load order mtime touching)
  static Future<bool> setMtime(String path, int mtimeMs) async {
    try {
      final result = await _channel.invokeMethod<bool>('setMtime', {'path': path, 'mtime': mtimeMs});
      return result ?? false;
    } on PlatformException catch (_) {
      try {
        await File(path).setLastModified(DateTime.fromMillisecondsSinceEpoch(mtimeMs));
        return true;
      } catch (_) {
        return false;
      }
    }
  }

  // Download file from URL to path
  static Future<bool> download(String url, String destPath) async {
    try {
      final result = await _channel.invokeMethod<bool>('download', {'url': url, 'path': destPath});
      return result ?? false;
    } on PlatformException catch (_) {
      // Not implemented in Dart fallback; requires Java
      return false;
    }
  }

  // F54: extract a zip archive into destDir (SKSE download flow).
  // Java side is path-traversal safe (canonical-path check per entry).
  static Future<bool> unzip(String zipPath, String destDir) async {
    try {
      final result = await _channel.invokeMethod<bool>(
          'unzip', {'zip': zipPath, 'dest': destDir});
      return result ?? false;
    } on PlatformException catch (_) {
      return false;
    }
  }

  // Extract a 7z archive into destDir. Reference 0.60.4 downloads SKSE as
  // skse_1_07_03.7z (skse.silverlock.org/beta) and unpacks it into the game
  // folder; the Java side uses commons-compress SevenZFile with the same
  // path-traversal guard as unzip().
  static Future<bool> un7z(String zipPath, String destDir) async {
    try {
      final result = await _channel.invokeMethod<bool>(
          'un7z', {'zip': zipPath, 'dest': destDir});
      return result ?? false;
    } on PlatformException catch (_) {
      return false;
    }
  }

  // F57: real screen size (reference FUN_077b8e18/e24 read cached window
  // metrics; the resolution list is computed from them). [w, h] or [0, 0].
  static Future<List<int>> getScreenSize() async {
    try {
      final result = await _channel
          .invokeMethod<Map<dynamic, dynamic>>('getScreenSize');
      if (result != null) {
        return <int>[(result['w'] as int?) ?? 0, (result['h'] as int?) ?? 0];
      }
    } on PlatformException catch (_) {}
    return <int>[0, 0];
  }

  // F65: direct touch - send enabled state to native
  static Future<bool> setDirectTouch(bool enabled) async {
    try {
      final result = await _channel.invokeMethod<bool>(
          'setDirectTouch', {'enabled': enabled});
      return result ?? false;
    } on PlatformException catch (_) {
      return false;
    }
  }

  // F54: controller-mapping capture. The host activity forwards raw Android
  // key events (dispatchKeyEvent) as "padKeyDown" so Dart sees the exact
  // Android keycodes the reference padmap.cfg format uses. Set the callback
  // once at startup (LauncherState.initialize); null callback = ignore.
  static void Function(int keyCode)? onPadKeyDown;

  static void registerPadKeyHandler() {
    _channel.setMethodCallHandler((call) async {
      if (call.method == 'padKeyDown') {
        // Local capture: static fields don't get null-promotion in Dart.
        final void Function(int keyCode)? cb = onPadKeyDown;
        if (cb != null) cb(call.arguments as int);
      }
    });
  }

  // Open URL in system browser
  static Future<void> openUrl(String url) async {
    try {
      await _channel.invokeMethod<void>('openUrl', {'url': url});
    } on PlatformException catch (_) {}
  }

  // Check APK signing certificate (author's key vs modified)
  static Future<bool> checkSignature() async {
    try {
      final result = await _channel.invokeMethod<bool>('checkSignature');
      return result ?? true; // Default to true (official) on error
    } on PlatformException catch (_) {
      return true;
    }
  }

  // Get app-specific external files dir (for fallback logs)
  static Future<String?> getAppFilesDir() async {
    try {
      return await _channel.invokeMethod<String>('getAppFilesDir');
    } on PlatformException catch (_) {
      return null;
    }
  }

  // Get primary external storage root (/storage/emulated/0)
  static Future<String> getPrimaryStorageRoot() async {
    try {
      final result = await _channel.invokeMethod<String>('getPrimaryStorageRoot');
      return result ?? '/storage/emulated/0';
    } on PlatformException catch (_) {
      return '/storage/emulated/0';
    }
  }
}
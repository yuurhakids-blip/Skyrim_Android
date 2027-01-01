// Skyrim 0.60.4 Android Launcher — standalone Flutter frontend (F47).
//
// Reproduces reference 0.60.4 native launcher behavior:
// - Folder browser rooted at /storage/emulated/0
// - "Choose the Skyrim folder" + Data/Skyrim.esm validation
// - "Cannot read this folder (grant full file access)."
// - Launches SkyrimActivity with "game" extra (reference launcher seam)
//
// Runs as the app's FlutterActivity (standard Flutter app, NOT add-to-app).
import 'dart:io';

import 'package:flutter/material.dart';
import 'package:flutter/services.dart';

void main() => runApp(const LauncherApp());

class LauncherApp extends StatelessWidget {
  const LauncherApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Bestrim',
      theme: ThemeData(
        brightness: Brightness.dark,
        scaffoldBackgroundColor: const Color(0xFF0E0E12),
        colorScheme: ColorScheme.fromSeed(
          seedColor: const Color(0xFF8A2E2E),
          brightness: Brightness.dark,
        ),
        useMaterial3: true,
      ),
      home: const LauncherHome(),
    );
  }
}

class LauncherHome extends StatefulWidget {
  const LauncherHome({super.key});

  @override
  State<LauncherHome> createState() => _LauncherHomeState();
}

class _LauncherHomeState extends State<LauncherHome> {
  static const MethodChannel _channel = MethodChannel('skyrim/launcher');

  static const String kRoot = '/storage/emulated/0';

  String _path = kRoot;
  List<String> _folders = <String>[];
  String? _error;
  bool _hasAccess = true;
  bool _busy = false;
  bool _isSkyrimFolder = false;
  String _status =
      'Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)';

  @override
  void initState() {
    super.initState();
    _checkAccess().then((_) => _load(kRoot));
  }

  Future<void> _checkAccess() async {
    try {
      final bool has = await _channel.invokeMethod<bool>('hasFileAccess') ?? true;
      if (mounted) setState(() => _hasAccess = has);
    } catch (_) {}
  }

  Future<void> _requestAccess() async {
    try {
      await _channel.invokeMethod<void>('requestFileAccess');
    } catch (_) {}
  }

  void _load(String path) {
    try {
      final List<String> dirs = Directory(path)
          .listSync()
          .whereType<Directory>()
          .map((Directory d) => d.path.split('/').last)
          .where((String name) => !name.startsWith('.'))
          .toList()
        ..sort((String a, String b) => a.toLowerCase().compareTo(b.toLowerCase()));
      final bool isSkyrim = File('$path/Data/Skyrim.esm').existsSync();
      if (!mounted) return;
      setState(() {
        _path = path;
        _folders = dirs;
        _error = null;
        _isSkyrimFolder = isSkyrim;
        _status = isSkyrim
            ? 'Skyrim folder detected (Data/Skyrim.esm) —\npress "Choose the Skyrim folder" to start'
            : 'Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)';
      });
    } on FileSystemException catch (e) {
      if (!mounted) return;
      setState(() {
        _path = path;
        _folders = <String>[];
        _isSkyrimFolder = false;
        _error =
            'Cannot read this folder (grant full file access).\n(${e.osError?.message ?? e.message})';
      });
    } catch (e) {
      if (!mounted) return;
      setState(() {
        _path = path;
        _folders = <String>[];
        _isSkyrimFolder = false;
        _error = 'Cannot read this folder: $e';
      });
    }
  }

  void _up() {
    if (_path == kRoot) return;
    final int cut = _path.lastIndexOf('/');
    _load(cut > 0 ? _path.substring(0, cut) : kRoot);
  }

  void _choose() {
    if (_busy) return;
    if (!_isSkyrimFolder) {
      setState(() => _status =
          'Not a Skyrim folder (Data/Skyrim.esm missing):\n$_path');
      return;
    }
    setState(() {
      _busy = true;
      _status = 'Starting Skyrim...\n$_path';
    });
    _channel.invokeMethod<void>('launchGame', <String, Object>{'path': _path});
    setState(() => _busy = false);
  }

  @override
  Widget build(BuildContext context) {
    final bool canUp = _path != kRoot;
    return Scaffold(
      body: SafeArea(
        child: Column(
          children: <Widget>[
            const Padding(
              padding: EdgeInsets.fromLTRB(16, 12, 16, 4),
              child: Row(
                children: <Widget>[
                  Text('Bestrim',
                      style: TextStyle(
                          fontSize: 20,
                          fontWeight: FontWeight.bold,
                          color: Color(0xFFE8E6E0))),
                  SizedBox(width: 8),
                  Text('alpha-1',
                      style: TextStyle(fontSize: 12, color: Color(0xFF6A6A70))),
                ],
              ),
            ),
            Padding(
              padding: const EdgeInsets.fromLTRB(8, 8, 16, 4),
              child: Row(
                children: <Widget>[
                  if (canUp)
                    IconButton(
                      icon: const Icon(Icons.arrow_upward),
                      tooltip: 'Up',
                      onPressed: _up,
                    )
                  else
                    const SizedBox(width: 48),
                  Expanded(
                    child: Text(
                      _path,
                      style: const TextStyle(
                          fontSize: 13, color: Color(0xFFA8A8A8)),
                      maxLines: 2,
                      overflow: TextOverflow.ellipsis,
                    ),
                  ),
                ],
              ),
            ),
            const Divider(height: 1, color: Color(0xFF2A2A30)),
            Expanded(
              child: _error != null
                  ? Center(
                      child: Padding(
                        padding: const EdgeInsets.all(24),
                        child: Column(
                          mainAxisAlignment: MainAxisAlignment.center,
                          children: <Widget>[
                            Text(
                              _error!,
                              textAlign: TextAlign.center,
                              style: const TextStyle(
                                  color: Color(0xFFE0A0A0), fontSize: 15),
                            ),
                            const SizedBox(height: 16),
                            if (!_hasAccess)
                              ElevatedButton(
                                onPressed: _requestAccess,
                                child: const Text('Grant file access'),
                              ),
                            const SizedBox(height: 8),
                            TextButton(
                              onPressed: () {
                                _checkAccess().then((_) => _load(_path));
                              },
                              child: const Text('Retry'),
                            ),
                          ],
                        ),
                      ),
                    )
                  : _folders.isEmpty
                      ? const Center(
                          child: Text('No sub-folders here',
                              style: TextStyle(
                                  color: Color(0xFFA8A8A8), fontSize: 15)),
                        )
                      : ListView.builder(
                          itemCount: _folders.length,
                          itemBuilder: (BuildContext context, int i) {
                            final String name = _folders[i];
                            return ListTile(
                              leading: const Icon(
                                  Icons.folder, color: Color(0xFFC8A882)),
                              title: Text(name,
                                  style: const TextStyle(fontSize: 16)),
                              trailing: const Icon(
                                  Icons.chevron_right,
                                  color: Color(0xFF6A6A70)),
                              onTap: () => _load('$_path/$name'),
                            );
                          },
                        ),
            ),
            Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                children: <Widget>[
                  Text(_status,
                      textAlign: TextAlign.center,
                      style: TextStyle(
                        color: _isSkyrimFolder
                            ? const Color(0xFF9CD89C)
                            : const Color(0xFFA8A8A8),
                        fontSize: 13,
                      )),
                  const SizedBox(height: 12),
                  SizedBox(
                    width: double.infinity,
                    child: ElevatedButton(
                      onPressed: _busy ? null : _choose,
                      style: ElevatedButton.styleFrom(
                        backgroundColor: const Color(0xFF8A2E2E),
                        padding: const EdgeInsets.symmetric(vertical: 14),
                      ),
                      child: Text(
                        _busy ? 'Starting...' : 'Choose the Skyrim folder',
                        style: const TextStyle(fontSize: 16),
                      ),
                    ),
                  ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }
}

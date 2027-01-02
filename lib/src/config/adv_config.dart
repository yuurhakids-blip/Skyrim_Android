// 0.60.4 adv.txt model — Advanced tab options, compat table, preservation.
// Source: FUN_078ad96c (save), FUN_078b38f0 (parse), compat pairs at 0x7af2a40.
// Reference format: ALL keys written with "port\t" prefix (including compat keys).
import 'dart:io';

class AdvConfig {
  // Port options (port\tkey\tvalue)
  int prof = 0;           // Performance profiler
  int fastcores = 0;      // All game threads on fast cores
  int allcores = 0;       // All threads on all cores
  int singlecore = 0;     // Pin everything to one fastest core
  String gpuVendor = 'keep'; // keep|intel|nvidia|amd

  // Compat flags (also port\tkey\tvalue) — 40 keys from pointer table 0x7af2a40
  final Map<String, int> compat = {};

  // Unknown lines preserved under "# other options (typed by hand)"
  final List<String> otherLines = [];

  static const List<String> _portKeys = ['prof', 'fastcores', 'allcores', 'singlecore', 'gpu_vendor'];

  // Compat keys in order from 0x7af2a40 (40 pairs, key|description)
  // Reference: FUN_078ad96c iterates this table and writes "port\t%s\t%d"
  static const List<String> compatKeys = [
    'compat_gfx', 'old_core_placement', 'no_d3d_thread', 'more_task_threads',
    'more_physics_threads', 'join_help', 'no_gl_errors', 'no_shader_cache',
    'vsync', 'gpu_timing', 'no_post', 'full_precision_post', 'hdr_r11',
    'hdr_rgba16f', 'no_gl_thread', 'no_invariant', 'bilinear', 'lod',
    'light_lod', 'mesh simplify', 'shader_preload', 'stockaudio', 'framegen',
    'checkerboard', 'potato', 'fps_cap', 'no_bloom', 'cube_every',
    'no_target_clear', 'fp16', 'fp16_post', 'no_pass_hints',
    'show_depth', 'filelog', 'log_effect_lights',
    // note: last 2 (filelog, log_effect_lights) are also handled by launcher init
  ];

  // Descriptions for UI tooltips (from pointer table second column)
  static const Map<String, String> compatDescriptions = {
    'compat_gfx': 'Compatibility graphics (try this first)',
    'old_core_placement': 'Old core placement behaviour',
    'no_d3d_thread': 'Disable D3D thread',
    'more_task_threads': 'More task threads',
    'more_physics_threads': 'More physics threads',
    'join_help': 'Join help (debug)',
    'no_gl_errors': 'Disable GL error checking (Adreno)',
    'no_shader_cache': 'Disable shader cache',
    'vsync': 'Enable vsync',
    'gpu_timing': 'GPU timing per pass',
    'no_post': 'Disable post-processing',
    'full_precision_post': 'Full precision post-processing',
    'hdr_r11': 'HDR targets as R11G11B10F',
    'hdr_rgba16f': 'HDR targets keep RGBA16F',
    'no_gl_thread': 'No GL thread (renderer on calling threads)',
    'no_invariant': 'Vertex positions not invariant',
    'bilinear': 'Bilinear texture filtering, no anisotropy',
    'lod': 'Shorter terrain and tree distance',
    'light_lod': 'Shorter light and shine distance',
    'mesh simplify': 'Mesh simplification',
    'shader_preload': 'Shader preload at startup',
    'stockaudio': 'Use SDL default audio backend',
    'framegen': 'Frame generation',
    'checkerboard': 'Checkerboard rendering',
    'potato': 'Potato textures (4x4)',
    'fps_cap': 'FPS cap',
    'no_bloom': 'Disable bloom',
    'cube_every': 'Cube map refresh interval',
    'no_target_clear': 'No render target clear',
    'fp16': 'FP16 shader maths',
    'fp16_post': 'FP16 post-processing',
    'no_pass_hints': 'No pass hints',
    'show_depth': 'Show depth pass',
    'filelog': 'File logging',
    'log_effect_lights': 'Log effect lights',
  };

  // Load from adv.txt
  static Future<AdvConfig> load(File file) async {
    final config = AdvConfig();
    if (!await file.exists()) return config;

    final lines = await file.readAsLines();
    bool inOther = false;
    for (final rawLine in lines) {
      final line = rawLine.trimRight();
      if (line.isEmpty) {
        if (inOther) config.otherLines.add('');
        continue;
      }
      if (line.startsWith('#')) {
        if (line.contains('other options')) inOther = true;
        if (inOther) config.otherLines.add(line);
        continue;
      }
      if (inOther) {
        config.otherLines.add(line);
        continue;
      }
      // Parse tab-separated: port\tkey\tvalue (ALL keys use "port" section)
      final parts = line.split('\t');
      if (parts.length >= 3 && parts[0] == 'port') {
        final key = parts[1];
        final value = parts[2];
        if (_portKeys.contains(key)) {
          config._setPort(key, value);
        } else if (compatKeys.contains(key)) {
          config.compat[key] = int.tryParse(value) ?? 0;
        }
      }
    }
    // Mutually exclusive CPU core placement: at most one of fastcores/allcores/singlecore
    // (enforced by UI radio buttons)
    return config;
  }

  void _setPort(String key, String value) {
    switch (key) {
      case 'prof': prof = int.tryParse(value) ?? 0; break;
      case 'fastcores': fastcores = int.tryParse(value) ?? 0; break;
      case 'allcores': allcores = int.tryParse(value) ?? 0; break;
      case 'singlecore': singlecore = int.tryParse(value) ?? 0; break;
      case 'gpu_vendor': gpuVendor = value; break;
    }
  }

  // Save to adv.txt with exact reference format (FUN_078ad96c)
  Future<void> save(File file) async {
    final buffer = StringBuffer();
    buffer.writeln('# Advanced options (launcher Advanced tab). Delete this file to hide the tab and switch them all off.');
    buffer.writeln('port\tprof\t$prof');
    buffer.writeln('port\tfastcores\t$fastcores');
    buffer.writeln('port\tallcores\t$allcores');
    buffer.writeln('port\tsinglecore\t$singlecore');
    // Write compat keys in defined order (from 0x7af2a40 table)
    for (final key in compatKeys) {
      final value = compat[key] ?? 0;
      buffer.writeln('port\t$key\t$value');
    }
    buffer.writeln('port\tgpu_vendor\t$gpuVendor');
    // Preserve unknown lines
    if (otherLines.isNotEmpty) {
      buffer.writeln('# other options (typed by hand)');
      for (final line in otherLines) {
        buffer.writeln(line);
      }
    }
    await file.writeAsString(buffer.toString());
  }

  // Apply to environment variables (as runtime/main.c does at startup)
  void applyToEnv() {
    if (prof != 0) Platform.environment['GFX_PROFILER'] = '1';
    if (fastcores != 0) Platform.environment['GFX_FAST_CORES'] = '1';
    if (allcores != 0) Platform.environment['GFX_ALL_CORES'] = '1';
    if (singlecore != 0) Platform.environment['GFX_SINGLE_CORE'] = '1';
    if (gpuVendor != 'keep') Platform.environment['LB_GPU_VENDOR'] = gpuVendor;

    for (final entry in compat.entries) {
      if (entry.value != 0) {
        final envKey = 'GFX_${entry.key.toUpperCase()}';
        Platform.environment[envKey] = '1';
      }
    }
  }

  // Check if Advanced tab should be shown
  bool get hasContent => prof != 0 || fastcores != 0 || allcores != 0 ||
      singlecore != 0 || gpuVendor != 'keep' || compat.values.any((v) => v != 0);
}
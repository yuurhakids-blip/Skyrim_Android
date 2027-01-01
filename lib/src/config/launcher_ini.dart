// 0.60.4 launcher_ini.txt model — tab-separated triples (section\tkey\tvalue).
// Source: FUN_078b4714 read/write, runtime port_opt/port_flag consumption.
import 'dart:io';
import 'launcher_config.dart';

class LauncherIni {
  // Port section keys (port\tkey\tvalue)
  String display = '16:9';
  int touch = 1;
  int nintendo = 0;
  int noanalog = 0;
  int potato = 0;
  int flat = 0;
  int simplify = 0;
  double cullPx = 0.0;
  int waterDepth = 0;
  int cubeEvery = 1;
  int lod = 0;
  int lightLod = 0;
  int trilinear = 1;
  int fp16 = 0;
  int nativeui = 0;
  int teofis = 0;
  int fpsCap = 0;
  int framegen = 0;
  int cpuMode = 0;
  int async = 0;
  int checkerboard = 0;
  int skse = 0;
  int skseOff = 0;
  int stockaudio = 0;
  int continue_ = 0;

  static const List<String> _portKeys = [
    'display', 'touch', 'potato', 'flat', 'simplify', 'cull_px',
    'water_depth', 'cube_every', 'lod', 'light_lod', 'trilinear',
    'fp16', 'nativeui', 'teofis', 'fps_cap', 'framegen', 'cpu_mode',
    'async', 'checkerboard', 'skse', 'skse_off', 'stockaudio', 'continue',
  ];

  // Load from launcher_ini.txt
  static Future<LauncherIni> load(File file) async {
    final ini = LauncherIni();
    if (!await file.exists()) return ini;

    final lines = await file.readAsLines();
    for (final line in lines) {
      if (line.isEmpty) continue;
      final parts = line.split('\t');
      if (parts.length >= 3 && parts[0] == 'port') {
        final key = parts[1];
        final value = parts[2];
        ini._setPort(key, value);
      }
    }
    return ini;
  }

  void _setPort(String key, String value) {
    switch (key) {
      case 'display': display = value; break;
      case 'touch': touch = int.tryParse(value) ?? 1; break;
      case 'potato': potato = int.tryParse(value) ?? 0; break;
      case 'flat': flat = int.tryParse(value) ?? 0; break;
      case 'simplify': simplify = int.tryParse(value) ?? 0; break;
      case 'cull_px': cullPx = double.tryParse(value) ?? 0.0; break;
      case 'water_depth': waterDepth = int.tryParse(value) ?? 0; break;
      case 'cube_every': cubeEvery = int.tryParse(value) ?? 1; break;
      case 'lod': lod = int.tryParse(value) ?? 0; break;
      case 'light_lod': lightLod = int.tryParse(value) ?? 0; break;
      case 'trilinear': trilinear = int.tryParse(value) ?? 1; break;
      case 'fp16': fp16 = int.tryParse(value) ?? 0; break;
      case 'nativeui': nativeui = int.tryParse(value) ?? 0; break;
      case 'teofis': teofis = int.tryParse(value) ?? 0; break;
      case 'fps_cap': fpsCap = int.tryParse(value) ?? 0; break;
      case 'framegen': framegen = int.tryParse(value) ?? 0; break;
      case 'cpu_mode': cpuMode = int.tryParse(value) ?? 0; break;
      case 'async': async = int.tryParse(value) ?? 0; break;
      case 'checkerboard': checkerboard = int.tryParse(value) ?? 0; break;
      case 'skse': skse = int.tryParse(value) ?? 0; break;
      case 'skse_off': skseOff = int.tryParse(value) ?? 0; break;
      case 'stockaudio': stockaudio = int.tryParse(value) ?? 0; break;
      case 'continue': continue_ = int.tryParse(value) ?? 0; break;
      default: break;
    }
  }

  // Save to launcher_ini.txt
  Future<void> save(File file) async {
    final buffer = StringBuffer();
    for (final key in _portKeys) {
      final value = _getPort(key);
      buffer.writeln('port\t$key\t$value');
    }
    await file.writeAsString(buffer.toString());
  }

  String _getPort(String key) {
    switch (key) {
      case 'display': return display;
      case 'touch': return '$touch $nintendo $noanalog';
      case 'potato': return potato.toString();
      case 'flat': return flat.toString();
      case 'simplify': return simplify.toString();
      case 'cull_px': return cullPx.toStringAsFixed(3);
      case 'water_depth': return waterDepth.toString();
      case 'cube_every': return cubeEvery.toString();
      case 'lod': return lod.toString();
      case 'light_lod': return lightLod.toString();
      case 'trilinear': return trilinear.toString();
      case 'fp16': return fp16.toString();
      case 'nativeui': return nativeui.toString();
      case 'teofis': return teofis.toString();
      case 'fps_cap': return fpsCap.toString();
      case 'framegen': return framegen.toString();
      case 'cpu_mode': return cpuMode.toString();
      case 'async': return async.toString();
      case 'checkerboard': return checkerboard.toString();
      case 'skse': return skse.toString();
      case 'skse_off': return skseOff.toString();
      case 'stockaudio': return stockaudio.toString();
      case 'continue': return continue_.toString();
      default: return '';
    }
  }

  // Sync from LauncherConfig
  void syncFromConfig(LauncherConfig config) {
    display = LauncherConfig.aspectLabels[config.aspect.clamp(0, LauncherConfig.aspectLabels.length - 1)];
    touch = config.touch;
    nintendo = config.nintendo;
    noanalog = config.nostick;
    potato = config.potato;
    flat = config.flat;
    simplify = config.simp;
    cullPx = config.cullpx == 1 ? 16.0 : 0.0; // approximate
    waterDepth = config.wdepth;
    cubeEvery = config.cube == 1 ? 8 : 1;
    lod = config.lod;
    lightLod = config.lightlod;
    trilinear = config.bilinear == 0 ? 1 : 0;
    fp16 = config.fp16;
    nativeui = config.nativeui;
    teofis = config.eofis;
    fpsCap = config.fpscap;
    framegen = config.framegen;
    cpuMode = config.cpumode;
    async = config.async;
    checkerboard = config.checkerboard;
    skse = config.skse;
    skseOff = config.skseoff;
    stockaudio = config.stockaudio;
  }
}
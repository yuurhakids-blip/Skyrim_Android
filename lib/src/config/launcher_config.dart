// 0.60.4 launcher.cfg model — exact key order, value encodings, defaults.
// Source: FUN_078ad5f8 (save), FUN_078a5730 (load), pointer tables in libmain.so.
import 'dart:io';

class LauncherConfig {
  // Keys in exact save order (FUN_078ad5f8)
  static const List<String> _keyOrder = [
    'folder', 'driver', 'skse', 'skseoff', 'modoff', 'modsinit',
    'skseforce', 'seforce', 'lastpreset', 'preset', 'aspect', 'res',
    'aa', 'aniso', 'texq', 'shadow', 'decals', 'blur', 'fade',
    'fxaa', 'dof', 'fpscap', 'fps', 'touch', 'direct_touch', 'nintendo', 'nativeui',
    'noshadow', 'notrees', 'nograss', 'noweather', 'particles',
    'async', 'checkerboard', 'eofis', 'dualmap', 'stickshow', 'gyro',
    'nostick', 'ctxvis2', 'nobadge', 'tint', 'noicons', 'nobtnlook',
    'vtxopt', 'meshlod', 'devicelock', 'stockaudio', 'initbarrier',
    'framegen', 'cpumode', 'uilang', 'lang', 'cfgv', 'lxwater',
    'potato', 'flat', 'simp', 'cullpx', 'wdepth', 'cube', 'lod',
    'lightlod', 'bilinear', 'fp16',
  ];

  // String values (paths, driver)
  String folder = '';
  String driver = 'opengl'; // dxvk removed; kept for compat

  // Booleans stored as 0/1
  // Reference 0.60.4: the SKSE toggle (DAT_07afc638) defaults to 1 (ON) in
  // .data — verified by reading the binary's .data initial value. The launcher
  // then force-clears it to 0 at init when SKSE is not installed (ref
  // FUN_078a5730 ~line 1740: "if folder && !installed && skse -> skse=0; save").
  // So a fresh install with SKSE present shows "SKSE on" out of the box.
  int skse = 1;
  int skseoff = 0;
  int modoff = 0;
  int modsinit = 0;
  int skseforce = 0;
  int seforce = 0;
  int aa = 0;
  int fxaa = 0;
  int dof = 0;
  int touch = 1;
  int direct_touch = 0;   // 0=off, 1=on — direct touch input passthrough to game
  int nintendo = 0;
  int nativeui = 0;
  int noshadow = 0;
  int notrees = 0;
  int nograss = 0;
  int noweather = 0;
  int async = 0;
  int checkerboard = 0;
  int eofis = 0;
  int dualmap = 0;
  int stickshow = 0;
  int gyro = 0;
  int ctxvis2 = 0;
  int nobadge = 0;
  int tint = 0;
  int noicons = 0;
  int nobtnlook = 0;
  int vtxopt = 0;
  int meshlod = 0;
  int devicelock = 0;
  int stockaudio = 0;
  int initbarrier = 0;
  int lxwater = 0;
  int potato = 0;
  int flat = 0;
  int simp = 0;
  int cullpx = 0;
  int wdepth = 0;
  int cube = 0;
  int lod = 0;
  int lightlod = 0;
  int bilinear = 0;
  int fp16 = 0;

  // Integers with specific ranges
  int lastpreset = 0;
  int preset = 0;       // 0 Extra low .. 5 Custom
  int aspect = 0;       // 0=16:9, 1=16:10, 2=4:3, 3=21:9, 4=Screen
  int res = 0;          // resolution index
  int particles = 1;    // 0 Off .. 3 High (parse fallback 1, FUN_078a5730)
  int aniso = 2;        // 0 Off .. 4 16x (default 2=4x)
  int texq = 1;         // 0 Low, 1 Medium, 2 High
  int shadow = 2;       // 0 Low .. 3 Ultra
  int decals = 2;       // 0 Very low .. 3 High
  int blur = 1;         // 0 Low .. 2 High
  int fade = 2;         // 0 Very short .. 4 Long
  int fpscap = 0;       // 0 Uncapped, 1 30, 2 40, 3 45, 4 50, 5 60
  int fps = 0;          // 0 Disabled, 1 On, 2 Native
  int nostick = 0;      // 0 Off, 1 Mode 1, 2 Mode 2 (clamped >2 -> 0)
  int framegen = 0;     // 0 Off, 2 2x
  int cpumode = 0;      // 0 default, 1 fast, 2 all, 3 single
  int uilang = 0;
  int lang = 0;
  int cfgv = 9;         // hardcoded config version

  // Selector value tables (from pointer arrays in .rodata)
  static const List<String> presetLabels = [
    'Extra low', 'Low', 'Medium', 'High', 'Ultra', 'Custom',
  ];
  static const List<String> aspectLabels = ['16:9', '16:10', '4:3', '21:9', 'Screen'];
  static const List<String> texqLabels = ['Low', 'Medium', 'High'];
  static const List<String> shadowLabels = ['Low', 'Medium', 'High', 'Ultra'];
  static const List<String> anisoLabels = ['Off', '2x', '4x', '8x', '16x'];
  static const List<String> decalsLabels = ['Very low', 'Low', 'Medium', 'High'];
  static const List<String> blurLabels = ['Low', 'Medium', 'High'];
  static const List<String> fadeLabels = ['Very short', 'Short', 'Medium', 'Long', 'Very long'];
  static const List<String> particlesLabels = ['Off', 'Low', 'Medium', 'High'];
  static const List<String> fpscapLabels = ['Uncapped', '30 fps', '40 fps', '45 fps', '50 fps', '60 fps'];
  static const List<String> fpsLabels = ['Disabled', 'On', 'Native'];
  static const List<String> noanalogLabels = ['Off', 'Mode 1', 'Mode 2'];
  static const List<String> gpuVendorLabels = ['Keep (default)', 'Intel', 'NVIDIA', 'AMD'];
  static const List<String> cpuCoreLabels = ['Automatic', 'All cores', 'Fast cores', 'Single core'];
  static const List<String> framegenLabels = ['Off', '2x'];
  static const List<String> uiNativeLabels = ['Disabled', '1.5x', '2x', 'Full'];
  // language labels come from adv.txt / pointer table; filled at runtime

  // Load from launcher.cfg file
  static Future<LauncherConfig> load(File file) async {
    final config = LauncherConfig();
    if (!await file.exists()) return config; // defaults

    final lines = await file.readAsLines();
    for (final line in lines) {
      if (line.isEmpty) continue;
      final parts = line.split(' ');
      if (parts.length < 2) continue;
      final key = parts[0];
      final value = parts.sublist(1).join(' ');
      config._setByKey(key, value);
    }
    return config;
  }

  void _setByKey(String key, String value) {
    switch (key) {
      case 'folder': folder = value; break;
      case 'driver': driver = value; break;
      case 'skse': skse = int.tryParse(value) ?? 0; break;
      case 'skseoff': skseoff = int.tryParse(value) ?? 0; break;
      case 'modoff': modoff = int.tryParse(value) ?? 0; break;
      case 'modsinit': modsinit = int.tryParse(value) ?? 0; break;
      case 'skseforce': skseforce = int.tryParse(value) ?? 0; break;
      case 'seforce': seforce = int.tryParse(value) ?? 0; break;
      case 'lastpreset': lastpreset = int.tryParse(value) ?? 0; break;
      case 'preset': preset = int.tryParse(value) ?? 0; break;
      case 'aspect': aspect = int.tryParse(value) ?? 0; break;
      case 'res': res = int.tryParse(value) ?? 0; break;
      case 'aa': aa = int.tryParse(value) ?? 0; break;
      case 'aniso': aniso = int.tryParse(value) ?? 2; break;
      case 'texq': texq = int.tryParse(value) ?? 1; break;
      case 'shadow': shadow = int.tryParse(value) ?? 2; break;
      case 'decals': decals = int.tryParse(value) ?? 2; break;
      case 'blur': blur = int.tryParse(value) ?? 1; break;
      case 'fade': fade = int.tryParse(value) ?? 2; break;
      case 'fxaa': fxaa = int.tryParse(value) ?? 0; break;
      case 'dof': dof = int.tryParse(value) ?? 0; break;
      case 'fpscap': fpscap = int.tryParse(value) ?? 0; break;
      case 'fps': fps = int.tryParse(value) ?? 0; break;
      case 'touch': touch = int.tryParse(value) ?? 1; break;
      case 'direct_touch': direct_touch = int.tryParse(value) ?? 0; break;
      case 'nintendo': nintendo = int.tryParse(value) ?? 0; break;
      case 'nativeui': nativeui = int.tryParse(value) ?? 0; break;
      case 'noshadow': noshadow = int.tryParse(value) ?? 0; break;
      case 'notrees': notrees = int.tryParse(value) ?? 0; break;
      case 'nograss': nograss = int.tryParse(value) ?? 0; break;
      case 'noweather': noweather = int.tryParse(value) ?? 0; break;
      case 'particles': particles = int.tryParse(value) ?? 1; break;
      case 'async': async = int.tryParse(value) ?? 0; break;
      case 'checkerboard': checkerboard = int.tryParse(value) ?? 0; break;
      case 'eofis': eofis = int.tryParse(value) ?? 0; break;
      case 'dualmap': dualmap = int.tryParse(value) ?? 0; break;
      case 'stickshow': stickshow = int.tryParse(value) ?? 0; break;
      case 'gyro': gyro = int.tryParse(value) ?? 0; break;
      case 'nostick': nostick = (int.tryParse(value) ?? 0).clamp(0, 2); break;
      case 'ctxvis2': ctxvis2 = int.tryParse(value) ?? 0; break;
      case 'nobadge': nobadge = int.tryParse(value) ?? 0; break;
      case 'tint': tint = int.tryParse(value) ?? 0; break;
      case 'noicons': noicons = int.tryParse(value) ?? 0; break;
      case 'nobtnlook': nobtnlook = int.tryParse(value) ?? 0; break;
      case 'vtxopt': vtxopt = int.tryParse(value) ?? 0; break;
      case 'meshlod': meshlod = int.tryParse(value) ?? 0; break;
      case 'devicelock': devicelock = int.tryParse(value) ?? 0; break;
      case 'stockaudio': stockaudio = int.tryParse(value) ?? 0; break;
      case 'initbarrier': initbarrier = int.tryParse(value) ?? 0; break;
      case 'framegen': framegen = int.tryParse(value) ?? 0; break;
      case 'cpumode': cpumode = int.tryParse(value) ?? 0; break;
      case 'uilang': uilang = int.tryParse(value) ?? 0; break;
      case 'lang': lang = int.tryParse(value) ?? 0; break;
      case 'cfgv': cfgv = int.tryParse(value) ?? 9; break;
      case 'lxwater': lxwater = int.tryParse(value) ?? 0; break;
      case 'potato': potato = int.tryParse(value) ?? 0; break;
      case 'flat': flat = int.tryParse(value) ?? 0; break;
      case 'simp': simp = int.tryParse(value) ?? 0; break;
      case 'cullpx': cullpx = int.tryParse(value) ?? 0; break;
      case 'wdepth': wdepth = int.tryParse(value) ?? 0; break;
      case 'cube': cube = int.tryParse(value) ?? 0; break;
      case 'lod': lod = int.tryParse(value) ?? 0; break;
      case 'lightlod': lightlod = int.tryParse(value) ?? 0; break;
      case 'bilinear': bilinear = int.tryParse(value) ?? 0; break;
      case 'fp16': fp16 = int.tryParse(value) ?? 0; break;
      default: break; // ignore unknown keys (forward compat)
    }
  }

  // Save to launcher.cfg with exact key order
  Future<void> save(File file) async {
    final buffer = StringBuffer();
    for (final key in _keyOrder) {
      final value = _getByKey(key);
      buffer.writeln('$key $value');
    }
    await file.writeAsString(buffer.toString());
  }

  String _getByKey(String key) {
    switch (key) {
      case 'folder': return folder;
      case 'driver': return driver;
      case 'skse': return skse.toString();
      case 'skseoff': return skseoff.toString();
      case 'modoff': return modoff.toString();
      case 'modsinit': return modsinit.toString();
      case 'skseforce': return skseforce.toString();
      case 'seforce': return seforce.toString();
      case 'lastpreset': return lastpreset.toString();
      case 'preset': return preset.toString();
      case 'aspect': return aspect.toString();
      case 'res': return res.toString();
      case 'aa': return aa.toString();
      case 'aniso': return aniso.toString();
      case 'texq': return texq.toString();
      case 'shadow': return shadow.toString();
      case 'decals': return decals.toString();
      case 'blur': return blur.toString();
      case 'fade': return fade.toString();
      case 'fxaa': return fxaa.toString();
      case 'dof': return dof.toString();
      case 'fpscap': return fpscap.toString();
      case 'fps': return fps.toString();
      case 'touch': return touch.toString();
      case 'direct_touch': return direct_touch.toString();
      case 'nintendo': return nintendo.toString();
      case 'nativeui': return nativeui.toString();
      case 'noshadow': return noshadow.toString();
      case 'notrees': return notrees.toString();
      case 'nograss': return nograss.toString();
      case 'noweather': return noweather.toString();
      case 'particles': return particles.toString();
      case 'async': return async.toString();
      case 'checkerboard': return checkerboard.toString();
      case 'eofis': return eofis.toString();
      case 'dualmap': return dualmap.toString();
      case 'stickshow': return stickshow.toString();
      case 'gyro': return gyro.toString();
      case 'nostick': return nostick.toString();
      case 'ctxvis2': return ctxvis2.toString();
      case 'nobadge': return nobadge.toString();
      case 'tint': return tint.toString();
      case 'noicons': return noicons.toString();
      case 'nobtnlook': return nobtnlook.toString();
      case 'vtxopt': return vtxopt.toString();
      case 'meshlod': return meshlod.toString();
      case 'devicelock': return devicelock.toString();
      case 'stockaudio': return stockaudio.toString();
      case 'initbarrier': return initbarrier.toString();
      case 'framegen': return framegen.toString();
      case 'cpumode': return cpumode.toString();
      case 'uilang': return uilang.toString();
      case 'lang': return lang.toString();
      case 'cfgv': return cfgv.toString();
      case 'lxwater': return lxwater.toString();
      case 'potato': return potato.toString();
      case 'flat': return flat.toString();
      case 'simp': return simp.toString();
      case 'cullpx': return cullpx.toString();
      case 'wdepth': return wdepth.toString();
      case 'cube': return cube.toString();
      case 'lod': return lod.toString();
      case 'lightlod': return lightlod.toString();
      case 'bilinear': return bilinear.toString();
      case 'fp16': return fp16.toString();
      default: return '';
    }
  }

  // Apply preset defaults (FUN_078a5730 init logic)
  void applyPreset(int p) {
    preset = p;
    lastpreset = p;
    switch (p) {
      case 0: // Extra low
        texq = 0; shadow = 0; aniso = 0; decals = 0; blur = 0; fade = 0;
        particles = 0; async = 0; checkerboard = 0; eofis = 1; fpscap = 1; fps = 0;
        potato = 1; flat = 0; simp = 0; cullpx = 0; wdepth = 0; cube = 0; lod = 1; lightlod = 1; bilinear = 1; fp16 = 1;
        break;
      case 1: // Low
        texq = 0; shadow = 1; aniso = 1; decals = 1; blur = 0; fade = 1;
        particles = 1; async = 0; checkerboard = 0; eofis = 1; fpscap = 1; fps = 0;
        potato = 0; flat = 0; simp = 0; cullpx = 0; wdepth = 0; cube = 0; lod = 1; lightlod = 1; bilinear = 0; fp16 = 1;
        break;
      case 2: // Medium
        texq = 1; shadow = 2; aniso = 2; decals = 2; blur = 1; fade = 2;
        particles = 2; async = 1; checkerboard = 0; eofis = 0; fpscap = 0; fps = 1;
        potato = 0; flat = 0; simp = 0; cullpx = 0; wdepth = 0; cube = 0; lod = 0; lightlod = 0; bilinear = 0; fp16 = 0;
        break;
      case 3: // High
        texq = 2; shadow = 3; aniso = 3; decals = 3; blur = 2; fade = 3;
        particles = 3; async = 1; checkerboard = 0; eofis = 0; fpscap = 0; fps = 1;
        potato = 0; flat = 0; simp = 0; cullpx = 0; wdepth = 0; cube = 0; lod = 0; lightlod = 0; bilinear = 0; fp16 = 0;
        break;
      case 4: // Ultra
        texq = 2; shadow = 3; aniso = 4; decals = 3; blur = 2; fade = 4;
        particles = 3; async = 1; checkerboard = 0; eofis = 0; fpscap = 0; fps = 1;
        potato = 0; flat = 0; simp = 0; cullpx = 0; wdepth = 0; cube = 0; lod = 0; lightlod = 0; bilinear = 0; fp16 = 0;
        break;
      case 5: // Custom — keep current
        break;
    }
  }

  // F57: reference resolution model (FUN_077a6fc4 @R2 0x77a6fc4 + base
  // game settings handler). 14 height candidates @R2 0x2d2608; aspect
  // pairs (16,9),(16,10),(4,3),(21,9) @R2 0x2d25e0; index 4 = "Screen"
  // (native). List = [h0] + each candidate height < h0, where
  //   h0 = min(minDim, (aspectH * maxDim) ~/ aspectW)   [C trunc division]
  //   width = even((height * aspectW) ~/ aspectH)
  // Labels render as "W x H"; max 40 entries.
  static const List<int> kResHeights = [
    1080, 900, 720, 648, 576, 540, 480, 432, 360, 288, 270, 216, 180, 144,
  ];
  static const List<List<int>> kAspectPairs = [
    [16, 9], [16, 10], [4, 3], [21, 9],
  ];

  static List<List<int>> computeResolutions(int aspect, int screenW,
                                            int screenH) {
    if (screenW <= 0 || screenH <= 0) return <List<int>>[];
    final int maxDim = screenW > screenH ? screenW : screenH;
    final int minDim = screenW > screenH ? screenH : screenW;
    int aw, ah;
    if (aspect >= 0 && aspect < kAspectPairs.length) {
      aw = kAspectPairs[aspect][0];
      ah = kAspectPairs[aspect][1];
    } else {
      // "Screen": native dimensions (even max side)
      aw = maxDim;
      ah = minDim;
    }
    int h0 = (ah * maxDim) ~/ aw;
    if (h0 > minDim) h0 = minDim;
    final int w0 = ((h0 * aw) ~/ ah) & ~1;
    final List<List<int>> result = <List<int>>[];
    if (h0 > 0 && w0 > 0) result.add(<int>[w0, h0]);
    for (final int h in kResHeights) {
      if (result.length >= 40) break;
      if (h >= h0) continue; // ref: skip candidates >= h0
      result.add(<int>[((h * aw) ~/ ah) & ~1, h]);
    }
    return result;
  }

  // Ref selection clamp on aspect change: out-of-range selection ->
  // height[0] < 541 -> 0; else first entry (scanning from index 1) with
  // height <= 540; else count-1. Empty list -> count-1 (ref quirk).
  static int clampResSelection(int sel, List<List<int>> resolutions) {
    final int count = resolutions.length;
    if (sel < count) return sel;
    if (count < 1) return count - 1;
    if (resolutions[0][1] < 541) return 0;
    for (int i = 1; i < count; i++) {
      if (resolutions[i][1] <= 540) return i;
    }
    return count - 1;
  }

  // Compute launch extras for SkyrimActivity Intent
  Map<String, Object> computeLaunchExtras({int screenW = 0, int screenH = 0}) {
    // F57: bbW/bbH = selected entry of the reference resolution list
    final resolutions = computeResolutions(aspect, screenW, screenH);
    int w = 1920, h = 1080; // fallback if screen size unknown
    if (resolutions.isNotEmpty) {
      final entry = resolutions[res.clamp(0, resolutions.length - 1)];
      w = entry[0];
      h = entry[1];
    }

    return {
      'game': folder,
      'bbW': w,
      'bbH': h,
      // F76: reference sends ui_touch/ui_nintendo too (FUN_078a18a0 extra
      // list). SkyrimActivity ignores both in the reference and the port —
      // sent for intent parity only. driver_dir/driver_lib are NOT sent:
      // they pointed at the reference's external D3D9 driver; the port has
      // D3D9 built in (the ref skips NULL/empty extras anyway).
      'ui_touch': touch,
      'ui_nintendo': nintendo,
      'ui_native': nativeui,
      // F54: look mode = no-analog control mode (0 Off / 1 Mode 1 / 2 Mode 2,
      // same 0/1/2 domain as touch.cfg's noanalog field).
      'ui_lookmode': nostick,
      'ui_gyro': gyro,
      'ui_fps': fps,
      'ui_ctxvis': ctxvis2,
      'ui_badges': nobadge == 0 ? 1 : 0,
      'ui_tint': tint,
      'ui_icons': noicons == 0 ? 1 : 0,
      'ui_btnlook': nobtnlook == 0 ? 1 : 0,
      // F65: direct touch passthrough to game (0=off, 1=on)
      'ui_direct_touch': direct_touch,
    };
  }
}
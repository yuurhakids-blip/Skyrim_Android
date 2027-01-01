// Parses the master list from a Skyrim plugin (.esp/.esm/.esl) file.
//
// Reference: the 0.60.4 launcher reads each plugin's masters (FUN_078b1c38,
// called from the Data-files handler) so it can validate dependencies — a
// plugin whose master is missing from Data or unticked is itself unticked and
// reported ("X needs Y (not in Data): unticked" / "X needs Y, which is
// unticked"). Masters live in the TES4 header record.
//
// Plugin binary layout (public Bethesda/Creation Engine format):
//   - A plugin starts with a TES4 main record: signature "TES4"
//     (54 45 53 34), then a 24-byte record header
//     { sig[4], dataSize u32, flags u32, formID u32, vcs1 u32,
//       formVersion u16, vcs2 u16 }.
//   - The TES4 payload (dataSize bytes at offset 24) is a sequence of
//     subrecords: { sig[4], size u16 LE, data[size] }.
//   - Each master is a MAST subrecord whose data is a null-terminated
//     filename, followed by an 8-byte DATA subrecord (ignored).
//
// Only the first chunk of the file is read: the TES4 header and master list
// sit at the very start (after HEDR/CNAM/SNAM, ~<=1 KiB), so a 64 KiB window
// is ample and avoids reading multi-hundred-MB plugin bodies.
import 'dart:io';
import 'dart:typed_data';

class PluginFile {
  static const int _chunk = 1 << 16; // 64 KiB

  static Future<List<String>> readMasters(String path) async {
    try {
      final raf = await File(path).open(mode: FileMode.read);
      try {
        final len = await raf.length();
        final readLen = len < _chunk ? len : _chunk;
        final bytes = await raf.read(readLen);
        return mastersFromBytes(bytes);
      } finally {
        await raf.close();
      }
    } catch (_) {
      return <String>[];
    }
  }

  static List<String> mastersFromBytes(Uint8List b) {
    final masters = <String>[];
    if (b.length < 24) return masters;
    // Signature must be "TES4".
    if (b[0] != 0x54 || b[1] != 0x45 || b[2] != 0x53 || b[3] != 0x34) {
      return masters;
    }
    final dataSize = b[4] | (b[5] << 8) | (b[6] << 16) | (b[7] << 24);
    // Cap at what we actually read so a truncated chunk can't overrun.
    var payloadEnd = 24 + dataSize;
    if (payloadEnd > b.length) payloadEnd = b.length;
    if (payloadEnd < 24) return masters;

    int i = 24;
    while (i + 6 <= payloadEnd) {
      final sig = _sig(b, i);
      final size = b[i + 4] | (b[i + 5] << 8);
      if (sig == 'XXXX') {
        // Escape used for >64 KiB subrecords; masters are small — stop.
        break;
      }
      if (size == 0 || i + 6 + size > payloadEnd) break;
      if (sig == 'MAST') {
        final name = _zstring(b, i + 6, i + 6 + size);
        if (name.isNotEmpty) masters.add(name);
      }
      i += 6 + size;
    }
    return masters;
  }

  static String _sig(Uint8List b, int i) =>
      String.fromCharCodes(b.sublist(i, i + 4));

  static String _zstring(Uint8List b, int start, int end) {
    var n = start;
    while (n < end && b[n] != 0) n++;
    return String.fromCharCodes(b.sublist(start, n));
  }
}

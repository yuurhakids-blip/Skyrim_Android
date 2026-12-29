package com.bestrim.skyrim;

import a.i;
import a.m;
import a.n;
import android.os.Handler;
import android.os.SystemClock;
import android.system.Os;
import android.system.OsConstants;
import android.view.View;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.Arrays;
import java.util.HashMap;

public final class b implements Runnable {

        public final /* synthetic */ int f23a;
    public final /* synthetic */ View b;

    public /* synthetic */ b(View view, int i) {
        this.f23a = i;
        this.b = view;
    }

    @Override // java.lang.Runnable
    public final void run() {
        long j = 0;
        int i;
        String[] strArr;
        int i2 = -1;
        int i3;
        Throwable th;
        int iMax = 0;
        int i4 = this.f23a;
        View view = this.b;
        switch (i4) {
            case 0:
                c cVar = (c) view;
                n nVar = cVar.f24a;
                long jB = ((nVar.C || nVar.D) && !cVar.r) ? Native.b() : 0L;
                long j2 = (jB & 4611686018427387904L) == 0 ? 0L : jB;
                if (j2 != cVar.n0) {
                    cVar.n0 = j2;
                    cVar.invalidate();
                }
                Handler handler = cVar.O;
                n nVar2 = cVar.f24a;
                handler.postDelayed(this, (nVar2.C || nVar2.D) ? 120L : 500L);
                return;
            case 1:
                ((c) view).I();
                return;
            case 2:
                c cVar2 = (c) view;
                if (cVar2.a0x == 0) {
                    return;
                }
                long jUptimeMillis = SystemClock.uptimeMillis() - cVar2.a0x;
                Handler handler2 = cVar2.O;
                if (jUptimeMillis < 700) {
                    cVar2.b0 = !cVar2.b0;
                    cVar2.A();
                    float fA = Native.a();
                    if (fA <= 0.0f) {
                        fA = 34.0f;
                    }
                    handler2.postDelayed(this, (long) Math.max(30.0f, Math.min(80.0f, fA * 1.5f)));
                    return;
                }
                if (jUptimeMillis < 950) {
                    cVar2.b0 = false;
                    cVar2.A();
                    handler2.postDelayed(this, (950 - jUptimeMillis) + 1);
                    return;
                } else {
                    cVar2.a0x = 0L;
                    cVar2.b0 = false;
                    cVar2.A();
                    return;
                }
            case 3:
                c cVar3 = (c) view;
                if (cVar3.d0) {
                    m mVar = cVar3.g0;
                    mVar.getClass();
                    long jI = Native.i();
                    int i5 = (int) (jI >>> 32);
                    int i6 = (int) jI;
                    long jUptimeMillis2 = SystemClock.uptimeMillis();
                    File[] fileArrListFiles = new File("/proc/self/task").listFiles();
                    if (fileArrListFiles == null) {
                        j = -1;
                    } else {
                        HashMap map = new HashMap();
                        int length = fileArrListFiles.length;
                        int i7 = 0;
                        long jLongValue = 0;
                        while (true) {
                            HashMap map2 = mVar.h;
                            if (i7 < length) {
                                File file = fileArrListFiles[i7];
                                try {
                                    i = length;
                                    try {
                                        BufferedReader bufferedReader = new BufferedReader(new FileReader(new File(file, "stat")));
                                        try {
                                            String line = bufferedReader.readLine();
                                            String[] strArrSplit = line.substring(line.lastIndexOf(41) + 2).split(" ");
                                            long j3 = Long.parseLong(strArrSplit[11]) + Long.parseLong(strArrSplit[12]);
                                            int i8 = Integer.parseInt(file.getName());
                                            Long l = (Long) map2.get(Integer.valueOf(i8));
                                            if (l != null && j3 - l.longValue() > jLongValue) {
                                                jLongValue = j3 - l.longValue();
                                            }
                                            map.put(Integer.valueOf(i8), Long.valueOf(j3));
                                            bufferedReader.close();
                                            i7++;
                                            length = i;
                                        } catch (Throwable th2) {
                                            try {
                                                bufferedReader.close();
                                                break;
                                            } catch (Throwable th3) {
                                                th2.addSuppressed(th3);
                                            }
                                            throw th2;
                                        }
                                    } catch (Throwable unused) {
                                        continue;
                                    }
                                } catch (Throwable unused2) {
                                    i = length;
                                }
                            } else {
                                map2.clear();
                                map2.putAll(map);
                                j = jLongValue;
                            }
                        }
                    }
                    int iMax2 = Math.max(i5, i6);
                    int i9 = mVar.e;
                    long[] jArr = mVar.b;
                    jArr[i9] = jUptimeMillis2;
                    int[] iArr = mVar.c;
                    iArr[i9] = iMax2;
                    int i10 = (i9 + 1) % 5;
                    mVar.e = i10;
                    int i11 = mVar.d;
                    if (i11 < 5) {
                        mVar.d = i11 + 1;
                    }
                    long j4 = mVar.f10a;
                    if (j4 == 0 || jUptimeMillis2 <= j4) {
                        strArr = null;
                    } else {
                        float f = (jUptimeMillis2 - j4) / 1000.0f;
                        int i12 = ((i10 - mVar.d) + 5) % 5;
                        long j5 = jUptimeMillis2 - jArr[i12];
                        int iRound = j5 > 0 ? Math.round(((iMax2 - iArr[i12]) * 1000.0f) / j5) : 0;
                        int i13 = 100;
                        int iMin = j >= 0 ? Math.min(100, Math.round(((j * 100.0f) / mVar.g) / f)) : -1;
                        String[] strArr2 = {"/sys/class/kgsl/kgsl-3d0/gpu_busy_percentage", "/sys/class/kgsl/kgsl-3d0/gpubusy", "/sys/kernel/gpu/gpu_busy"};
                        int i14 = 0;
                        // Bytecode (b.smali :goto_148): `if (i14 >= 3) goto :cond_1eb`
                        // — the loop is `while (i14 < 3)`, exiting to the i3/j8/statm
                        // region. jadx rendered it as `while (true) { if (i14 < 3) ... }`
                        // with no exit, making the post-loop region unreachable; the
                        // guard is restored here to the loop condition (the inner
                        // `if (i14 < 3)` below is now redundant but harmless).
                        while (i14 < 3) {
                            if (i14 < 3) {
                                try {
                                    try {
                                        BufferedReader bufferedReader2 = new BufferedReader(new FileReader(strArr2[i14]));
                                        try {
                                            String line2 = bufferedReader2.readLine();
                                            try {
                                                if (line2 == null) {
                                                    i13 = i14;
                                                } else {
                                                    try {
                                                        String[] strArrSplit2 = line2.trim().replace("%", "").split("\\s+");
                                                        if (strArrSplit2.length >= 2) {
                                                            try {
                                                                i13 = i14;
                                                                try {
                                                                    long j6 = Long.parseLong(strArrSplit2[0]);
                                                                    long j7 = Long.parseLong(strArrSplit2[1]);
                                                                    if (j7 > 0) {
                                                                        iMax = (int) Math.min(100L, Math.round((j6 * 100.0d) / j7));
                                                                        bufferedReader2.close();
                                                                    }
                                                                    i14 = 100;
                                                                    int i15 = i13 + 1;
                                                                    i13 = i14;
                                                                    i14 = i15;
                                                                } catch (Throwable th4) {
                                                                    th = th4;
                                                                    th = th;
                                                                    i14 = 100;
                                                                    try {
                                                                        bufferedReader2.close();
                                                                        throw th;
                                                                    } catch (Throwable th5) {
                                                                        th.addSuppressed(th5);
                                                                        throw th;
                                                                    }
                                                                }
                                                            } catch (Throwable th6) {
                                                                th = th6;
                                                                i13 = i14;
                                                            }
                                                        } else {
                                                            i13 = i14;
                                                            try {
                                                                i14 = 100;
                                                                try {
                                                                    iMax = Math.max(0, Math.min(100, Integer.parseInt(strArrSplit2[0])));
                                                                    bufferedReader2.close();
                                                                } catch (Throwable th7) {
                                                                    th = th7;
                                                                    th = th;
                                                                    bufferedReader2.close();
                                                                    throw th;
                                                                }
                                                            } catch (Throwable th8) {
                                                                th = th8;
                                                                i14 = 100;
                                                                th = th;
                                                                bufferedReader2.close();
                                                                throw th;
                                                            }
                                                        }
                                                        i2 = iMax;
                                                    } catch (Throwable th9) {
                                                        th = th9;
                                                        i13 = i14;
                                                    }
                                                }
                                                bufferedReader2.close();
                                            } catch (Throwable unused3) {
                                            }
                                            i14 = 100;
                                            int i16 = i13 + 1;
                                            i13 = i14;
                                            i14 = i16;
                                        } catch (Throwable th10) {
                                            th = th10;
                                            int i17 = i14;
                                            i14 = i13;
                                            i13 = i17;
                                        }
                                    } catch (Throwable unused4) {
                                        int i18 = i14;
                                        i14 = i13;
                                        i13 = i18;
                                    }
                                } catch (Throwable unused5) {
                                }
                            } else {
                                i2 = -1;
                            }
                        }
                        long j8 = mVar.f;
                        if (j8 <= 0) {
                            i3 = -1;
                        } else {
                            try {
                                BufferedReader bufferedReader3 = new BufferedReader(new FileReader("/proc/self/statm"));
                                try {
                                    int iMin2 = (int) Math.min(100L, Math.round(((Long.parseLong(bufferedReader3.readLine().trim().split("\\s+")[1]) * Os.sysconf(OsConstants._SC_PAGESIZE)) * 100.0d) / j8));
                                    bufferedReader3.close();
                                    i3 = iMin2;
                                } catch (Throwable th11) {
                                    try {
                                        bufferedReader3.close();
                                        throw th11;
                                    } catch (Throwable th12) {
                                        th11.addSuppressed(th12);
                                        throw th11;
                                    }
                                }
                            } catch (Throwable unused6) {
                                i3 = -1;
                            }
                        }
                        strArr = new String[]{iRound + " FPS", "CPU " + m.a(iMin), "GPU " + m.a(i2), "RAM " + m.a(i3), m.gfxApi(cVar3.f24a.O)};
                    }
                    mVar.f10a = jUptimeMillis2;
                    if (strArr != null && !Arrays.equals(strArr, cVar3.f0)) {
                        cVar3.f0 = strArr;
                        cVar3.invalidate();
                    }
                    cVar3.O.postDelayed(this, 500L);
                    return;
                }
                return;
            default:
                i iVar = (i) view;
                if (iVar.g) {
                    long jK = Native.k();
                    int i19 = (int) (jK >>> 32);
                    int i20 = (int) jK;
                    boolean z = i20 < 0;
                    if (z) {
                        i20 = -i20;
                    }
                    boolean z2 = i20 > 0 && i19 < i20;
                    if (z2 || iVar.h) {
                        iVar.k = i19;
                        iVar.l = i20;
                        iVar.i = z;
                        iVar.h = z2;
                        iVar.invalidate();
                    }
                    if (z2) {
                        iVar.j = true;
                    }
                    iVar.f.postDelayed(this, (z2 || !iVar.j) ? 100L : 500L);
                    return;
                }
                return;
        }
    }
}

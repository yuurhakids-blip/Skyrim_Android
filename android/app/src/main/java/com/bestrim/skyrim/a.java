package com.bestrim.skyrim;

import a.n;
import android.content.Context;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.os.Handler;
import android.os.HandlerThread;
import android.view.WindowManager;

public final class a implements Runnable, SensorEventListener {

        public final n f22a;
    public final float b;
    public final Context c;
    public float e;
    public float f;
    public float g;
    public float h;
    public boolean i;
    public int j;
    public int k;
    public SensorManager l;
    public HandlerThread m;
    public long n;
    public boolean o;
    public volatile boolean p;
    public boolean q;
    public long r;
    public long t;
    public final Object d = new Object();
    public int s = -1;

    public a(Context context, n nVar) {
        this.c = context;
        this.f22a = nVar;
        this.b = context.getResources().getDisplayMetrics().density;
    }

    public final void a() {
        n nVar = this.f22a;
        Native.d(nVar.c, nVar.d, nVar.g == 0);
    }

    public final void b(long j, float f, float f2) {
        boolean z = false;
        if (this.f22a.g == 0) {
            if (Native.f20a && (Native.b & 1) != 0) {
                long jE = Native.e();
                if (jE >= 0 && jE < 300) {
                    z = true;
                }
            }
        }
        if (z) {
            Native.f(j, f, -f2);
            return;
        }
        if (this.f22a.g == 0) {
            Native.f(j, 0.0f, 0.0f);
        }
        synchronized (this.d) {
            this.e += f;
            this.f += f2;
            this.d.notify();
        }
    }

    public final void c(boolean z) {
        Sensor defaultSensor;
        if (z == this.o) {
            return;
        }
        if (this.l == null) {
            this.l = (SensorManager) this.c.getSystemService("sensor");
        }
        SensorManager sensorManager = this.l;
        if (sensorManager == null || (defaultSensor = sensorManager.getDefaultSensor(4)) == null) {
            return;
        }
        if (z) {
            HandlerThread handlerThread = new HandlerThread("SkyGyro", -4);
            this.m = handlerThread;
            handlerThread.start();
            this.n = 0L;
            this.l.registerListener(this, defaultSensor, 5000, new Handler(this.m.getLooper()));
        } else {
            this.l.unregisterListener(this);
            HandlerThread handlerThread2 = this.m;
            if (handlerThread2 != null) {
                handlerThread2.quitSafely();
            }
            this.m = null;
        }
        this.o = z;
    }

    public final void d(boolean z) {
        synchronized (this.d) {
            this.k = Math.max(0, this.k + (z ? 1 : -1));
        }
    }

    @Override // android.hardware.SensorEventListener
    public final void onAccuracyChanged(Sensor sensor, int i) {
    }

    @Override // android.hardware.SensorEventListener
    public final void onSensorChanged(SensorEvent sensorEvent) {
        int rotation;
        if (sensorEvent.sensor.getType() != 4) {
            return;
        }
        long j = sensorEvent.timestamp;
        long j2 = this.n;
        if (j2 == 0) {
            this.n = j;
            return;
        }
        float f = (j - j2) / 1.0E9f;
        this.n = j;
        if (f <= 0.0f || f > 0.1f) {
            return;
        }
        if (this.f22a.h == 2) {
            synchronized (this.d) {
                if (this.k == 0) {
                    return;
                }
            }
        }
        if (this.s < 0 || j - this.t > 500000000) {
            try {
                rotation = ((WindowManager) this.c.getSystemService("window")).getDefaultDisplay().getRotation();
            } catch (Throwable unused) {
                rotation = 1;
            }
            this.s = rotation;
            this.t = j;
        }
        float[] fArr = sensorEvent.values;
        float f2 = fArr[0];
        float f3 = fArr[1];
        int i = this.s;
        if (i != 1) {
            if (i == 2) {
                f2 = -f2;
                f3 = -f3;
            } else if (i == 3) {
                f2 = -f2;
            }
            float f4 = f2;
            f2 = f3;
            f3 = f4;
        } else {
            f3 = -f3;
        }
        if (Math.abs(f2) < 0.012f) {
            f2 = 0.0f;
        }
        if (Math.abs(f3) < 0.012f) {
            f3 = 0.0f;
        }
        n nVar = this.f22a;
        float f5 = nVar.i * 1270.0f * f;
        float f6 = (-f2) * f5 * (nVar.j ? -1.0f : 1.0f);
        float f7 = (-f3) * f5 * (nVar.k ? -1.0f : 1.0f) * (nVar.f ? -1.0f : 1.0f);
        if (f6 == 0.0f && f7 == 0.0f) {
            return;
        }
        b(System.nanoTime(), f6, f7);
    }

    /* JADX WARN: Code restructure failed: missing block: B:38:0x00ba, code lost:
    
        r12 = java.lang.System.nanoTime();
        r14 = r18.r;
     */
    /* JADX WARN: Code restructure failed: missing block: B:39:0x00c4, code lost:
    
        if (r14 != 0) goto L41;
     */
    /* JADX WARN: Code restructure failed: missing block: B:40:0x00c6, code lost:
    
        r1 = 3.0f;
     */
    /* JADX WARN: Code restructure failed: missing block: B:41:0x00c9, code lost:
    
        r1 = (r12 - r14) / 1000000.0f;
     */
    /* JADX WARN: Code restructure failed: missing block: B:42:0x00cd, code lost:
    
        r18.r = r12;
        r1 = java.lang.Math.max(1.0f, java.lang.Math.min(r1, 20.0f));
        r6 = (r6 / r1) / 3.5f;
        r11 = (r11 / r1) / 3.5f;
        r1 = (float) java.lang.Math.sqrt((r11 * r11) + (r6 * r6));
     */
    /* JADX WARN: Code restructure failed: missing block: B:43:0x00ee, code lost:
    
        if (r1 <= 0.01f) goto L45;
     */
    /* JADX WARN: Code restructure failed: missing block: B:44:0x00f0, code lost:
    
        r2 = java.lang.Math.min(1.0f, (java.lang.Math.min(r1, 1.0f) * 0.78f) + 0.22f);
        r5 = java.lang.Math.round(((r6 / r1) * r2) * 32767.0f);
        r1 = java.lang.Math.round((((-r11) / r1) * r2) * 32767.0f);
     */
    /* JADX WARN: Code restructure failed: missing block: B:45:0x0113, code lost:
    
        r1 = 0;
        r5 = 0;
     */
    /* JADX WARN: Code restructure failed: missing block: B:47:0x0117, code lost:
    
        if (r18.p == false) goto L49;
     */
    /* JADX WARN: Code restructure failed: missing block: B:48:0x0119, code lost:
    
        r18.q = false;
     */
    /* JADX WARN: Code restructure failed: missing block: B:49:0x011c, code lost:
    
        if (r5 != 0) goto L51;
     */
    /* JADX WARN: Code restructure failed: missing block: B:50:0x011e, code lost:
    
        if (r1 == 0) goto L52;
     */
    /* JADX WARN: Code restructure failed: missing block: B:51:0x0120, code lost:
    
        r8 = true;
     */
    /* JADX WARN: Code restructure failed: missing block: B:52:0x0121, code lost:
    
        r18.q = r8;
        com.bestrim.skyrim.Pad.i(r5, r1);
     */
    /* JADX WARN: Code restructure failed: missing block: B:53:0x0126, code lost:
    
        java.util.concurrent.locks.LockSupport.parkNanos(3000000);
        r1 = r9;
     */
    @Override // java.lang.Runnable
    public final void run() {
        try {
            android.os.Process.setThreadPriority(-8);
        } catch (Throwable ignored) {
        }

        long frameTime = System.nanoTime();
        final int runId;
        synchronized (this.d) {
            runId = this.j;
        }
        while (true) {
            synchronized (this.d) {
                if (!this.i || this.j != runId) {
                    return;
                }
                this.g += this.e;
                this.h += this.f;
                this.e = 0.0f;
                this.f = 0.0f;
                if (Math.abs(this.g) < 0.01f && Math.abs(this.h) < 0.01f) {
                    this.h = 0.0f;
                    this.g = 0.0f;
                    if (this.q) {
                        this.q = false;
                        if (!this.p) {
                            Pad.i(0, 0);
                        }
                    }
                    try {
                        this.d.wait(250L);
                    } catch (InterruptedException ignored) {
                        return;
                    }
                    frameTime = System.nanoTime();
                    continue;
                }

                long now = System.nanoTime();
                float elapsedMs = (now - frameTime) / 1_000_000.0f;
                float smoothMs = Math.max(this.f22a.c, 30.0f);
                float alpha = 1.0f - (float) Math.exp(-Math.max(elapsedMs, 0.1f) / smoothMs);
                float smoothedX = this.g * alpha;
                float smoothedY = this.h * alpha;
                if (Math.abs(this.g - smoothedX) < 0.05f) {
                    smoothedX = this.g;
                }
                if (Math.abs(this.h - smoothedY) < 0.05f) {
                    smoothedY = this.h;
                }
                this.g -= smoothedX;
                this.h -= smoothedY;
                frameTime = now;
                long previous = this.r;
                elapsedMs = previous == 0L ? 3.0f : (now - previous) / 1_000_000.0f;
                this.r = now;
                elapsedMs = Math.max(1.0f, Math.min(elapsedMs, 20.0f));
                smoothedX = (smoothedX / elapsedMs) / 3.5f;
                smoothedY = (smoothedY / elapsedMs) / 3.5f;
                float magnitude = (float) Math.sqrt((smoothedX * smoothedX) + (smoothedY * smoothedY));
                int axisX = 0;
                int axisY = 0;
                if (magnitude > 0.01f) {
                    float strength = Math.min(1.0f, (Math.min(magnitude, 1.0f) * 0.78f) + 0.22f);
                    axisX = Math.round((smoothedX / magnitude) * strength * 32767.0f);
                    axisY = Math.round((-smoothedY / magnitude) * strength * 32767.0f);
                }
                if (this.p) {
                    this.q = false;
                } else {
                    this.q = axisX != 0 || axisY != 0;
                    Pad.i(axisX, axisY);
                }
            }
            java.util.concurrent.locks.LockSupport.parkNanos(3_000_000L);
        }
    }
}

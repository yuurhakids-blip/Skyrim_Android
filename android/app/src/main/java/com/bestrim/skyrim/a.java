package com.bestrim.skyrim;

import android.content.Context;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.os.HandlerThread;

/**
 * Look: look-around controls (Runnable + SensorEventListener).
 * Reference smali: com.tj.skyrim.a (fields: a:n b:F c:Context d:Object e:F f:F g:F h:F i:Z j:I k:I l:SensorManager m:HandlerThread n:J o:Z p:Z q:Z r:J s:I t:J)
 */
public final class a implements Runnable, SensorEventListener {
    public final n a;
    public float b;
    public final Context c;
    public final Object d = new Object();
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
    public int s;
    public long t;

    public a(Context ctx, n cfg) {
        this.c = ctx;
        this.a = cfg;
        this.l = (SensorManager) ctx.getSystemService(Context.SENSOR_SERVICE);
        synchronized (d) { s = -1; }
        b = ctx.getResources().getDisplayMetrics().density;
        h = 0;
    }

    public void a() {
        /* resume look tracking */
        synchronized (d) {
            i = true;
        }
    }

    public void c(boolean run) {
        synchronized (d) {
            i = run;
            d.notify();
        }
    }

    public void run() {
        /* look loop: read sensors, accumulate dx/dy, call Native.d/nLookPush */
        while (true) {
            synchronized (d) {
                if (!i) {
                    try { d.wait(); } catch (InterruptedException ignored) {}
                }
            }
            if (!i) break;
            try { Thread.sleep(16); } catch (InterruptedException ignored) {}
        }
    }

    @Override
    public void onSensorChanged(SensorEvent event) {
        if (event.sensor.getType() == Sensor.TYPE_GYROSCOPE_UNCALIBRATED
                || event.sensor.getType() == Sensor.TYPE_GYROSCOPE) {
            float x = event.values[0];
            float y = event.values[1];
            g = x;
            h = y;
            Native.d(x, y, true);
        }
    }

    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {}
}

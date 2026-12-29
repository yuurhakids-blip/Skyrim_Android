package a;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Iterator;
import org.json.JSONArray;
import org.json.JSONObject;

public final class n {
    public boolean A;
    public boolean B;
    public boolean C;
    public boolean D;
    public boolean E;
    public boolean F;
    public boolean G;
    public int H;
    public boolean I;
    public boolean J;
    public boolean K;
    public int L;
    public int M;
    public final ArrayList<a> N;
    public final File O;
    public JSONObject P;

        public float f11a;
    public float b;
    public float c;
    public float d;
    public boolean directTouch;
    public float e;
    public boolean f;
    public int g;
    public int h;
    public float i;
    public boolean j;
    public boolean k;
    public int l;
    public int m;
    public float n;
    public float o;
    public boolean p;
    public float q;
    public float r;
    public float s;
    public boolean t;
    public boolean u;
    public boolean v;
    public float w;
    public boolean x;
    public boolean y;
    public boolean z;

    /* JADX WARN: Code duplicated, block: B:63:0x0389  */
    /* JADX WARN: Code duplicated, block: B:66:0x0390  */
    /* JADX WARN: Code duplicated, block: B:68:0x0396  */
    /* JADX WARN: Code duplicated, block: B:69:0x03a0  */
    /* JADX WARN: Code duplicated, block: B:71:0x03aa  */
    /* JADX WARN: Code duplicated, block: B:73:0x0408  */
    /* JADX WARN: Code duplicated, block: B:80:0x0425  */
    /* JADX WARN: Code duplicated, block: B:82:0x042d  */
    /* JADX WARN: Code duplicated, block: B:89:0x0452  */
    /* JADX WARN: Code duplicated, block: B:91:0x0460 A[ORIG_RETURN, RETURN] */
    public n(String str) throws Throwable {
        JSONArray jSONArray;
        ArrayList arrayList;
        String str2;
        String str3;
        String str4;
        JSONArray jSONArray2;
        int i;
        JSONObject jSONObjectOptJSONObject;
        a aVarA;
        String str5;
        String str6;
        String str7;
        ArrayList arrayList2;
        a aVarC;
        Object[] objArr;
        this.f11a = 1.0f;
        this.b = 0.9f;
        this.c = 8.0f;
        this.d = 8.0f;
        this.e = 0.0f;
        int i2 = 0;
        this.f = false;
        this.g = 0;
        this.h = 0;
        this.i = 1.0f;
        this.j = false;
        this.k = false;
        this.l = -1;
        this.m = -1;
        this.n = 0.55f;
        this.o = 1.0f;
        this.p = false;
        this.q = 0.06f;
        this.r = 0.2f;
        this.s = 0.42f;
        this.t = false;
        this.u = false;
        this.v = true;
        this.w = 0.0f;
        this.x = true;
        this.y = false;
        this.z = false;
        this.A = false;
        this.B = true;
        this.C = true;
        this.D = false;
        this.E = true;
        this.F = false;
        this.G = true;
        this.H = 0;
        this.I = true;
        this.J = false;
        this.K = true;
        this.L = -1;
        this.M = -1;
        ArrayList arrayList3 = new ArrayList();
        this.N = arrayList3;
        File file = str == null ? null : new File(new File(str, "port"), "touch.xml");
        this.O = file;
        arrayList3.clear();
        arrayList3.addAll(a.b());
        JSONObject jSONObjectB = b(file);
        if (jSONObjectB == null && file != null) {
            boolean zIsFile = file.isFile();
            JSONObject jSONObjectB2 = b(d(".bak"));
            if (zIsFile) {
                File fileD = d(".bad");
                fileD.delete();
                file.renameTo(fileD);
            }
            jSONObjectB = jSONObjectB2;
        }
        if (jSONObjectB == null) {
            return;
        }
        this.P = jSONObjectB;
        this.f11a = (float) jSONObjectB.optDouble("lookSens", this.f11a);
        this.b = (float) jSONObjectB.optDouble("lookVRatio", this.b);
        this.c = (float) jSONObjectB.optDouble("lookSmooth3", this.c);
        this.d = (float) jSONObjectB.optDouble("lookMax", this.d);
        this.e = (float) jSONObjectB.optDouble("lookAccel", this.e);
        this.f = jSONObjectB.optBoolean("invertY", this.f);
        this.g = jSONObjectB.optInt("lookMode3", this.g);
        this.h = jSONObjectB.optInt("gyroMode", this.h);
        this.l = jSONObjectB.optInt("launcherGyro", this.l);
        this.m = jSONObjectB.optInt("launcherLook", this.m);
        this.i = (float) jSONObjectB.optDouble("gyroSens", this.i);
        this.j = jSONObjectB.optBoolean("gyroInvX", this.j);
        this.k = jSONObjectB.optBoolean("gyroInvY", this.k);
        this.n = (float) jSONObjectB.optDouble("opacity", this.n);
        this.o = (float) jSONObjectB.optDouble("scale", this.o);
        this.p = jSONObjectB.optBoolean("floatingStick", this.p);
        this.q = (float) jSONObjectB.optDouble("stickDead", this.q);
        this.r = (float) jSONObjectB.optDouble("stickAntiDead", this.r);
        this.s = (float) jSONObjectB.optDouble("stickZone", this.s);
        this.t = jSONObjectB.optBoolean("autoSprint", this.t);
        this.u = jSONObjectB.optBoolean("slide", this.u);
        this.v = jSONObjectB.optBoolean("haptics", this.v);
        this.w = (float) jSONObjectB.optDouble("palmDp", this.w);
        this.x = jSONObjectB.optBoolean("hideWithPad", this.x);
        this.directTouch = jSONObjectB.optBoolean("directTouch", this.directTouch);
        this.y = jSONObjectB.optBoolean("edgeGuard", this.y);
        this.z = jSONObjectB.optBoolean("menuStick", this.z);
        this.A = jSONObjectB.optBoolean("sprintJump", this.A);
        this.B = jSONObjectB.optBoolean("fitMenus", this.B);
        this.C = jSONObjectB.optBoolean("icons", this.C);
        this.H = jSONObjectB.optInt("gridDp", this.H);
        this.D = jSONObjectB.optBoolean("ctxVis2", this.D);
        this.E = jSONObjectB.optBoolean("badges", this.E);
        this.F = jSONObjectB.optBoolean("colourTint", this.F);
        this.G = jSONObjectB.optBoolean("btnLook", this.G);
        this.I = jSONObjectB.optBoolean("showFps", this.I);
        this.J = jSONObjectB.optBoolean("fpsFull", this.J);
        this.K = jSONObjectB.optBoolean("controlsHidden", this.K);
        this.L = jSONObjectB.optInt("launcherFps", this.L);
        this.M = jSONObjectB.optInt("launcherTouch", this.M);
        JSONArray jSONArrayOptJSONArray = jSONObjectB.optJSONArray("layout_v1");
        String str8 = "d";
        String str9 = "y";
        String str10 = "cu";
        if (jSONArrayOptJSONArray != null) {
            int i3 = 0;
            int i4 = 0;
            while (true) {
                if (i4 >= jSONArrayOptJSONArray.length()) {
                    jSONArray = jSONArrayOptJSONArray;
                    arrayList = arrayList3;
                    str2 = str8;
                    str3 = str9;
                    str4 = str10;
                    if (i3 < 10) {
                        i2 = 0;
                        break;
                    } else {
                        i2 = 1;
                        break;
                    }
                }
                JSONObject jSONObjectOptJSONObject2 = jSONArrayOptJSONArray.optJSONObject(i4);
                if (jSONObjectOptJSONObject2 != null) {
                    if (jSONObjectOptJSONObject2.optInt(str10, i2) == 0) {
                        String strOptString = jSONObjectOptJSONObject2.optString("id");
                        Object[][] objArr2 = a.v;
                        jSONArray = jSONArrayOptJSONArray;
                        while (true) {
                            if (i2 >= 27) {
                                arrayList = arrayList3;
                                objArr = null;
                                break;
                            }
                            objArr = objArr2[i2];
                            arrayList = arrayList3;
                            if (objArr[0].equals(strOptString)) {
                                break;
                            }
                            i2++;
                            arrayList3 = arrayList;
                        }
                        if (objArr != null && Math.abs(jSONObjectOptJSONObject2.optDouble("x", -1.0d) - ((double) ((Float) objArr[1]).floatValue())) <= 0.003d && Math.abs(jSONObjectOptJSONObject2.optDouble(str9, -1.0d) - ((double) ((Float) objArr[2]).floatValue())) <= 0.003d) {
                            str4 = str10;
                            str2 = str8;
                            str3 = str9;
                            if (Math.abs(jSONObjectOptJSONObject2.optDouble(str8, -1.0d) - ((double) ((Float) objArr[3]).floatValue())) <= 0.6d && ("gear".equals(strOptString) || "hide".equals(strOptString) || jSONObjectOptJSONObject2.optBoolean("v", true) == ((Boolean) objArr[4]).booleanValue())) {
                                i3++;
                            }
                        } else {
                            str2 = str8;
                            str3 = str9;
                            str4 = str10;
                        }
                        i2 = 0;
                        break;
                    }
                    jSONArray = jSONArrayOptJSONArray;
                    arrayList = arrayList3;
                    str2 = str8;
                    str3 = str9;
                    str4 = str10;
                    break;
                }
                jSONArray = jSONArrayOptJSONArray;
                arrayList = arrayList3;
                str2 = str8;
                str3 = str9;
                str4 = str10;
                i4++;
                jSONArrayOptJSONArray = jSONArray;
                str8 = str2;
                arrayList3 = arrayList;
                str10 = str4;
                str9 = str3;
                i2 = 0;
            }
            jSONArray2 = i2 != 0 ? null : jSONArray2;
            if (jSONArray2 != null) {
                i = 0;
                while (i < jSONArray2.length()) {
                    jSONObjectOptJSONObject = jSONArray2.optJSONObject(i);
                    if (jSONObjectOptJSONObject == null) {
                        str5 = str2;
                        str7 = str3;
                    } else {
                        aVarA = a(jSONObjectOptJSONObject.optString("id"));
                        if (aVarA != null) {
                            aVarA.j = a.a((float) jSONObjectOptJSONObject.optDouble("x", aVarA.j), 0.0f, 1.0f);
                            str7 = str3;
                            aVarA.k = a.a((float) jSONObjectOptJSONObject.optDouble(str7, aVarA.k), 0.0f, 1.0f);
                            str5 = str2;
                            aVarA.l = a.a((float) jSONObjectOptJSONObject.optDouble(str5, aVarA.l), 24.0f, 260.0f);
                            aVarA.m = a.a((float) jSONObjectOptJSONObject.optDouble("o", aVarA.m), 0.0f, 1.0f);
                            aVarA.n = jSONObjectOptJSONObject.optBoolean("v", aVarA.n);
                            aVarA.o = jSONObjectOptJSONObject.optBoolean("tg", aVarA.o);
                            if (aVarA.q) {
                                aVarA.p = jSONObjectOptJSONObject.optBoolean("lk", aVarA.p);
                            }
                            if ("gear".equals(aVarA.f0a) || "hide".equals(aVarA.f0a)) {
                                aVarA.n = true;
                            }
                        } else {
                            str5 = str2;
                            str6 = str4;
                            str7 = str3;
                            if (jSONObjectOptJSONObject.optInt(str6, 0) == 0 && (aVarC = a.c(jSONObjectOptJSONObject)) != null && a(aVarC.f0a) == null) {
                                arrayList2 = arrayList;
                                arrayList2.add(aVarC);
                            } else {
                                arrayList2 = arrayList;
                            }
                        }
                        i++;
                        arrayList = arrayList2;
                        str3 = str7;
                        str2 = str5;
                        str4 = str6;
                    }
                    arrayList2 = arrayList;
                    str6 = str4;
                    i++;
                    arrayList = arrayList2;
                    str3 = str7;
                    str2 = str5;
                    str4 = str6;
                }
            }
        }
        jSONArray = jSONArrayOptJSONArray;
        arrayList = arrayList3;
        str2 = "d";
        str3 = "y";
        str4 = "cu";
        jSONArray2 = jSONArray;
        if (jSONArray2 != null) {
            i = 0;
            while (i < jSONArray2.length()) {
                jSONObjectOptJSONObject = jSONArray2.optJSONObject(i);
                if (jSONObjectOptJSONObject == null) {
                    str5 = str2;
                    str7 = str3;
                } else {
                    aVarA = a(jSONObjectOptJSONObject.optString("id"));
                    if (aVarA != null) {
                        aVarA.j = a.a((float) jSONObjectOptJSONObject.optDouble("x", aVarA.j), 0.0f, 1.0f);
                        str7 = str3;
                        aVarA.k = a.a((float) jSONObjectOptJSONObject.optDouble(str7, aVarA.k), 0.0f, 1.0f);
                        str5 = str2;
                        aVarA.l = a.a((float) jSONObjectOptJSONObject.optDouble(str5, aVarA.l), 24.0f, 260.0f);
                        aVarA.m = a.a((float) jSONObjectOptJSONObject.optDouble("o", aVarA.m), 0.0f, 1.0f);
                        aVarA.n = jSONObjectOptJSONObject.optBoolean("v", aVarA.n);
                        aVarA.o = jSONObjectOptJSONObject.optBoolean("tg", aVarA.o);
                        if (aVarA.q) {
                            aVarA.p = jSONObjectOptJSONObject.optBoolean("lk", aVarA.p);
                        }
                        if ("gear".equals(aVarA.f0a)) {
                            aVarA.n = true;
                        } else {
                            aVarA.n = true;
                        }
                    } else {
                        str5 = str2;
                        str6 = str4;
                        str7 = str3;
                        if (jSONObjectOptJSONObject.optInt(str6, 0) == 0) {
                            arrayList2 = arrayList;
                        } else {
                            arrayList2 = arrayList;
                        }
                    }
                    i++;
                    arrayList = arrayList2;
                    str3 = str7;
                    str2 = str5;
                    str4 = str6;
                }
                arrayList2 = arrayList;
                str6 = str4;
                i++;
                arrayList = arrayList2;
                str3 = str7;
                str2 = str5;
                str4 = str6;
            }
        }
    }

    public static JSONObject b(File file) throws Throwable {
        FileInputStream fileInputStream;
        FileInputStream fileInputStream2 = null;
        if (file != null && file.isFile()) {
            try {
                fileInputStream = new FileInputStream(file);
                try {
                    int length = (int) file.length();
                    byte[] bArr = new byte[length];
                    int i = 0;
                    while (i < length) {
                        int i2 = fileInputStream.read(bArr, i, length - i);
                        if (i2 <= 0) {
                            break;
                        }
                        i += i2;
                    }
                    JSONObject jSONObject = new JSONObject(new String(bArr, 0, i, "UTF-8"));
                    try {
                        fileInputStream.close();
                    } catch (Exception unused) {
                    }
                    return jSONObject;
                } catch (Exception unused2) {
                    if (fileInputStream != null) {
                        try {
                            fileInputStream.close();
                        } catch (Exception unused3) {
                        }
                    }
                    return null;
                } catch (Throwable th) {
                    th = th;
                    fileInputStream2 = fileInputStream;
                    if (fileInputStream2 != null) {
                        try {
                            fileInputStream2.close();
                        } catch (Exception unused4) {
                        }
                    }
                    throw th;
                }
            } catch (Exception unused5) {
                fileInputStream = null;
            } catch (Throwable th2) {
                th = th2;
            }
        }
        return null;
    }

    public final a a(String str) {
        for (a aVar : this.N) {
            if (aVar.f0a.equals(str)) {
                return aVar;
            }
        }
        return null;
    }

    public final void c() throws Throwable {
        if (this.O == null) {
            return;
        }
        try {
            JSONObject jSONObject = this.P != null ? new JSONObject(this.P.toString()) : new JSONObject();
            jSONObject.put("lookSens", this.f11a);
            jSONObject.put("lookVRatio", this.b);
            jSONObject.put("lookSmooth3", this.c);
            jSONObject.put("lookMax", this.d);
            jSONObject.put("lookAccel", this.e);
            jSONObject.put("invertY", this.f);
            jSONObject.put("lookMode3", this.g);
            jSONObject.put("gyroMode", this.h);
            jSONObject.put("launcherGyro", this.l);
            jSONObject.put("launcherLook", this.m);
            jSONObject.put("gyroSens", this.i);
            jSONObject.put("gyroInvX", this.j);
            jSONObject.put("gyroInvY", this.k);
            jSONObject.put("opacity", this.n);
            jSONObject.put("scale", this.o);
            jSONObject.put("floatingStick", this.p);
            jSONObject.put("stickDead", this.q);
            jSONObject.put("stickAntiDead", this.r);
            jSONObject.put("stickZone", this.s);
            jSONObject.put("autoSprint", this.t);
            jSONObject.put("slide", this.u);
            jSONObject.put("haptics", this.v);
            jSONObject.put("palmDp", this.w);
            jSONObject.put("hideWithPad", this.x);
            jSONObject.put("directTouch", this.directTouch);
            jSONObject.put("edgeGuard", this.y);
            jSONObject.put("menuStick", this.z);
            jSONObject.put("sprintJump", this.A);
            jSONObject.put("fitMenus", this.B);
            jSONObject.put("icons", this.C);
            jSONObject.put("gridDp", this.H);
            jSONObject.put("ctxVis2", this.D);
            jSONObject.put("badges", this.E);
            jSONObject.put("colourTint", this.F);
            jSONObject.put("btnLook", this.G);
            jSONObject.put("showFps", this.I);
            jSONObject.put("fpsFull", this.J);
            jSONObject.put("controlsHidden", this.K);
            jSONObject.put("launcherFps", this.L);
            jSONObject.put("launcherTouch", this.M);
            JSONArray jSONArray = new JSONArray();
            Iterator it = this.N.iterator();
            while (it.hasNext()) {
                jSONArray.put(((a) it.next()).g());
            }
            jSONObject.put("layout_v1", jSONArray);
            e(jSONObject.toString());
        } catch (Exception unused) {
        }
    }

    public final File d(String str) {
        return new File(this.O.getPath() + str);
    }

    public final void e(String str) throws Throwable {
        File file = this.O;
        File parentFile = file.getParentFile();
        if (parentFile != null && !parentFile.isDirectory()) {
            parentFile.mkdirs();
        }
        File fileD = d(".tmp");
        FileOutputStream fileOutputStream = null;
        try {
            FileOutputStream fileOutputStream2 = new FileOutputStream(fileD);
            try {
                fileOutputStream2.write(str.getBytes("UTF-8"));
                fileOutputStream2.flush();
                try {
                    fileOutputStream2.getFD().sync();
                } catch (Exception unused) {
                }
                try {
                    fileOutputStream2.close();
                } catch (Exception unused2) {
                }
                if (file.isFile() && b(file) != null) {
                    File fileD2 = d(".bak");
                    fileD2.delete();
                    file.renameTo(fileD2);
                }
                if (!fileD.renameTo(file)) {
                    file.delete();
                    if (!fileD.renameTo(file)) {
                        throw new IOException("touch.xml not replaced");
                    }
                }
                this.P = new JSONObject(str);
            } catch (Throwable th) {
                th = th;
                fileOutputStream = fileOutputStream2;
                if (fileOutputStream != null) {
                    try {
                        fileOutputStream.close();
                    } catch (Exception unused3) {
                    }
                }
                throw th;
            }
        } catch (Throwable th2) {
            th = th2;
        }
    }
}

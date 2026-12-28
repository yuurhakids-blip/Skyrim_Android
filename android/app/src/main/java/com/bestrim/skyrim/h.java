package com.bestrim.skyrim;

import android.content.Context;
import android.content.ContextThemeWrapper;
import android.content.res.AssetManager;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.CheckBox;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import com.bestrim.skyrim.a.g;

/**
 * Panel: settings panel view.
 * Reference smali: La/h (extends FrameLayout)
 *   fields: a:La/n (Cfg), b:La/g (callback), c:LinearLayout, d:ScrollView
 *   static: e:[String] tabs {"Gyro","Controls","Layout","Look"}, f:int tab index
 *
 * Nordic theme restyle matching skyrim_gfx-1.9.2b.apk design/mockup/*.html
 * Design tokens:
 *   bg     #101216  background
 *   text   #E6E1D3  labels
 *   muted  #A8A293  notes, footer
 *   value  #D9C489  selected values
 *   gold   #C9A961  accents, arrows, Play
 *   frost  #6F8FA3  Continue border
 *   frame  #6F6A5C  double border, rules
 *   divider #2B2E33 row separators
 *   ready  #A9CF8E  Ready status
 *
 * Fonts: Cinzel 600 (titles/tabs/buttons), Jost 400/500 (rows)
 *   Bundle TTFs in assets/fonts/; fall back to system sans-serif if absent.
 */
public final class h extends FrameLayout {
    /* ---- Nordic color tokens ---- */
    public static final int COLOR_BG     = 0xFF101216;
    public static final int COLOR_TEXT   = 0xFFE6E1D3;
    public static final int COLOR_MUTED  = 0xFFA8A293;
    public static final int COLOR_VALUE  = 0xFFD9C489;
    public static final int COLOR_GOLD   = 0xFFC9A961;
    public static final int COLOR_FROST  = 0xFF6F8FA3;
    public static final int COLOR_FRAME  = 0xFF6F6A5C;
    public static final int COLOR_DIVIDER= 0xFF2B2E33;
    public static final int COLOR_READY  = 0xFFA9CF8E;

    public static final String[] e = { "Gyro", "Controls", "Layout", "Look" };
    public static int f = 0;

    public Paint A = new Paint();
    public Paint B = new Paint();
    public Paint C = new Paint();
    public Paint D = new Paint();
    public Paint E = new Paint();
    public android.graphics.RectF F = new android.graphics.RectF();
    public android.graphics.RectF G = new android.graphics.RectF();
    public android.graphics.Rect H = new android.graphics.Rect();
    public int I;
    public int J;
    public int K;
    public int L;
    public int M;
    public int N;
    public int O;
    public int P;
    public int Q;
    public int R;
    public int S;
    public int T;
    public int U;
    public int V;
    public int W;
    public int a;
    public int b;
    public int c;
    public int d;
    public int ee;
    public int f2;
    public int g;
    public boolean h;
    public boolean i;
    public boolean j;
    public boolean k;
    public boolean l;
    public boolean m;
    public boolean n;
    public boolean o;
    public boolean p;
    public boolean q;
    public boolean r;
    public boolean s;
    public boolean t;
    public boolean u;
    public boolean v;
    public boolean w;
    public boolean x;
    public boolean y;
    public boolean z;

    public final n a_cfg;
    public final com.bestrim.skyrim.a.g b_cb;
    public final ScrollView d_scroll;
    public final LinearLayout c_layout;      // root scroll content
    public final LinearLayout content_files; // Files tab content
    public final LinearLayout content_graphics; // Graphics tab content
    public final LinearLayout content_input;  // Input/Output tab content
    public int activeTab = 0; // 0=Files, 1=Graphics, 2=Input/Output

    public h(Context context) {
        this(context, null, null);
    }

    public h(ContextThemeWrapper context, n cfg, g callback) {
        super(context);
        this.a_cfg = cfg;
        this.b_cb = callback;

        setBackgroundColor(COLOR_BG);
        setWillNotDraw(false);
        setClickable(true);

        /* Outer scroll container */
        d_scroll = new ScrollView(context);
        d_scroll.setVerticalScrollBarEnabled(false);
        d_scroll.setClipToPadding(false);
        addView(d_scroll, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT));

        /* Inner content column */
        c_layout = new LinearLayout(context);
        c_layout.setOrientation(LinearLayout.VERTICAL);
        d_scroll.addView(c_layout, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        buildSettingsUI();
        setVisibility(View.INVISIBLE);
    }

    /* ---- Theme helpers ---- */

    private static float dp(Context ctx, float dp) {
        return dp * ctx.getResources().getDisplayMetrics().density;
    }

    private static Typeface fontCinzel(Context ctx) {
        AssetManager am = contextAssets(ctx);
        if (am != null) {
            try {
                return Typeface.createFromAsset(am, "fonts/Cinzel-Bold.ttf");
            } catch (Exception ignored) {}
        }
        return Typeface.create("sans-serif", Typeface.BOLD);
    }

    private static Typeface fontJost(Context ctx, boolean bold) {
        AssetManager am = contextAssets(ctx);
        if (am != null) {
            try {
                return Typeface.createFromAsset(am,
                    bold ? "fonts/Jost-Bold.ttf" : "fonts/Jost-Regular.ttf");
            } catch (Exception ignored) {}
        }
        return Typeface.create("sans-serif", bold ? Typeface.BOLD : Typeface.NORMAL);
    }

    private static AssetManager contextAssets(Context ctx) {
        try {
            return ctx.getAssets();
        } catch (Exception ignored) {
            return null;
        }
    }

    /* ---- Public API ---- */

    /**
     * Open settings panel (called by SkyrimActivity.openSettings).
     */
    public void a() {
        buildSettingsUI();
        setVisibility(VISIBLE);
        bringToFront();
        invalidate();
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        int w = getWidth();
        int h = getHeight();
        if (w <= 0 || h <= 0) return;
        canvas.drawColor(COLOR_BG);
    }

    @Override
    public boolean onTouchEvent(MotionEvent ev) {
        return true; // consume touch so it does not leak to game
    }

    /* ----------------------------------------------------------------
     * buildSettingsUI: construct the full Nordic settings UI matching
     * skyrim_gfx-1.9.2b.apk design/mockup/*.html
     * ---------------------------------------------------------------- */
    public void buildSettingsUI() {
        c_layout.removeAllViews();
        Context ctx = getContext();
        float d = dp(ctx, 1f);
        float pad = dp(ctx, 10f);   // screen padding 10
        float innerPad = dp(ctx, 14f); // inner padding 14
        float frameW = dp(ctx, 3f);  // 3px double frame
        float rowH = dp(ctx, 44f);   // min row height

        /* ----- Header ----- */
        LinearLayout header = new LinearLayout(ctx);
        header.setOrientation(LinearLayout.VERTICAL);
        header.setPadding((int)pad, (int)pad, (int)pad, (int)pad);
        c_layout.addView(header, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        TextView title = new TextView(ctx);
        title.setText("Skyrim\nRecompiled");
        textStyle(title, ctx, 30f, COLOR_TEXT, true, true);
        title.setGravity(Gravity.CENTER);
        header.addView(title, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        /* Version bar: -- 0.60.4 -- */
        LinearLayout verBar = new LinearLayout(ctx);
        verBar.setOrientation(LinearLayout.HORIZONTAL);
        verBar.setGravity(Gravity.CENTER);
        verBar.setPadding(0, (int)(6*d), 0, (int)(8*d));
        header.addView(verBar, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        View leftRule = new View(ctx);
        leftRule.setBackgroundColor(COLOR_FRAME);
        verBar.addView(leftRule, new LayoutParams(0, (int)frameW, 1f));

        TextView version = new TextView(ctx);
        version.setText("0.60.4");
        textStyle(version, ctx, 12f, COLOR_MUTED, false, false);
        verBar.addView(version, new LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        View rightRule = new View(ctx);
        rightRule.setBackgroundColor(COLOR_FRAME);
        verBar.addView(rightRule, new LayoutParams(0, (int)frameW, 1f));

        /* Language button */
        Button langBtn = new Button(ctx);
        langBtn.setText("EN");
        styleButton(langBtn, ctx, false);
        langBtn.setPadding((int)(16*d), 0, (int)(16*d), 0);
        header.addView(langBtn, new LayoutParams(
                (int)(44*d), (int)(44*d)));

        /* ----- Tab navigation ----- */
        LinearLayout nav = new LinearLayout(ctx);
        nav.setOrientation(LinearLayout.HORIZONTAL);
        nav.setPadding(0, (int)(8*d), 0, (int)(8*d));
        c_layout.addView(nav, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        String[] tabs = { "Files", "Graphics", "Input/Output" };
        for (int ti = 0; ti < 3; ti++) {
            final int tabIdx = ti;
            Button tab = new Button(ctx);
            tab.setText(tabs[ti]);
            textStyle(tab, ctx, 13f, activeTab == ti ? COLOR_TEXT : COLOR_MUTED, true, false);
            tab.setPadding(0, 0, 0, 0);
            if (activeTab == ti) {
                tab.setBackgroundColor(COLOR_GOLD);
                tab.setTextColor(Color.BLACK);
                tab.setPadding(0, 0, 0, (int)(2*d));
            } else {
                tab.setBackgroundColor(COLOR_BG);
                tab.setPadding(0, 0, 0, (int)(1*d));
            }
            tab.setOnClickListener(v -> {
                activeTab = tabIdx;
                buildSettingsUI();
            });
            nav.addView(tab, new LayoutParams(0, (int)(44*d), 1f));
        }

        /* ----- Content area (tab content swapped here) ----- */
        LinearLayout contentArea = new LinearLayout(ctx);
        contentArea.setOrientation(LinearLayout.VERTICAL);
        c_layout.addView(contentArea, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        switch (activeTab) {
            case 0: buildFilesTab(ctx, contentArea); break;
            case 1: buildGraphicsTab(ctx, contentArea); break;
            case 2: buildInputOutputTab(ctx, contentArea); break;
        }

        /* ----- Footer ----- */
        LinearLayout footer = new LinearLayout(ctx);
        footer.setOrientation(LinearLayout.HORIZONTAL);
        footer.setPadding(0, (int)(10*d), 0, 0);
        c_layout.addView(footer, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        Button continueBtn = new Button(ctx);
        continueBtn.setText("CONTINUE");
        styleButton(continueBtn, ctx, false);
        continueBtn.setTextColor(COLOR_FROST);
        continueBtn.setPadding(0, 0, 0, 0);
        footer.addView(continueBtn, new LayoutParams(
                0, (int)(52*d), 2f));

        Button playBtn = new Button(ctx);
        playBtn.setText("PLAY");
        styleButton(playBtn, ctx, true);
        playBtn.setTextColor(Color.BLACK);
        playBtn.setPadding(0, 0, 0, 0);
        footer.addView(playBtn, new LayoutParams(
                0, (int)(52*d), 3f));
    }

    /* ----- Tab: Files ----- */
    private void buildFilesTab(Context ctx, LinearLayout parent) {
        float d = dp(ctx, 1f);
        parent.addView(rowButton(ctx, "Skyrim folder", "\u25B6",
                "/storage/emulated/0/games/Skyrim", COLOR_READY));
        parent.addView(rowButton(ctx, "Data files", "\u25B6", null, null));
        parent.addView(rowButton(ctx, "Mods", "\u25B6", null, null));
        parent.addView(rowSelector(ctx, "CPU cores", new String[]{"All cores"}, "All cores"));
        parent.addView(rowSelector(ctx, "Language", new String[]{"English"}, "English"));
    }

    /* ----- Tab: Graphics ----- */
    private void buildGraphicsTab(Context ctx, LinearLayout parent) {
        float d = dp(ctx, 1f);
        parent.addView(rowButton(ctx, "Base game settings", "\u25B6", null, null));
        parent.addView(rowToggle(ctx, "Disable shadows", a_cfg.G));
        parent.addView(rowToggle(ctx, "Disable tree animations", false));
        parent.addView(rowToggle(ctx, "Disable grass", false));
        parent.addView(rowToggle(ctx, "Disable weather effects", false));
        parent.addView(rowSelector(ctx, "Particles", new String[]{"Low"}, "Low"));
        parent.addView(rowToggle(ctx, "Asynchronous rendering", true));
        parent.addView(rowToggle(ctx, "Disable end-of-frame image space (post-processing)", false));
        parent.addView(rowSelector(ctx, "Frame rate cap", new String[]{"30 fps"}, "30 fps"));
        parent.addView(rowSelector(ctx, "FPS counter", new String[]{"Off"}, "Off"));
        parent.addView(rowSelector(ctx, "Graphics API", new String[]{"OpenGL"}, "OpenGL"));
        parent.addView(rowSelector(ctx, "Modified UI resolution", new String[]{"Disabled"}, "Disabled"));
        parent.addView(rowSelector(ctx, "Frame generation", new String[]{"Off"}, "Off"));
        parent.addView(rowToggle(ctx, "Checkerboard rendering", false));

        TextView hdr = new TextView(ctx);
        hdr.setText("Experimental speed-ups");
        textStyle(hdr, ctx, 13f, COLOR_GOLD, true, false);
        hdr.setPadding((int)(16*d), (int)(14*d), 0, (int)(2*d));
        parent.addView(hdr, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        parent.addView(rowToggle(ctx, "Potato textures", false));
        parent.addView(rowToggle(ctx, "Flat shading", false));
        parent.addView(rowSelector(ctx, "Mesh simplification", new String[]{"Off"}, "Off"));
        parent.addView(rowToggle(ctx, "Skip tiny objects", false));
        parent.addView(rowToggle(ctx, "Shorter terrain and tree distance", false));
        parent.addView(rowToggle(ctx, "Shorter light and shine distance", false));
        parent.addView(rowToggle(ctx, "Bilinear texture filtering", false));
    }

    /* ----- Tab: Input/Output ----- */
    private void buildInputOutputTab(Context ctx, LinearLayout parent) {
        float d = dp(ctx, 1f);
        parent.addView(rowButton(ctx, "Controller mapping", "\u25B6", null, null));
        parent.addView(rowButton(ctx, "Touch controls", "\u25B6", null, null));
        parent.addView(rowToggle(ctx, "Gyro aiming", false));
        parent.addView(rowToggle(ctx, "Nintendo A/B layout", false));
        parent.addView(rowSelector(ctx, "No-analog controls", new String[]{"Off"}, "Off"));

        TextView hdr = new TextView(ctx);
        hdr.setText("Audio");
        textStyle(hdr, ctx, 13f, COLOR_GOLD, true, false);
        hdr.setPadding((int)(16*d), (int)(14*d), 0, (int)(2*d));
        parent.addView(hdr, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        parent.addView(rowToggle(ctx, "Use SDL's default audio backend", false));
    }

    /* ----- Row builders ----- */

    private View rowButton(Context ctx, String label, String arrow,
                           String value, String valueColor) {
        LinearLayout row = new LinearLayout(ctx);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.setPadding((int)(16*d), 0, (int)(16*d), 0);
        row.setMinimumHeight((int)(44*d));
        row.setGravity(Gravity.CENTER_VERTICAL);

        TextView labelTv = new TextView(ctx);
        labelTv.setText(label);
        textStyle(labelTv, ctx, 15f, COLOR_TEXT, false, false);
        row.addView(labelTv, new LayoutParams(
                0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f));

        TextView valueTv = new TextView(ctx);
        valueTv.setText(value != null ? value : "");
        textStyle(valueTv, ctx, 15f, valueColor != null
                ? Color.parseColor(valueColor) : COLOR_MUTED, false, false);
        valueTv.setGravity(Gravity.RIGHT | Gravity.CENTER_VERTICAL);
        row.addView(valueTv, new LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        TextView arrowTv = new TextView(ctx);
        arrowTv.setText(arrow);
        textStyle(arrowTv, ctx, 11f, COLOR_GOLD, false, false);
        row.addView(arrowTv, new LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        parent.addView(row, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        return row;
    }

    private View rowToggle(Context ctx, String label, boolean state) {
        LinearLayout row = new LinearLayout(ctx);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.setPadding((int)(16*d), 0, (int)(16*d), 0);
        row.setMinimumHeight((int)(44*d));
        row.setGravity(Gravity.CENTER_VERTICAL);

        TextView labelTv = new TextView(ctx);
        labelTv.setText(label);
        textStyle(labelTv, ctx, 15f, COLOR_TEXT, false, false);
        row.addView(labelTv, new LayoutParams(
                0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f));

        CheckBox cb = new CheckBox(ctx);
        cb.setChecked(state);
        cb.setButtonDrawable(null);
        cb.setBackground(null);
        cb.setPadding(0, 0, 0, 0);
        cb.setClickable(false);
        row.addView(cb, new LayoutParams(
                (int)(15*d), (int)(15*d)));

        // draw checkbox manually in onDraw? For simplicity use a colored square view
        View cbBox = new View(ctx);
        cbBox.setBackgroundColor(state ? COLOR_GOLD : COLOR_MUTED);
        row.addView(cbBox, new LayoutParams(
                (int)(15*d), (int)(15*d)));

        parent.addView(row, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        return row;
    }

    private View rowSelector(Context ctx, String label, String[] options, String current) {
        LinearLayout row = new LinearLayout(ctx);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.setPadding((int)(16*d), 0, (int)(16*d), 0);
        row.setMinimumHeight((int)(44*d));
        row.setGravity(Gravity.CENTER_VERTICAL);

        TextView labelTv = new TextView(ctx);
        labelTv.setText(label);
        textStyle(labelTv, ctx, 15f, COLOR_TEXT, false, false);
        row.addView(labelTv, new LayoutParams(
                0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f));

        Button left = new Button(ctx);
        left.setText("\u25C0");
        styleButton(left, ctx, false);
        left.setTextColor(COLOR_GOLD);
        left.setPadding(0, 0, 0, 0);
        row.addView(left, new LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        TextView valueTv = new TextView(ctx);
        valueTv.setText(current != null ? current : options[0]);
        textStyle(valueTv, ctx, 15f, COLOR_VALUE, false, false);
        valueTv.setGravity(Gravity.CENTER);
        row.addView(valueTv, new LayoutParams(
                (int)(66*d), ViewGroup.LayoutParams.WRAP_CONTENT));

        Button right = new Button(ctx);
        right.setText("\u25B6");
        styleButton(right, ctx, false);
        right.setTextColor(COLOR_GOLD);
        right.setPadding(0, 0, 0, 0);
        row.addView(right, new LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        parent.addView(row, new LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        return row;
    }

    private void styleButton(Button btn, Context ctx, boolean filled) {
        btn.setTextSize(14f);
        Typeface tf = fontCinzel(ctx);
        btn.setTypeface(tf);
        btn.setAllCaps(true);
        btn.setGravity(Gravity.CENTER);
        if (filled) {
            btn.setBackgroundColor(COLOR_GOLD);
            btn.setTextColor(Color.BLACK);
        } else {
            btn.setBackgroundColor(COLOR_BG);
            btn.setTextColor(COLOR_FROST);
            btn.setPadding(0, 0, 0, 0);
        }
    }

    private void textStyle(TextView tv, Context ctx, float size, int color,
                           boolean bold, boolean caps) {
        tv.setTextSize(size);
        tv.setTypeface(fontJost(ctx, bold));
        tv.setTextColor(color);
        if (caps) tv.setAllCaps(true);
    }
}

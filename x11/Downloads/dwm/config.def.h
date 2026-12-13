/* See LICENSE file for copyright and license details. */
#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 1;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { "monospace:size=10", "Symbols Nerd Font:size=10" };
static const char dmenufont[]       = "monospace:size=10";

/* Porcelain — Balanced Dark */
static const char col_porc_bg[]      = "#222329";
static const char col_porc_surface[] = "#2b2c33";
static const char col_porc_fg[]      = "#e8e8ee";
static const char col_porc_accent[]  = "#88c9ce";

static const char *colors[][3]      = {
    /*               fg             bg              border   */
    [SchemeNorm] = { col_porc_fg,   col_porc_bg,    col_porc_surface },
    [SchemeSel]  = { col_porc_bg,   col_porc_accent, col_porc_accent },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
    /* xprop(1):
     *	WM_CLASS(STRING) = instance, class
     *	WM_NAME(STRING) = title
     */
    /* class      instance    title       tags mask     isfloating   monitor */
    { "plachol",  NULL,       NULL,       0,            1,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
    /* symbol     arrange function */
    { "[]=",      tile },    /* first entry is default */
    { "><>",      NULL },    /* no layout function means floating behavior */
    { "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
    { MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
    { MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, NULL };
static const char *termcmd[]  = { "st", NULL };

static const Key keys[] = {
    /* modifier                 key        function        argument */
    { MODKEY,                   XK_d,      spawn,          {.v = dmenucmd } },
    { MODKEY|ShiftMask,         XK_d,      spawn,          {.v = (const char*[]){ "sh", "-c", "dmenu-desktop", NULL } } },
    { MODKEY,                   XK_Return, spawn,          {.v = termcmd } },
    { MODKEY,                   XK_v,      spawn,          {.v = (const char*[]){ "clipcat-menu", "insert", NULL } } },
    { MODKEY|ShiftMask,         XK_s,      spawn,          {.v = (const char*[]){ "sh", "-c", "tmp=$(mktemp /tmp/sc_XXXXXX.png) && maim -s \"$tmp\" && xclip -selection clipboard -t image/png \"$tmp\" >/dev/null 2>&1; rm -f \"$tmp\"", NULL } } },
    { MODKEY,                   XK_Print,  spawn,          {.v = (const char*[]){ "sh", "-c", "maim | tee ~/Pictures/screenshot-$(date +%Y-%m-%d_%H-%M-%S).png | xclip -selection clipboard -t image/png >/dev/null 2>&1", NULL } } },
    { MODKEY|ShiftMask,         XK_Return, zoom,           {0} },
    { MODKEY,                   XK_b,      togglebar,      {0} },
    { MODKEY,                   XK_j,      focusstack,     {.i = +1 } },
    { MODKEY,                   XK_k,      focusstack,     {.i = -1 } },
    { MODKEY,                   XK_i,      incnmaster,     {.i = +1 } },
    { MODKEY|ShiftMask,         XK_p,      incnmaster,     {.i = -1 } },
    { MODKEY,                   XK_h,      setmfact,       {.f = -0.05} },
    { MODKEY,                   XK_l,      setmfact,       {.f = +0.05} },
    { MODKEY,                   XK_Tab,    view,           {0} },
    { MODKEY|ShiftMask,         XK_q,      killclient,     {0} },
    { MODKEY,                   XK_t,      setlayout,      {.v = &layouts[0]} },
    { MODKEY,                   XK_f,      setlayout,      {.v = &layouts[1]} },
    { MODKEY,                   XK_m,      setlayout,      {.v = &layouts[2]} },
    { MODKEY,                   XK_space,  setlayout,      {0} },
    { MODKEY|ShiftMask,         XK_space,  togglefloating, {0} },
    { MODKEY,                   XK_0,      view,           {.ui = ~0 } },
    { MODKEY|ShiftMask,         XK_0,      tag,            {.ui = ~0 } },
    { MODKEY,                   XK_comma,  focusmon,       {.i = -1 } },
    { MODKEY,                   XK_period, focusmon,       {.i = +1 } },
    { MODKEY|ShiftMask,         XK_comma,  tagmon,         {.i = -1 } },
    { MODKEY|ShiftMask,         XK_period, tagmon,         {.i = +1 } },

    { 0, XF86XK_AudioRaiseVolume,  spawn, {.v = (const char*[]){ "pamixer", "-i", "5", NULL } } },
    { 0, XF86XK_AudioLowerVolume,  spawn, {.v = (const char*[]){ "pamixer", "-d", "5", NULL } } },
    { 0, XF86XK_AudioMute,         spawn, {.v = (const char*[]){ "pamixer", "-t", NULL } } },
    { 0, XF86XK_MonBrightnessUp,   spawn, {.v = (const char*[]){ "brightnessctl", "set", "5%+", NULL } } },
    { 0, XF86XK_MonBrightnessDown, spawn, {.v = (const char*[]){ "brightnessctl", "set", "5%-", NULL } } },

        TAGKEYS(                    XK_1,                      0)
        TAGKEYS(                    XK_2,                      1)
        TAGKEYS(                    XK_3,                      2)
        TAGKEYS(                    XK_4,                      3)
        TAGKEYS(                    XK_5,                      4)
        TAGKEYS(                    XK_6,                      5)
        TAGKEYS(                    XK_7,                      6)
        TAGKEYS(                    XK_8,                      7)
        TAGKEYS(                    XK_9,                      8)

    { MODKEY|ShiftMask,         XK_e,      quit,           {0} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
    /* click                event mask      button          function        argument */
    { ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
    { ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
    { ClkWinTitle,          0,              Button2,        zoom,           {0} },
    { ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
    { ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
    { ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
    { ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
    { ClkTagBar,            0,              Button1,        view,           {0} },
    { ClkTagBar,            0,              Button3,        toggleview,     {0} },
    { ClkTagBar,            0,              Button1,        tag,            {0} },
    { ClkTagBar,            0,              Button3,        toggletag,      {0} },
};

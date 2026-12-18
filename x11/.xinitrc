#!/bin/sh
# X11 session launcher for dwm.
#
# Mirrors `start-comp`: the shared ~/.config/session.env is the single source
# of truth, and everything that must be true before the WM starts (cursor,
# keyboard, X resources) is set here. The longer-lived services are started by
# `autostart`, which runs alongside dwm.

CONFIG="${XDG_CONFIG_HOME:-$HOME/.config}/session.env"
[ -r "$CONFIG" ] && . "$CONFIG"

: "${CURSOR:=Kaela-Kovalskia-v2}"
: "${CURSOR_SIZE:=24}"
: "${XKB_LAYOUT:=us}"
# Not ":=": an intentionally empty options string must stay empty.
XKB_OPTIONS=${XKB_OPTIONS-}

export XCURSOR_THEME="$CURSOR"
export XCURSOR_SIZE="$CURSOR_SIZE"
export XDG_SESSION_TYPE=x11
export XDG_CURRENT_DESKTOP=dwm

# Canonical XDG dirs + PATH for every child (dwm, dmenu-launched apps, the
# settings UI from a keybind): ~/.profile only runs in login shells, and
# children of a DM/tmux-launched session would otherwise disagree with
# login-shell values — e.g. looking for session files in another cache dir.
export XDG_CONFIG_HOME="${XDG_CONFIG_HOME:-$HOME/.config}"
export XDG_DATA_HOME="${XDG_DATA_HOME:-$HOME/.local/share}"
export XDG_CACHE_HOME="${XDG_CACHE_HOME:-$HOME/.cache}"
export XDG_STATE_HOME="${XDG_STATE_HOME:-$HOME/.local/state}"
case ":${PATH:-}:" in
    *":$HOME/.local/bin:"*) ;;
    *) PATH="$HOME/.local/bin${PATH:+:$PATH}"; export PATH ;;
esac
export QT_QPA_PLATFORMTHEME=qt5ct:qt6ct
export QT_QPA_PLATFORMTHEME_QT6=qt6ct
export GTK_USE_PORTAL=1
export NO_AT_BRIDGE=1

mkdir -p "${XDG_CACHE_HOME:-$HOME/.cache}" 2>/dev/null
LOGFILE="${XDG_CACHE_HOME:-$HOME/.cache}/x11-session.log"
[ -f "$LOGFILE" ] && [ "$(wc -c < "$LOGFILE")" -gt 1048576 ] && mv -f "$LOGFILE" "$LOGFILE.old"
exec >> "$LOGFILE" 2>&1
echo "=== dwm session started: $(date) ==="

# Screen blanking / DPMS.
xset -dpms
xset s off

# X resources (colors, Xft). Cursor resources are generated from session.env
# so the theme is never duplicated in .Xresources.
xrdb -merge "$HOME/.Xresources" 2>/dev/null
printf 'Xcursor.theme: %s\nXcursor.size: %s\n' "$CURSOR" "$CURSOR_SIZE" |
    xrdb -merge 2>/dev/null

# Keyboard layout/options.
if [ -n "$XKB_LAYOUT" ] && command -v setxkbmap >/dev/null 2>&1; then
    if [ -n "$XKB_OPTIONS" ]; then
        setxkbmap -layout "$XKB_LAYOUT" -option "$XKB_OPTIONS" 2>/dev/null
    else
        setxkbmap -layout "$XKB_LAYOUT" 2>/dev/null
    fi
fi

# Root-window cursor from the configured Xcursor theme (fall back to the core
# cursor font if the theme is not installed).
if command -v xsetroot >/dev/null 2>&1; then
    cursor_set=
    for dir in "$HOME/.local/share/icons" "$HOME/.icons" /usr/share/icons; do
        [ -f "$dir/$CURSOR/cursors/left_ptr" ] || continue
        if xsetroot -xcf "$dir/$CURSOR/cursors/left_ptr" "$CURSOR_SIZE" 2>/dev/null; then
            cursor_set=1
            break
        fi
    done
    [ -n "$cursor_set" ] || xsetroot -cursor_name left_ptr 2>/dev/null
fi

"$HOME/.local/bin/autostart" &
exec dwm

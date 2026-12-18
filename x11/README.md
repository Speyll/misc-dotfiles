# X11 (dwm) overlay

A deliberately small X11 setup layered on top of the main
[dotfiles](https://github.com/Speyll/dotfiles) repository. The main repo owns
the shared pieces (`~/.config/session.env`, shell config, editor, fonts, ...).
This directory only replaces the Wayland-specific session files with X11
equivalents. GTK CSS and the Porcelain Qt palettes/stylesheets remain owned by
the main repo; the X11 session selects `qt5ct` for Qt 5 and `qt6ct` for Qt 6.

## Layout

| File | Purpose |
| --- | --- |
| `.xinitrc` | Starts dwm; applies cursor, keyboard and X resources from `session.env` |
| `.Xresources` | Porcelain colours and Xft hints for X11 clients |
| `.local/bin/autostart` | Post-login orchestration (keyring, polkit, services, wallpaper) |
| `.local/bin/autostart-services` | Audio, notifications, clipboard history, night light, status bar |
| `.local/bin/autostart-wallpaper` | Stills/video wallpaper engine (hsetroot + xwinwrap) |
| `.local/bin/dwm-status` | Tiny `xsetroot -name` loop for the dwm bar |
| `.local/bin/dmenu-desktop` | `.desktop` launcher for dmenu |
| `.local/bin/speshell-settings` | X11 settings UI for `session.env` |
| `.local/bin/x11-update` | Installs/updates this overlay plus the main dotfiles |
| `.local/share/applications/speshell-settings.desktop` | X11 launcher entry (opens the UI in a terminal) |
| `.profile` | Login-shell env (`TERMINAL=st`, XDG dirs, PATH, Qt 5/6 theme selectors); shell config itself comes from the main repo |
| `.config/dunst/dunstrc` | Notification daemon styling (Porcelain) |
| `.config/clipcat/*` | Clipboard-history daemon/menu config |
| `Downloads/{dwm,st,dmenu}` | `config.def.h` templates only (Porcelain palette); `x11-update --build` fetches upstream sources and installs with these |

## Install / update

`x11-update` copies the main dotfiles first, then this overlay, and backs up
every file it replaces. Nothing is deleted from `$HOME`.

```sh
x11-update --dry-run   # see what would change
x11-update             # pull (cached clones) and apply
x11-update --build     # apply, then fetch/build/install dwm, st and dmenu
```

`--build` is opt-in because it compiles and runs `make install` (via `sudo` or
`doas`). It clones the latest upstream sources into `~/.cache/x11-dotfiles`,
copies the overlay `config.def.h` into each tree, builds, installs to the
suckless default prefix (`/usr/local/bin`), and runs `make clean`. The source
checkouts stay cached, so the next `--build` is a fast `git pull`; combined
with `--no-pull` you can rebuild the current checkout offline.

It prefers local checkouts (`DOTFILES_DIR`, `X11_DOTFILES_DIR`, or the usual
`~/Downloads/junk/git/...` paths), otherwise it clones both public repos over
HTTPS (no keys or auth) into `~/.cache/x11-dotfiles`. Backups land in
`~/.local/state/x11-dotfiles`.

## Session settings

Settings live in the shared `~/.config/session.env`. Run:

```sh
speshell-settings
```

to change the wallpaper (mode, video fallback and folder in one section),
status bar, cursor, keyboard, audio, night light, network and Bluetooth. Night light supports
automatic solar mode, a fixed overnight schedule, always-on and off.
Location overrides are stored in the untracked `session.local.env`; when
coordinates are unset, automatic mode uses the offline system-timezone lookup
shared with the Wayland setup. It opens in `$TERMINAL` (or `st`) when
started without a terminal — from dmenu, a keybind or the desktop entry.
Navigation is by keyboard (this whiptail build has no mouse support); Esc
goes back one menu and quits at the overview. The
wallpaper mode tokens still carry their historical names
(`swaybg-random-online`, `mpvpaper-online`, ...) so the same file keeps
working on the Wayland machine; on X11 they select the hsetroot/xwinwrap
backends.

*Status bar* in the settings UI picks the bar's segments: tick the ones you
want, then tap them right-to-left to set their order (first tap = far right
of the bar). Selecting nothing turns the bar off. The choice is stored as
`BAR_ITEMS` (display order, left to right) plus `BAR_STATUS=off` when empty;
it defaults to `date clock volume battery network`, with `load`, `disk`,
`uptime` and `kernel` as extras. A hand-edited legacy `BAR_STATUS=minimal`
still means clock only. Date and clock have their own glyphs, and
battery/network adapt their icon (charging, wifi/ethernet/off). Segments
that do not apply are skipped, so a desktop without a battery simply shows
nothing for it.

Cost per two-second tick: one `date`, one volume query when enabled, and
`/proc`/`/sys` reads for the rest; `df` runs once a minute. Glyphs come from
`Symbols Nerd Font`; switching modes restarts the loop cleanly so the bar does
not flicker.

## Dependencies

Core: `xorg`, `dwm`, `st`, `dmenu`, `hsetroot`, `dunst`, `clipcat`, `whiptail`,
`rsync`.

Optional: `Symbols Nerd Font` (bar icons; the dwm font list falls back to it),
`xwinwrap` + `mpv` (video wallpapers), `curl` + `xrandr` (online wallpapers,
monitor detection), `redshift` or `gammastep` (night light; either backend supports the controller),
`pamixer`/`wireplumber` (volume), `brightnessctl` (backlight keys),
`maim` + `xclip` (screenshots), `nmcli`/`nmtui` and `bluetoothctl`/`bluetui`
(settings network/Bluetooth entries), `gnome-keyring`,
`lxqt-policykit-agent` (or another polkit agent), `openrgb`.

Rebuild the suckless tools after updating (fetches the upstream sources,
installs the overlay configs, then cleans up):

```sh
x11-update --build
```

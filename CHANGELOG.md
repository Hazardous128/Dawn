# nul.nul.nul



# 26.09.14

- Swapped text engine for `Xft`
- Changed static config system for Lua based
- Removed compilation command from code comments
- Added makefile
- Added net status check
- Added reload key
- Added color scheme configuration
- Added audio, console and parameters icons

## 2245

- Added apps launcher icon
- Updated configs
- Swapped old "net" for "inet" status, and added "not" and "net"
- Changed clocks position

# 26.09.15

- Code broken, can be fixed by commenting broken lines
- Added sys-family checks (using defined();)
- Added sys-family icons: `k_bsd`, `k_linux`, `k_unkn`, `k_sun`, `k_aix`, `k_hpux`, `k_haiku`
- Fixed clocks position
- Changed kernel, arch label placement

# 26.09.16

- Code fixed, can be compiled again
- Added system family icons to the bar
- Updated makefile for more compatibility with bsd systems

# 26.11.19

- Updated `k_linux`, `k_bsd` and `k_hpux` icon
- Added `k_darwin`, `k_minix`, `k_qnx`, `k_unix`, `k_openbsd`, `k_freebsd` and `k_netbsd` (REDOX in the next update, as a respect for the security and posix compatibility)
- Added custom colors for every `k_*` icon
- Added `-b` flag, that makes panel take bottom of the screen instead of top
- Returned initial `draw_gradient();` idea, as a reaction to mouse cursor moving into the window
- Updated `Makefile` ==> `Makefile.mk`
- 

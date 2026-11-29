//#
//# Ready to compile program
//# for more universal approach compiling code was exported to Makefile
//#

#define _POSIX_C_SOURCE 200809L
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/Xft/Xft.h>
#include <X11/cursorfont.h>
#include <X11/Xcursor/Xcursor.h>
#include <sys/utsname.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/param.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

int panel_scale = 20;
char bg_hex[8] = "#000000";
char accent_hex[8] = "#ff00ff";
char *kernel_hex;
char term_hlink[512] = "xterm &";
char edit_hlink[512] = "xterm -e vi ~/.config/coffeesys/dawn.lua &";
char volu_hlink[512] = "pavucontrol &";
char menu_hlink[512] = "jgmenu_run &";
char config_dir[512] = {0};
char config_path[512] = {0};
char reload_trigger_char[4] = "r";
static void set_strut(Display *dpy, Window win, int height, int width);

static const uint16_t term[16] ={
    0b0111111111111110,
    0b1111111111111111,
    0b1000000000000001,
    0b1000000000000001,
    0b1000000000000001,
    0b1000000000000001,
    0b1001000000000001,
    0b1000100000000001,
    0b1000010000000001,
    0b1000010000000001,
    0b1000100000000001,
    0b1001000111111001,
    0b1000000000000001,
    0b1000000000000001,
    0b1111111111111111,
    0b0000000000000000
};
static const uint16_t menu[16] ={
    0b0111111111111110,
    0b1111111111111111,
    0b1000000000000001,
    0b1000000000000001,
    0b1001110110111001,
    0b1011101111011101,
    0b1011101111011101,
    0b1011101111011101,
    0b1000000000000001,
    0b1011101111011101,
    0b1011101111011101,
    0b1011101111011101,
    0b1000000000000001,
    0b1000000000000001,
    0b1111111111111111,
    0b0000000000000000
};
static const uint16_t inet[16] ={
    0b0000000000000000,
    0b0000000000000000,
    0b0000000000000000,
    0b0001110000010000,
    0b0001110000111000,
    0b0001110001111100,
    0b0001110011111110,
    0b0001110000111000,
    0b0001110000111000,
    0b0111111100111000,
    0b0011111000111000,
    0b0001110000111000,
    0b0000100000111000,
    0b0000000000000000,
    0b0000000000000000,
    0b0000000000000000
};
static const uint16_t net[16] ={
    0b0000000000000000,
    0b0000000000000000,
    0b0000000000000000,
    0b0001010000010000,
    0b0000100000101000,
    0b0001010001010100,
    0b0000100010101010,
    0b0001010000010000,
    0b0000100000101000,
    0b0101010100010000,
    0b0010101000101000,
    0b0001010000010000,
    0b0000100000101000,
    0b0000000000000000,
    0b0000000000000000,
    0b0000000000000000
};
static const uint16_t not[16] ={
    0b0000000000000000,
    0b0000000000000000,
    0b0001110000010000,
    0b0010001000101000,
    0b0010001001000100,
    0b0010001010000010,
    0b0010001100000001,
    0b0010001011000110,
    0b0110001101000100,
    0b1000000011000100,
    0b0100000101000100,
    0b0010001001000100,
    0b0001010001000100,
    0b0000100000111000,
    0b0000000000000000,
    0b0000000000000000
};
static const uint16_t params[16] ={
    0b0111111111111110,
    0b1111111111111111,
    0b1000000000000001,
    0b1000000000000001,
    0b1000000001000001,
    0b1011111110100001,
    0b1000000001000001,
    0b1000010000000001,
    0b1011101000000001,
    0b1000010000000001,
    0b1000000000001001,
    0b1011111111110101,
    0b1000000000001001,
    0b1000000000000001,
    0b1111111111111111,
    0b0000000000000000
};
static const uint16_t audio[16] ={
    0b0111111111111110,
    0b1111111111111111,
    0b1000000000000001,
    0b1000101111010001,
    0b1001010000101001,
    0b1010100000000001,
    0b1001000110001101,
    0b1001001111001111,
    0b1001001111001001,
    0b1001000110001001,
    0b1010100000001001,
    0b1001010001111001,
    0b1000101101110001,
    0b1000000000000001,
    0b1111111111111111,
    0b0000000000000000
};
static const uint16_t k_bsd[16] = {
    0b1110011111100111,
    0b1101111111111011,
    0b1011111111111101,
    0b0111111110111110,
    0b0111111101011110,
    0b1111111010101111,
    0b1111110101010111,
    0b1111110010101111,
    0b1111110001011111,
    0b1111100000111111,
    0b1111000111111111,
    0b0110001111111110,
    0b0100011111111110,
    0b0000111111111100,
    0b0001111111111000,
    0b0000011111100000
};
static const uint16_t k_freebsd[16] = {
    0b1110011111100111,
    0b1101100000011011,
    0b1010011111111101,
    0b0101111111111110,
    0b0101111111111110,
    0b1011111111111101,
    0b1011111111111101,
    0b1011111111111101,
    0b1011111111111101,
    0b1011111111111101,
    0b1011111111111101,
    0b0101111111111010,
    0b0101111111111010,
    0b0011111111100100,
    0b0001111100011000,
    0b0000011111100000
};
static const uint16_t k_netbsd[16] = {
    0b1110011111100111,
    0b1101111111111011,
    0b1011111111111101,
    0b0111111111100100,
    0b0011111100001110,
    0b0000000000000001,
    0b1000000000011111,
    0b1000000011111111,
    0b1100001111111111,
    0b1100111111111111,
    0b1100111111111111,
    0b0110011111111110,
    0b0110011111111110,
    0b0011001111111100,
    0b0001001111111000,
    0b0000001111100000
};
static const uint16_t k_openbsd[16] = {
    0b0000011011000000,
    0b0011111101111000,
    0b0010011010100110,
    0b0110100111110110,
    0b0111101111111110,
    0b1101111111001001,
    0b1011110110011011,
    0b1101101101001001,
    0b0111110100111111,
    0b1101111111110001,
    0b1011110110101001,
    0b0101110011011110,
    0b0110111111110110,
    0b0110011010100100,
    0b0001111101111100,
    0b0000011101100000
};
static const uint16_t k_linux[16] = {
    0b0000000000000000,
    0b0000000000000000,
    0b0000000000000000,
    0b0011111000000000,
    0b0111111101111100,
    0b0111100110011110,
    0b0111100110011110,
    0b0111100110011110,
    0b0111111101111100,
    0b0011000000001000,
    0b0000100000010000,
    0b0000010000100000,
    0b0000001001000000,
    0b0000000110000000,
    0b0000000000000000,
    0b0000000000000000
};
static const uint16_t k_unix[16] = {
    0b0000000000000000,
    0b0111100000011110,
    0b0000000000000000,
    0b0111100000011110,
    0b0000000000000000,
    0b0111100000011110,
    0b0000000000000000,
    0b0111100000011110,
    0b0111100000011110,
    0b0111100000011110,
    0b0111100000011110,
    0b0111100000011110,
    0b0011110000111100,
    0b0001111111111000,
    0b0000011111100000,
    0b0000000000000000
};
static const uint16_t k_unkn[16] ={
    0b0000111111110000,
    0b0000111111110000,
    0b0011110000111100,
    0b0011110000111100,
    0b0000000000111100,
    0b0000000000111100,
    0b0000000011110000,
    0b0000000011110000,
    0b0000001111000000,
    0b0000001111000000,
    0b0000001111000000,
    0b0000000000000000,
    0b0000001111000000,
    0b0000001111000000,
    0b0000001111000000,
    0b0000001111000000
};
static const uint16_t k_sun[16] ={
    0b0000000000000000,
    0b0000111001110000,
    0b0000100000010000,
    0b0000001111000000,
    0b0110011111100110,
    0b0100111111110010,
    0b0101111111111010,
    0b0001111111111000,
    0b0001111111111000,
    0b0101111111111010,
    0b0100111111110010,
    0b0110011111100110,
    0b0000001111000000,
    0b0000100000010000,
    0b0000111001110000,
    0b0000000000000000
};
static const uint16_t k_aix[16] ={
    0b0000000110000000,
    0b0000001111000000,
    0b0000011111100000,
    0b0000111001110000,
    0b0001110000111000,
    0b0011100000011100,
    0b0111000110001110,
    0b1110001111000111,
    0b1100000000000011,
    0b0000000000000000,
    0b1100111111110011,
    0b1111111111111111,
    0b1100111111110011,
    0b1000011111100001,
    0b0000001111000000,
    0b0000000110000000
};
static const uint16_t k_hpux[16] ={
    0b0000001111100000,
    0b0001001111111000,
    0b0011001111111100,
    0b0110011111111110,
    0b0110011111111110,
    0b1110000011000001,
    0b1100110010011001,
    0b1100110010011001,
    0b1100110110011001,
    0b1001100110011001,
    0b1001100100000011,
    0b0111111100111110,
    0b0011111100111110,
    0b0011111001111100,
    0b0001111001111000,
    0b0000011001100000
};
static const uint16_t k_qnx[16] = {
    0b0000011111100000,
    0b0001111111111000,
    0b0011100000011100,
    0b0110000110000110,
    0b0110110000110110,
    0b1100100000010011,
    0b1100000000000011,
    0b1101000110001011,
    0b1101000111001011,
    0b1100000011100011,
    0b1100100001110011,
    0b0110110000110110,
    0b0110000110000110,
    0b0011100000011101,
    0b0001111111111011,
    0b0000011111100111
};
static const uint16_t k_minix[16] = {
    0b0000000000000000,
    0b0011000000001100,
    0b0100100000010010,
    0b0100011111100010,
    0b0010000000000100,
    0b0100000000000010,
    0b0100111001110010,
    0b1001100110011001,
    0b1001100110011001,
    0b1000111001110001,
    0b0100000110000010,
    0b0010000000000100,
    0b0001101111011000,
    0b0000010110100000,
    0b0000001111000000,
    0b0000000000000000
};
static const uint16_t k_darwin[16] ={
    0b0000001000000000,
    0b0000011100000000,
    0b0001100011100000,
    0b0011111111111000,
    0b0001000011111000,
    0b0000000001111100,
    0b0000000000111011,
    0b0000000000111010,
    0b0101100000111100,
    0b0011110001111000,
    0b0011111101111000,
    0b0001111101100000,
    0b0001001001100000,
    0b0001110001100000,
    0b0000000001100000,
    0b0000000000000000
};
static const uint16_t k_haiku[16] ={
    0b0000000000000000,
    0b0000000110000000,
    0b0000001111000000,
    0b0000001111000000,
    0b0110011111100110,
    0b0111011111101110,
    0b0111111111111110,
    0b0011111111111100,
    0b0001111111111000,
    0b1111111111111111,
    0b0111111111111110,
    0b0001111111111000,
    0b0000000110000000,
    0b0000000110000000,
    0b0000000110000000,
    0b0000000000000000
};

void draw_gradient(Display *d, Window w, GC gc, int width, int height) {
    for (int i = 0; i < height; i++) {
        unsigned char c = 0x21 - (i * 0x18 / height);
        unsigned long pixel = (c << 16) | (c << 8) | c;
        XSetForeground(d, gc, pixel);
        XDrawLine(d, w, gc, 0, i, width, i);
    }
}

static void
set_strut(Display *dpy, Window win, int height, int width)
{
    unsigned long strut[12] = {
        0, 0,             /* left, right */
        height, 0,        /* top, bottom */
        0, 0,             /* left_start_y, left_end_y */
        0, 0,             /* right_start_y, right_end_y */
        0, width - 1,     /* top_start_x, top_end_x */
        0, 0              /* bottom_start_x, bottom_end_x */
    };
    Atom strut_atom         = XInternAtom(dpy, "_NET_WM_STRUT", False);
    Atom partial_strut_atom = XInternAtom(dpy, "_NET_WM_STRUT_PARTIAL", False);
    XChangeProperty(dpy, win, strut_atom, XA_CARDINAL, 32,
                    PropModeReplace, (unsigned char *)strut, 4);
    XChangeProperty(dpy, win, partial_strut_atom, XA_CARDINAL, 32,
                    PropModeReplace, (unsigned char *)strut, 12);
}

void draw_scalable_binary_icon(XftDraw *xft_draw, XftColor *color, const uint16_t *icon_data, int dst_x, int dst_y, int target_size){
    if (target_size <= 0) return;
    double pixel_scale = (double)target_size / 16;
    for (int row = 0; row < 16; row++) {
        uint16_t line_bits = icon_data[row];
        for (int col = 0; col < 16; col++) {
            uint16_t mask = (1 << (16 - 1 - col));
            if (line_bits & mask) {
                int x_start = dst_x + (int)(col * pixel_scale);
                int y_start = dst_y + (int)(row * pixel_scale);
                int x_end = dst_x + (int)((col + 1) * pixel_scale);
                int y_end = dst_y + (int)((row + 1) * pixel_scale);
                int block_width = x_end - x_start;
                int block_height = y_end - y_start;
                if (block_width <= 0)  block_width = 1;
                if (block_height <= 0) block_height = 1;
                XftDrawRect(xft_draw, color, x_start, y_start, block_width, block_height);}}}}

void makecfg(){
    mkdir(config_dir, S_IRWXU);
    if (access(config_path, F_OK) != 0) {
        FILE *default_cfg = fopen(config_path, "w");
        if (default_cfg != NULL) {
            fprintf(default_cfg, "-- ~/.config/coffeesys/dawn.lua\n");
            fprintf(default_cfg, "palette = {background = \"#0f0f0f\", accent     = \"#b20000\"}\n");
            fprintf(default_cfg, "elements = {panel_size = \"20\"}\n");
            fprintf(default_cfg, "keys = {reload = \"r\"}\n");
            fprintf(default_cfg, "icons = {term = \"xterm &\",menu = \"jgmenu_run &\", param = \"xterm -e ee ~/.config/coffeesys/dawn.lua &\", vol = \"pavucontrol &\"}");
            fprintf(default_cfg, "-- After saving changes press reload key to apply them");
            fclose(default_cfg);
            printf("dawn: Created default configuration file at %s\n", config_path);
}}}

void readcfg() {
    lua_State *L = luaL_newstate();
    if (L != NULL) {
        luaL_openlibs(L);
        if (luaL_dofile(L, config_path) == LUA_OK) {
            lua_getglobal(L, "palette");
            if (lua_istable(L, -1)) {
                lua_getfield(L, -1, "background");
                if (lua_isstring(L, -1)) {
                    strncpy(bg_hex, lua_tostring(L, -1), sizeof(bg_hex) - 1);}
                lua_pop(L, 1);
                lua_getfield(L, -1, "accent");
                if (lua_isstring(L, -1)) {
                    strncpy(accent_hex, lua_tostring(L, -1), sizeof(accent_hex) - 1);}
                lua_pop(L, 1);
                lua_pop(L, 1);}
            else {lua_pop(L, 1);}
            lua_getglobal(L, "elements");
            if (lua_istable(L, -1)) {
                lua_getfield(L, -1, "panel_size");
                if (lua_isstring(L, -1)) {
                    panel_scale = atoi(lua_tostring(L, -1));}
                lua_pop(L, 1);
                lua_pop(L, 1);}
            else {lua_pop(L, 1);}
            lua_getglobal(L, "keys");
            if (lua_istable(L, -1)) {
                lua_getfield(L, -1, "reload");
                if (lua_isstring(L, -1)) {
                    strncpy(reload_trigger_char, lua_tostring(L, -1), sizeof(reload_trigger_char) - 1);}
                lua_pop(L, 1);
                lua_pop(L, 1);}
            else {lua_pop(L, 1);}
            lua_getglobal(L, "icons");
            if (lua_istable(L, -1)) {
                lua_getfield(L, -1, "term");
                if (lua_isstring(L, -1)) {
                    strncpy(term_hlink, lua_tostring(L, -1), sizeof(term_hlink) - 1);}
                lua_pop(L, 1);
                lua_getfield(L, -1, "menu");
                if (lua_isstring(L, -1)) {
                    strncpy(menu_hlink, lua_tostring(L, -1), sizeof(menu_hlink) - 1);}
                lua_pop(L, 1);
                lua_getfield(L, -1, "param");
                if (lua_isstring(L, -1)) {
                    strncpy(edit_hlink, lua_tostring(L, -1), sizeof(edit_hlink) - 1);}
                lua_pop(L, 1);
                lua_getfield(L, -1, "vol");
                if (lua_isstring(L, -1)) {
                    strncpy(volu_hlink, lua_tostring(L, -1), sizeof(volu_hlink) - 1);}
                lua_pop(L, 1);
                lua_pop(L, 1);}
                else {lua_pop(L, 1);}}
        printf("dawn parsed config successfully. Accent = %s, background = %s, scale = %d, reload key = %s, terminal = %s, parameters = %s, volume = %s\n", accent_hex, bg_hex, panel_scale, reload_trigger_char, term_hlink, edit_hlink, volu_hlink);
        lua_close(L);}}

int main(int argc, char *argv[]) {
    char *home = getenv("HOME");
    if (home == NULL) {fprintf(stderr,"Couldnt start, variable $HOME isnt available");exit(1);}
    snprintf(config_dir, sizeof(config_dir), "%s/.config/hazard", home);
    snprintf(config_path, sizeof(config_path), "%s/.config/hazard/dawn.lua", home);
    struct utsname buffer;
    int bottom = 0;
    int opts;
    while((opts = getopt(argc, argv, "b")) != -1){
        switch(opts){
            case 'b':
                bottom = 1;
                break;
        }
    }
    char system_string[256];
    if (uname(&buffer) != 0) {
        perror("uname");
        return 1;}
    //# Test for display connection
    Display *display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "Couldn't connect to display\n");
        exit(1);}
    int screen_num = DefaultScreen(display);
    Visual *visual = DefaultVisual(display, screen_num);
    Colormap cmap = DefaultColormap(display, screen_num);
    //# Check system kernel
    const char *kern = "unknown"; kernel_hex = accent_hex;
        if (uname(&buffer) == 0) {
            if (strcmp(buffer.sysname, "FreeBSD") == 0 ) {kern = "freebsd"; kernel_hex = "#7b0103";}
            else if (strcmp(buffer.sysname, "NetBSD") == 0 ) {kern = "netbsd"; kernel_hex = "#f24211";}
            else if (strcmp(buffer.sysname, "Darwin") == 0) {kern = "darwin"; kernel_hex = "#ed7488";}
            else if (strcmp(buffer.sysname, "OpenBSD") == 0 ) {kern = "openbsd"; kernel_hex = "#fff68e";}
            else if (strcmp(buffer.sysname, "DragonFly") == 0 ) {kern = "bsd"; kernel_hex = "#d10000";}
            else if (strcmp(buffer.sysname, "unix") == 0 ) {kern = "unix"; kernel_hex = "#4051b5";}
            else if (strcmp(buffer.sysname, "QNX") == 0 ) {kern = "qnx"; kernel_hex = "#ff443a";}
            else if (strcmp(buffer.sysname, "HP-UX") == 0 ) {kern = "hpux"; kernel_hex = "#00a1dc";}
            else if (strcmp(buffer.sysname, "Minix") == 0 ) {kern = "minix"; kernel_hex = "#8d97a0";}
            else if (strcmp(buffer.sysname, "Linux") == 0) {kern = "linux"; kernel_hex = "#ffd101";}
            else if (strcmp(buffer.sysname, "SunOS") == 0) {kern = "sun"; kernel_hex = "#ee7314";}
            else if (strcmp(buffer.sysname, "AIX") == 0) {kern = "aix"; kernel_hex = "#80cc28";}
            else if (strcmp(buffer.sysname, "Haiku") == 0 || strcmp(buffer.sysname, "BeOS") == 0) {kern = "beos"; kernel_hex = "#ff8d00";}}
    //# Create file and directory if it doesn't exist, initialize and run the standard embedded Lua runtime state parser
    makecfg(); readcfg();
    //# Colors
    XftColor background_color, accent_color, kernel_color, gray;
    XftColorAllocName(display, visual, cmap, bg_hex, &background_color);
    XftColorAllocName(display, visual, cmap, accent_hex, &accent_color);
    XftColorAllocName(display, visual, cmap, kernel_hex, &kernel_color);
    Screen* screen_size = DefaultScreenOfDisplay(display);
    Window root_ret, child_ret;
    int rx, ry, wx, wy;
    unsigned int mask;
    int swidth = screen_size->width;
    int sheight = screen_size->height;
    int window_xpos = 0, window_ypos = 0;
    if (bottom == 1) window_xpos = 0, window_ypos = sheight - panel_scale;
    Window dawn = XCreateSimpleWindow(display, DefaultRootWindow(display), 0, 0, 1, 1, 0, 0, None);
    XStoreName(display, dawn, "dawn");
    XSelectInput(display, dawn, ExposureMask | KeyPressMask);
    XSetWindowBackgroundPixmap(display, dawn, None);
    XMapWindow(display, dawn);
    XFlush(display);
    GC gc = XCreateGC(display, dawn, 0, NULL);
    XWindowAttributes gwa;
    XGetWindowAttributes(display, dawn, &gwa);
    //# Font and its fallback
    int font_size = panel_scale - 4;
    if (font_size < 8) font_size = 8;
    char font_desc[128];
    snprintf(font_desc, sizeof(font_desc), "Roboto:pixelsize=%d:antialias=true:bold", font_size);
    XftFont *font1 = XftFontOpenName(display, screen_num, font_desc);
    if (!font1) {
        snprintf(font_desc, sizeof(font_desc), "System-ui:pixelsize=%d:antialias=true", font_size);
        font1 = XftFontOpenName(display, screen_num, font_desc);
    }
    //# Setting type to dock
    long hints[5] = {2, 0, 0, 0, 0};
    Atom wm_state = XInternAtom(display, "_NET_WM_STATE", False);
    Atom wm_above = XInternAtom(display, "_NET_WM_STATE_BELOW", False);
    Atom wm_type = XInternAtom(display, "_NET_WM_WINDOW_TYPE", False);
    Atom type_dock = XInternAtom(display, "_NET_WM_WINDOW_TYPE_DOCK", False);
    XChangeProperty(display, dawn, wm_type, XA_ATOM, 32, PropModeReplace, (unsigned char *)&type_dock, 1);
    XEvent xev;
    xev.type = ClientMessage;   
    xev.xclient.type = ClientMessage;
    xev.xclient.window = dawn;    
    xev.xclient.message_type = wm_state;
    xev.xclient.format = 32;    
    xev.xclient.data.l[0] = 1;
    xev.xclient.data.l[1] = wm_above;   
    xev.xclient.data.l[2] = 0;
    xev.xclient.data.l[3] = 0;  
    xev.xclient.data.l[4] = 0;
    XSendEvent(display, DefaultRootWindow(display), False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
    //# Extra, hide window controls
    Atom motif_hints = XInternAtom(display, "_MOTIF_WM_HINTS", False);
    XChangeProperty(display, dawn, motif_hints, motif_hints, 32, PropModeReplace, (unsigned char *)hints, 5);
    //# move and show window
    XMoveResizeWindow(display, dawn, window_xpos, window_ypos, swidth, panel_scale);
    XMapWindow(display, dawn);
    XftDraw *draw = XftDrawCreate(display, dawn, visual, cmap);
    Cursor cursor = XCreateFontCursor(display, XC_arrow);
    XftColorAllocName(display, visual, cmap, "DimGray", &gray);
    XDefineCursor(display, dawn, cursor);
    XFreeCursor(display, cursor);
    set_strut(display, dawn, panel_scale, swidth);
    int osinfo = snprintf(system_string, sizeof(system_string), "%s %s %s", buffer.sysname, buffer.release, buffer.machine);
    XSetWindowAttributes wa;
    wa.override_redirect = True;
    wa.background_pixmap = ParentRelative;
    wa.event_mask = ExposureMask | KeyPressMask | ButtonPressMask | EnterWindowMask | LeaveWindowMask;
    XChangeWindowAttributes(display, dawn, CWOverrideRedirect | CWBackPixmap | CWEventMask , &wa);
    time_t t;
    struct tm *tmp;
    char time_str[9];
    int ping_counter = 0;
    bool has_internet = false;
    has_internet = (system("ping -c 1 -w 1 8.8.8.8 > /dev/null 2>&1") == 0);
    bool has_network = false;
    has_network = (system("ping -c 1 -w 1 192.168.1.1 > /dev/null 2>&1") == 0);
    ping_counter = 1;
    while (1) {
        XClearWindow(display, dawn);
        while (XPending(display)){
            XEvent event;
            XNextEvent(display, &event);
            XGetWindowAttributes(display, dawn, &gwa);
            if (event.type == KeyPress){char key_buf[8] = {0}; 
                XLookupString(&event.xkey, key_buf, sizeof(key_buf) - 1, NULL, NULL);
                if (key_buf[0] == reload_trigger_char[0]) {
                    printf("Reloading dawn config...\n");
                    Screen *s = DefaultScreenOfDisplay(display);
                    swidth = s->width;
                    sheight = s->height;
                    readcfg();
                    XftColorFree(display, visual, cmap, &background_color);
                    XftColorFree(display, visual, cmap, &accent_color);
                    XftColorAllocName(display, visual, cmap, bg_hex, &background_color);
                    XftColorAllocName(display, visual, cmap, accent_hex, &accent_color);
                    XMoveResizeWindow(display, dawn, window_xpos, window_ypos, swidth, panel_scale);
                    font_size = panel_scale - 4;
                    if (font_size < 8) font_size = 8;
                    XftFontClose(display, font1);
                    snprintf(font_desc, sizeof(font_desc), "Roboto:pixelsize=%d:antialias=true:bold", font_size);
                    font1 = XftFontOpenName(display, screen_num, font_desc);
                    if (!font1) {
                        snprintf(font_desc, sizeof(font_desc), "System-ui:pixelsize=%d:antialias=true", font_size);
                        font1 = XftFontOpenName(display, screen_num, font_desc);}
                    set_strut(display, dawn, panel_scale, swidth);
                }
            }
            if (event.type == ButtonPress) {
                int click_x = event.xbutton.x;
                if (click_x >= 0 && click_x <= (panel_scale+4)) {
                    if (fork() == 0) {
                        setsid();
                        system(term_hlink); 
                        _exit(0);}}
                if (click_x >= (swidth-panel_scale)-4 && click_x <= (swidth)) {
                    if (fork() == 0) {
                        setsid();
                        system(edit_hlink); 
                        _exit(0);}}
                if (click_x >= swidth-(panel_scale*6)-4 && click_x <= swidth-(panel_scale*5)-4) {
                    if (fork() == 0) {
                        setsid();
                        system(volu_hlink); 
                        _exit(0);}}
                if (click_x >= 4+(panel_scale*1) && click_x <= 4+(panel_scale*2)) {
                    if (fork() == 0) {
                        setsid();
                        system(menu_hlink); 
                        _exit(0);}}
                    }
                }
            if (XQueryPointer(display, dawn, &root_ret, &child_ret, &rx, &ry, &wx, &wy, &mask) &&
            wx >= 0 && wx < gwa.width && wy >= 0 && wy < gwa.height){
                draw_gradient(display, dawn, gc, gwa.width, gwa.height);
            } else {
                XSetForeground(display, gc, background_color.pixel);
                XFillRectangle(display, dawn, gc, 0, 0, swidth, panel_scale);
            }
        //# Get time
        time(&t);
        tmp = localtime(&t);
        strftime(time_str, sizeof(time_str), "%H:%M", tmp);
        XSetForeground(display, gc, accent_color.pixel);
        XFillRectangle(display, dawn, gc, 2, panel_scale-1, swidth-3, panel_scale);
        draw_scalable_binary_icon(draw, &accent_color, term, 4, 2, panel_scale-4);
        draw_scalable_binary_icon(draw, &accent_color, menu, 4+panel_scale, 2, panel_scale-4);
        if (kern == "freebsd") draw_scalable_binary_icon(draw, &kernel_color, k_freebsd, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "netbsd") draw_scalable_binary_icon(draw, &kernel_color, k_netbsd, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "openbsd") draw_scalable_binary_icon(draw, &kernel_color, k_openbsd, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "bsd") draw_scalable_binary_icon(draw, &kernel_color, k_bsd, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "qnx") draw_scalable_binary_icon(draw, &kernel_color, k_qnx, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "unix") draw_scalable_binary_icon(draw, &kernel_color, k_unix, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "minix") draw_scalable_binary_icon(draw, &kernel_color, k_minix, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "linux") draw_scalable_binary_icon(draw, &kernel_color, k_linux, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "sun") draw_scalable_binary_icon(draw, &kernel_color, k_sun, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "aix") draw_scalable_binary_icon(draw, &kernel_color, k_aix, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "beos") draw_scalable_binary_icon(draw, &kernel_color, k_haiku, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "darwin") draw_scalable_binary_icon(draw, &kernel_color, k_darwin, 4+(panel_scale*2), 2, panel_scale-4);
        else if (kern == "hpux") draw_scalable_binary_icon(draw, &kernel_color, k_hpux, 4+(panel_scale*2), 2, panel_scale-4);
        else draw_scalable_binary_icon(draw, &kernel_color, k_unkn, 4+(panel_scale*2), 2, panel_scale-4);
        draw_scalable_binary_icon(draw, &accent_color, params, swidth-panel_scale, 2, panel_scale-4);
        draw_scalable_binary_icon(draw, &accent_color, audio, swidth-(panel_scale*6)-4, 2, panel_scale-4);
        XftDrawString8(draw, &kernel_color, font1, (panel_scale*3)+4, panel_scale*0.8, (unsigned char *)system_string, osinfo);
        //# Net check
        if (ping_counter == 0) has_internet = (system("ping -c 1 -w 1 8.8.8.8 > /dev/null 2>&1") == 0);
        if (ping_counter == 0) has_network = (system("ping -c 1 -w 1 192.168.1.1 > /dev/null 2>&1") == 0);
        ping_counter = (ping_counter + 1) % 60;
        if (has_internet) draw_scalable_binary_icon(draw, &accent_color, inet, (swidth-(panel_scale*5))-4, 2, panel_scale-4);
        else if (has_network) draw_scalable_binary_icon(draw, &accent_color, net, (swidth-(panel_scale*5))-4, 2, panel_scale-4);
        else {draw_scalable_binary_icon(draw, &accent_color, not, (swidth-(panel_scale*5))-4, 2, panel_scale-4);}
        //# Show time
        XftDrawString8(draw, &accent_color, font1, (swidth-(panel_scale*4))+2, panel_scale*0.8, (XftChar8 *)time_str, strlen(time_str));
        XFlush(display);
        struct timespec delay;
        delay.tv_sec = 0;
        delay.tv_nsec = 500000000;
        nanosleep(&delay , NULL);}
    XftFontClose(display, font1);
    XftDrawDestroy(draw);
    XDestroyWindow(display, dawn);
    XCloseDisplay(display);
    return 0;}